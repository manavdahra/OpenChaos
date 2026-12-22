// OpenChaos (not in the original): developer launch options. See dev_launch.h.
#include "game/dev_launch.h"

#include <stdio.h>
#include <string.h>

#include "engine/platform/uc_common.h" // CBYTE, SLONG
#include "engine/console/console.h" // CONSOLE_text_en
#include "game/game_tick.h" // parse_console
#include "game/game_tick_globals.h" // allow_debug_keys
#include "game/game_types.h" // GAME_TURN, UC_PHYSICS_DESIGN_HZ
#include "missions/eway_globals.h" // EWAY_cam_active

// Longest accepted --mission name / --script path. Paths longer than this are
// rejected rather than truncated.
static constexpr size_t DEVLAUNCH_MAX_ARG = 512;

// Longest script line. The console's own input line is far shorter, so this is
// plenty; a longer line is skipped with a warning.
static constexpr size_t DEVLAUNCH_MAX_SCRIPT_LINE = 256;

// How long (ms) an on-screen error about the script stays visible — long enough to
// read it after the level fades in.
static constexpr SLONG DEVLAUNCH_ERROR_MSG_MS = 8000;

static char s_mission[DEVLAUNCH_MAX_ARG] = { 0 };
static char s_script[DEVLAUNCH_MAX_ARG] = { 0 };
static bool s_debug = false;
static bool s_mission_taken = false;
static bool s_mission_loaded_done = false;

// How long (game ticks) to wait for an opening cutscene to start before running the
// script anyway. A cutscene set to play at mission start begins on the very first
// tick (its waypoint is checked on every tick from the start); the rest of the
// second is margin for one that follows a short first step. 1 second of game time.
static constexpr SLONG DEVLAUNCH_CUTSCENE_GRACE_TICKS = UC_PHYSICS_DESIGN_HZ;

// The script waits for its moment (see DEVLAUNCH_update).
static bool s_script_pending = false;
static bool s_saw_cutscene = false;
static SLONG s_script_queued_turn = 0;

// Copies an option's value into dst. False (with a message) if the value is missing
// or too long.
static bool devlaunch_take_value(const char* option, int argc, char* argv[], int* i, char* dst)
{
    if (*i + 1 >= argc) {
        fprintf(stderr, "[devlaunch] %s needs a value, ignored\n", option);
        return false;
    }
    const char* value = argv[++*i];
    if (strlen(value) >= DEVLAUNCH_MAX_ARG) {
        fprintf(stderr, "[devlaunch] %s value is too long, ignored\n", option);
        return false;
    }
    strcpy(dst, value);
    return true;
}

void DEVLAUNCH_parse_args(int argc, char* argv[])
{
    for (int i = 1; i < argc; i++) {
        const char* arg = argv[i];
        if (strcmp(arg, "--mission") == 0) {
            if (devlaunch_take_value(arg, argc, argv, &i, s_mission))
                fprintf(stderr, "[devlaunch] mission: %s\n", s_mission);
        } else if (strcmp(arg, "--script") == 0) {
            if (devlaunch_take_value(arg, argc, argv, &i, s_script))
                fprintf(stderr, "[devlaunch] script: %s\n", s_script);
        } else if (strcmp(arg, "--debug") == 0) {
            s_debug = true;
            fprintf(stderr, "[devlaunch] debug mode at mission start\n");
        } else {
            // e.g. the "-psn_..." argument macOS adds when launched from Finder.
            fprintf(stderr, "[devlaunch] unknown argument ignored: %s\n", arg);
        }
    }
}

bool DEVLAUNCH_has_mission()
{
    return s_mission[0] != 0;
}

const char* DEVLAUNCH_take_mission()
{
    if (s_mission_taken || !s_mission[0])
        return nullptr;
    s_mission_taken = true;
    return s_mission;
}

// Runs the --script file, one console command per line.
static void devlaunch_run_script()
{
    FILE* f = fopen(s_script, "r");
    if (!f) {
        fprintf(stderr, "[devlaunch] can't open script: %s\n", s_script);
        CONSOLE_text_en((CBYTE*)"devlaunch: can't open the script (see stderr.log)", DEVLAUNCH_ERROR_MSG_MS);
        return;
    }

    char line[DEVLAUNCH_MAX_SCRIPT_LINE];
    int line_no = 0;
    while (fgets(line, sizeof(line), f)) {
        line_no++;

        size_t len = strlen(line);
        if (len == sizeof(line) - 1 && line[len - 1] != '\n' && !feof(f)) {
            fprintf(stderr, "[devlaunch] script line %d is too long, skipped\n", line_no);
            // Drop the rest of the over-long line.
            int c;
            while ((c = fgetc(f)) != EOF && c != '\n') {
            }
            continue;
        }

        // Trim the line end (\n, and \r from Windows line endings) and trailing spaces.
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r' || line[len - 1] == ' ' || line[len - 1] == '\t'))
            line[--len] = 0;

        char* cmd = line;
        while (*cmd == ' ' || *cmd == '\t')
            cmd++;

        if (*cmd == 0 || *cmd == '#')
            continue;

        fprintf(stderr, "[devlaunch] > %s\n", cmd);
        parse_console(cmd);
    }

    fclose(f);
}

void DEVLAUNCH_on_mission_loaded()
{
    if (s_mission_loaded_done) {
        // The script is for the first mission only: if that mission was left
        // before the script ran, don't run it in another one.
        if (s_script_pending) {
            s_script_pending = false;
            fprintf(stderr, "[devlaunch] left the mission before the script ran, script dropped\n");
        }
        return;
    }
    s_mission_loaded_done = true;

    // Same path as typing it in the console (shows the debug-key legend). Only when
    // off: the command is a toggle.
    if (s_debug && !allow_debug_keys) {
        char cmd[] = "bangunsnotgames";
        parse_console(cmd);
    }

    if (s_script[0]) {
        s_script_pending = true;
        s_saw_cutscene = false;
        s_script_queued_turn = GAME_TURN;
    }
}

void DEVLAUNCH_update()
{
    if (!s_script_pending)
        return;

    // A cutscene is playing: wait for it to end.
    if (EWAY_cam_active) {
        if (!s_saw_cutscene)
            fprintf(stderr, "[devlaunch] waiting for the cutscene to end\n");
        s_saw_cutscene = true;
        return;
    }

    // No cutscene yet: give one a moment to start.
    if (!s_saw_cutscene && GAME_TURN - s_script_queued_turn < DEVLAUNCH_CUTSCENE_GRACE_TICKS)
        return;

    s_script_pending = false;
    devlaunch_run_script();
}

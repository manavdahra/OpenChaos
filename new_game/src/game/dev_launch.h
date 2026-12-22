#ifndef GAME_DEV_LAUNCH_H
#define GAME_DEV_LAUNCH_H

// OpenChaos (not in the original): developer launch options, for testing a scene
// without going through the intros, the menus and the walk to the spot (task #143).
//
//   --mission <name>   skip the intro videos and the menus, start this mission right
//                      away (name as in the mission script, e.g. FTutor1 or
//                      police1.ucm; case-insensitive; ".ucm" optional).
//   --script <file>    run each line of this text file as a debug-console command
//                      (the F9 console) in the first mission, once its opening
//                      cutscene is over (about a second in if it has none). Empty lines
//                      and lines starting with '#' are skipped.
//   --debug            switch debug mode (bangunsnotgames) on at mission start, so
//                      the script's debug commands work.
//
// With no options, nothing changes.

// Reads the options from the command line. Unknown arguments are reported to stderr
// and ignored.
void DEVLAUNCH_parse_args(int argc, char* argv[]);

// True if --mission was given (used to skip the intro videos).
bool DEVLAUNCH_has_mission();

// Returns the --mission name the first time it's called, then nullptr: the direct
// start happens once per launch, later visits to the menu work as usual.
const char* DEVLAUNCH_take_mission();

// Called when a mission has finished loading. The first time only: applies --debug
// and queues the --script file.
void DEVLAUNCH_on_mission_loaded();

// Called every frame of the mission, after the game ticks. Runs the queued script
// once the opening cutscene is over.
void DEVLAUNCH_update();

#endif // GAME_DEV_LAUNCH_H

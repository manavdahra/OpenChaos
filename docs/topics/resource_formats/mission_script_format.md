# Mission Script format (.sty) — Urban Chaos

**File:** `data/urban.sty` (English version)
For other languages: `data/<Language>.sty` (French.sty, Deutsch.sty, Italian.sty, spanish.sty)
Maximum size: 20KB (the limit of the `loaded_in_script[SCRIPT_MEMORY]` buffer)

---

## Overall structure

```
// Comment lines (ignored)
// Version N
//
// Object ID : Group ID : ... (column header comment)
//
<mission entry>
<mission entry>
...
//
[districts]
<district entry>
<district entry>
...
```

The file is read as text (`"rt"`), line by line via `LoadStringScript()`.
Lines are separated by `\n` (10); with CRLF both characters are present, and the trailing CR=13 in the briefing is trimmed.

---

## Mission section (Version 4 — current)

Each line is one mission. Separator: ` : ` (space-colon-space).

```
ObjID : GroupID : ParentID : ParentIsGroup : Type : Flags : District : Filename : Title : Briefing
```

### Fields

| Field | Type | Description |
|------|-----|----------|
| `ObjID` | int | Unique mission ID; index into `mission_hierarchy[]` (0-based) |
| `GroupID` | int | Group for shared unlock conditions (currently unused?) |
| `ParentID` | int | ObjID of the parent mission — must be completed to unlock |
| `ParentIsGroup` | int | 0=Parent is an ObjID; 1=Parent is a GroupID |
| `Type` | int | Mission type (1=normal; other values not investigated) |
| `Flags` | int | Flags (always 0 in the current data) |
| `District` | int | District number (0-based); ObjID 0→25 for 27 districts |
| `Filename` | str | Name of the .ucm file (no path, with extension) |
| `Title` | str | Mission title (up to `:`) |
| `Briefing` | str | Briefing text (to the end of the line); `@` → `\r` (line break) |

**Example line (Version 4):**
```
6 : 0 : 3 : 0 : 1 : 0 : 4 : police1.ucm : RTA : Okay Stern, I guess you're ready...
```

---

## Historical format versions

The parser (`FRONTEND_ParseMissionData`) supports several versions:

| Version | Format | Difference from v4 |
|--------|--------|---------------|
| `default` | `ObjID:GroupID:ParentID:ParentIsGroup:Type:fn:title:brief` | no Flags, no District |
| `v2` | `ObjID:GroupID:ParentID:ParentIsGroup:Type:fn:*n:*n:title:brief` | no Flags/District; two skipped numbers (`*n:*n`) |
| `v3` | `ObjID:GroupID:ParentID:ParentIsGroup:Type:District:fn:title:brief` | no Flags |
| `v4` | full format with Flags and District | current |

The version is read from the `// Version N` line in the file header.
Comment lines (starting with `//`) are checked for `strstr(text,"Version")` during parsing.

---

## [districts] section

After the `[districts]` line comes the list of districts. Index = position in the list (0-based).

```
[districts]
=0,0                       // district 0 — no name, no position on the map
=0,0                       // district 1 — same
Baseball Ground=420,163    // district 2 — name and coordinates (X,Y) on the map
```

**Format:** `Name=X,Y` or `=0,0` (unnamed).
Coordinates are the pixel coordinates of the point on the district selection map (640×480).

### Full list of districts from urban.sty

```
 0: =0,0
 1: =0,0
 2: Baseball Ground      (420,163)
 3: Botanical Gardens    (267,181)
 4: West District        (195,160)
 5: Southside Beach      (333,376)
 6: Rio canal            (327,293)
 7: =0,0
 8: =0,0
 9: Central Park         (208,203)
10: =0,0
11: =0,0
12: Snow Plains          (225,368)
13: Gangland             (472,385)
14: Skyline              (276,275)
15: Academy              (523,337)
16: Banes Estate         (244,97)
17: =0,0
18: Medical Centre       (562,160)
19: El Cossa Island      (603,260)
20: Test track           (381,137)
21: Television Centre    (564,299)
22: Assault Course       (378,103)
23: Clandon Heights      (347,201)
24: Combat Centre        (465,134)
25: Oval Circuit         (601,207)
26: Advanced Circuit     (380,132)
27: West Block           (203,264)
```

---

## suggest_order[] — the recommended play order

**Hard-coded** in `frontend.cpp` (lines 224-267), not read from the file.
An array of string pointers (.ucm names), terminated by the sentinel string `"!"`.
Used in `FRONTEND_MissionHierarchy()` to pick the current recommended mission.

```c
CBYTE *suggest_order[] = {
    "testdrive1a.ucm",  // 0 — the first recommended one
    "FTutor1.ucm",
    "Assault1.ucm",
    "police1.ucm",
    "police2.ucm",
    "Bankbomb1.ucm",
    "police3.ucm",
    "Gangorder2.ucm",
    "police4.ucm",
    "bball2.ucm",
    "wstores1.ucm",
    "e3.ucm",
    "westcrime1.ucm",
    "carbomb1.ucm",
    "botanicc.ucm",
    "Semtex.ucm",
    "AWOL1.ucm",
    "mission2.ucm",
    "park2.ucm",
    "MIB.ucm",
    "skymiss2.ucm",
    "factory1.ucm",
    "estate2.ucm",
    "Stealtst1.ucm",
    "snow2.ucm",
    "Gordout1.ucm",
    "Baalrog3.ucm",
    "Finale1.ucm",       // main story up to here

    "Gangorder1.ucm",    // bonus/alternative
    "FreeCD1.ucm",
    "jung3.ucm",

    "fight1.ucm",        // fight arenas
    "fight2.ucm",
    "testdrive2.ucm",
    "testdrive3.ucm",

    "Album1.ucm",        // hidden

    "!"                  // sentinel
};
```

**Selection algorithm:** for each available (flag&4) uncompleted (!(flag&2)) mission, the minimum index in `suggest_order[]` is found. That mission becomes `district_flash`/`selected`.
⚠️ Missions not in the list (`suggest_order[order][0]=='!'` reached before finding it) are skipped by the auto-selection.

---

## Loading and use

```c
// Building the file name (frontend.cpp ~4180)
strcpy(MISSION_SCRIPT, "data\\");
strcat(MISSION_SCRIPT, lang);   // "urban" for English, otherwise the language from XLAT
strcat(MISSION_SCRIPT, ".sty");

// Caching in memory (once at startup)
CacheScriptInMemory(MISSION_SCRIPT);  // reads everything into loaded_in_script[20KB]

// Repeated reads — from memory (LoadStringScript)
FileOpenScript();               // loaded_in_script_read_upto = loaded_in_script
LoadStringScript(buf);          // reads up to \n, NULL-terminates
FileCloseScript();              // loaded_in_script_read_upto = NULL
```

**Demo version:** `demo1.sty` — a separate file with one or a few missions.
**Commented-out line:** there was a variant with `data\urban.sty` hard-coded — replaced by the dynamic one.

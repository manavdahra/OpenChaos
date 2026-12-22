# coan — documentation and usage instructions

**coan** (The C Preprocessor Chainsaw) — a utility for static analysis and simplification of C/C++ code
based on a preprocessor configuration.

Executable: `tools/coan/coan.exe` (Windows x64)
Official site: https://coan2.sourceforge.net/

---

## What it does

It takes a set of `-D` (define a macro) and `-U` (undefine a macro) flags, statically evaluates
all `#if`/`#ifdef`/`#ifndef` conditions in the sources and removes the dead branches together with the directives.

It handles complex conditions correctly:
- `#if !defined(TARGET_DC) && defined(_DEBUG)` → with `-UTARGET_DC` it simplifies to `#ifdef _DEBUG`
- `#if defined(PSX) || defined(TARGET_DC)` → with `-UPSX -UTARGET_DC` the whole block is removed
- Nested `#ifdef` — handled correctly

---

## Command syntax

```
coan source [flags] --no-transients --filter cpp,c,h,hpp --recurse <folder>
```

`source` with `--recurse` edits files in place. Backup — via git (`git diff` after the run).

---

## Flags

| Flag | Meaning |
|------|----------|
| `-DSYMBOL` | Treat SYMBOL as defined |
| `-USYMBOL` | Treat SYMBOL as undefined (remove its branches) |
| `--no-transients` | Ignore `#define`/`#undef` inside the files themselves — look only at the command-line flags |
| `--filter cpp,c,h,hpp` | Process only these extensions |
| `--recurse` | Recurse into folders |

**`--no-transients` is always needed** in our project: we set the configuration explicitly,
in-file defines must not affect it.

---

## Exit codes

Exit code 19 when using `--no-transients` is normal. It's just a
"Use at your own risk" warning, not an error. The files are processed correctly.

---

## After every coan run

Always run `git status` and check for files like `coan_out_NNNNNN`.
They appear when coan couldn't process a file to the end (e.g. an orphan `#endif`) and didn't rename
the temporary output file to the original. Such files are garbage, delete them:

```
find new_game -name "coan_out_*" -delete
```

---

## Known risks and nuances

- **Include files are not parsed** — coan doesn't see defines from headers. Not a problem: all
  the needed flags are passed explicitly via `-D`/`-U`.
- **Macros are not expanded** — coan may fail to evaluate `#if SOME_MACRO > 0` where `SOME_MACRO` is defined via another
  macro. If such places are found — fix them by hand after the run.
- **Extra blank lines** — after removing blocks coan may leave blank lines. Not critical.

---

## Useful diagnostic commands

List all preprocessor directives in the project (without changes):
```
tools\coan.exe symbols --ifs --once-only --gag error --filter cpp,c,h,hpp --recurse new_game/fallen
```

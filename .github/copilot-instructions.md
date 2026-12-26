# Copilot instructions for this repository

## Build, test, and lint commands

- **Configure + build (primary path):**
  - `cmake -S . -B build`
  - `cmake --build build`
- **Build a single target:**
  - `cmake --build build --target deco`
- **Install from the build directory:**
  - `cmake --install build`
- **Legacy build path (only when CMake is not available):**
  - `make -f Makefile-legacy`
- **Single-test/smoke check used in CI-style non-interactive runs:**
  - `./build/deco --version </dev/null`
- **Lint/checks used in this repo:**
  - `pre-commit run --all-files`
  - `clang-format -i <changed .c/.h files>` (style is defined in `.clang-format`)

## High-level architecture

- `main.c` is the event loop and mode switcher. It owns keyboard dispatch, command-line mode vs panel-navigation mode, and top-level screen refresh orchestration.
- The dual-pane model is centered on `struct dir` / `struct file` (`dir.h`, `dir.c`) with global panel state (`left`, `right`, `cur` in `main.c`/`deco.h`). Directory reads, sorting, tagging, and file metadata collection all flow through `setdir()` and related helpers.
- Rendering is split between:
  - `draw.c` for panel/status/banners and file rows
  - low-level terminal/screen/input stack in `scr.c`, `key.c`, `tty.c`, `cap.c` (custom termcap-driven full-screen UI, not direct ncurses widgets)
- File actions and shell integration are in:
  - `cmd.c` (copy/move/delete/tag/view/edit actions and command parsing)
  - `com.c` + `run.c` (command line UI, builtins, process spawning, foreground/background job control)
- Built-in viewer/editor flow:
  - `view.c` + `hexview.c` for text/hex viewing
  - `edit.c` for in-place editing
  - `rec.c` / `rec.h` as the shared record/line storage layer behind view/edit
- User customization and extension points:
  - `ex.c` parses `~/.deco` (file-pattern commands), `.menu` (user menu), and `~/.decoini` (saved UI/config state)
  - `mh.c` defines built-in menus and maps menu actions to command handlers.

## Key conventions in this codebase

- Global mutable state is the norm. Most modules rely on shared externs from `deco.h` (`cur`, `left`, `right`, `command`, `palette`, `view*` flags). Keep behavior consistent with this model instead of introducing isolated state containers.
- After operations that change filesystem contents or panel settings, refresh both panels (typically with `setdir(cur == &left ? &right : &left, 0); setdir(cur, 0);`) and keep process CWD aligned with the active panel (`chdir(cur->cwd)`).
- Use the existing process wrappers (`runl`, `runv`, `syscmd`) for command execution and job control. They handle process groups, terminal ownership, and stopped background jobs.
- Respect the `.deco` / `.menu` macro-expansion model in `ex.c` (`%f`, `%b`, `%d`, `%c`, `%h`, `%u`, `%g`, `%t`) when touching user-command expansion paths.
- Viewer/editor behavior is tied to global mode flags (`viewraw`, `viewhex`, `viewtabs`) and the `Rec*` APIs. Preserve this coupling when changing navigation, rendering, or save/search behavior.
- UI layout code assumes fixed-width terminal geometry (many calculations are hard-coded around 80 columns and panel widths); avoid introducing dynamic-width assumptions in one module without updating all related draw/navigation logic.

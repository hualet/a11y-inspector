# AGENTS.md — a11y-inspector

A Qt6 + QML desktop app for inspecting the AT-SPI accessibility tree on deepin/DDE.
Built against DTK6 (Dtk6Declarative, Dtk6Widget) and `libatspi` (via pkg-config).
Targets the `a11y` C++ namespace; QML module URI is `A11yInspector`.

## Build & Run

CMake, out-of-source. Default build type is `Release`.

```bash
cmake -S . -B build
cmake --build build
./build/a11y-inspector
```

Runtime requirements (not optional):
- `at-spi2-registryd` must be running, or `AtspiBridge::initialize()` fails (warning logged, app still starts with no tree).
- DTK6 QML imports must be on the system QML path (`/usr/lib/x86_64-linux-gnu/qt6/qml` is hard-coded as `QT_QML_IMPORT_PATH` in `CMakeLists.txt`). On non-amd64/non-deepin hosts this path needs adjusting.

There is currently no test suite, linter, or formatter configured. New files must be added to both the `qt_add_executable` and (for QML) `qt_add_qml_module` lists in `CMakeLists.txt` — AUTOMOC/AUTORCC only handle what CMake knows about. When a test target is eventually added, gate Qt/QML tests behind `QT_QPA_PLATFORM=offscreen` (no display on CI/headless runs).

## Layout

- `src/AtspiCore/` — libatspi lifecycle and event dispatch. `AtspiBridge` owns `atspi_init` and pumps the default GLib main context into the Qt loop via a 0ms `QTimer` (`pumpGlib`); **all AT-SPI callbacks fire on the Qt main thread** — do not introduce threading here. `AtspiHandle` is the ref-counted RAII wrapper over `AtspiAccessible*` (a GObject) and is the only type that should cross into models/QML. `EventListener` re-emits normalized `A11yEvent`s and supports dynamic registration (`registerEvent`/`deregisterEvent`; builtin registrations are protected from deregistration). `HotkeyManager` registers the global Ctrl+Alt+P / Ctrl+Alt+F inspect keystrokes (X11-only; never fires on Wayland) and tracks the last focused accessible passively.
- `src/models/` — `AccessibleTreeModel` (lazy `QAbstractItemModel`: rows fetched on `canFetchMore`/`fetchMore`, updated live from children-changed/property-change events; also jump plumbing `indexChainForHandle`, `refresh`, `refreshChildren`), `InterfaceInspector` (root inspector exposed as `_inspector`; owns one sub-object per AT-SPI interface under `src/models/inspector/` — `accessible`/`application`/`component`/`action`/`text`/`value`/`selection`/`document`/`image`/`hypertext`/`table`/`tableCell`/`editableText` in QML — each an `InspectorSection` with an `available` flag, its own change signals, and `handleEvent` routed from the root; mutating ops are `Q_INVOKABLE` on the owning sub-object), `EventMonitorModel` (capped live event log for the Event Monitor tab; forwards checkbox registration to `EventListener`, app filter resolves name→pid), and `BookmarkStore` (QSettings-persisted (app name, app-relative index path) bookmarks with `resolve` for menu jumps).
- `src/Highlighter.cpp` — frameless, always-on-top, input-transparent `QQuickWindow` drawing the selection rectangle. Coordinates are physical pixels.
- `src/qml/` — UI. `main.qml` is the entry; two-pane `QQC2.SplitView` (`TreePanel` | content) with a draggable sidebar (default 360, min 260; the header divider tracks `sidebarShell.width`). The content pane has a two-button view switcher (`Inspector` | `Event Monitor`) over a `StackLayout` holding `InterfacePanel` and `EventMonitorPanel`. `InterfacePanel` composes per-interface files under `src/qml/sections/`. `BookmarksMenu.qml` (submenu) and `BookmarksDialog.qml` (manage/jump/delete) live at top level. C++ objects are exposed to QML as context properties (`_bridge`, `_treeModel`, `_inspector`, `_eventMonitor`, `_hotkeys`, `_bookmarks`, `_highlighter`), **not** as singletons.

## Conventions & Gotchas

- All C++ lives in `namespace a11y`. Keep new code there.
- `AtspiHandle` must be copy-constructed to bump the GObject refcount; never pass raw `AtspiAccessible*` across boundaries or store them beyond the callback.
- The app stamps its own PID into the desktop description at startup (`AtspiBridge::selfPid` / `isSelfApp`) to avoid recursing into its own accessibles. Preserve this when touching bridge init.
- `AtspiHandle` and `A11yEvent` are registered as metatypes in `main.cpp` (`qRegisterMetaType`) before the engine loads — new metatypes crossing QML/model boundaries need the same.
- High-DPI rounding policy is set in `main.cpp` **before** `QGuiApplication` construction; don't reorder.
- QML uses `import org.deepin.dtk` and DTK styling. Prefer DTK controls where available.
- The tree delegate keeps `indicator: null` on purpose: `QQuickTreeViewDelegate` installs a C++ TapHandler on any non-null indicator that swallows arrow taps without toggling (see `docs/root-cause/treeview-indicator-tap-swallowed.md`). Expand/collapse is done by tap position in the delegate's own TapHandler — do not reintroduce a non-null indicator.
- `D.ScrollView` sizes its content parent to the content's implicit width, not the viewport — bind pane-wide content (e.g. `InterfacePanel`'s column) to `scroll.availableWidth`, never `parent.width`.
- An `AtspiHandle` (any custom metatype) crossing into QML is an opaque object and always JS-truthy — null handles can't be detected with `if (h)`. `Q_INVOKABLE`s that can fail return an invalid `QVariant` instead (e.g. `HotkeyManager::accessibleUnderPointer`, `BookmarkStore::resolve`), which QML sees as `undefined`.
- Window dragging on deepin relies on mouse presses falling through to the platform; Container controls (`SplitView` included) accept presses via their contentItem. The body wrapper in `main.qml` must stay a plain `Item` with the `SplitView` starting below the header (see `docs/root-cause/splitview-blocks-window-drag.md`).
- Comments are sparse and intentional (file-level header per module). Match the existing tone; don't over-comment.

## Version Bumping

The only version source today is the `VERSION` in the `project()` call in `CMakeLists.txt` (currently `0.1.0`). Keep the version to at most three numeric segments (`major.minor.patch`).

When bumping the version:
1. Update `VERSION` in `CMakeLists.txt`'s `project()` call.
2. Bump the hardcoded `app.setApplicationVersion(...)` literal in `src/main.cpp` to match.
3. Rebuild and verify: `cmake -B build && cmake --build build`.
4. If Debian (`debian/changelog`) or Linglong (`linglong/linglong.yaml`) packaging is later added, follow the rules below.

### Changelog Rules (when packaging exists)

- Use `git log <previous-tag>..HEAD --oneline` to collect changes.
- Group by significance: features first, then improvements, then fixes.
- Lead with the most impactful user-visible changes, not the most recent commits.
- Each bullet is one concise sentence describing the *what* and *why*, not the commit hash.
- Merge related changes into single bullets; do not list every commit.
- Avoid implementation details (file names, function names) — describe the user-visible result.

## Working Rules For Agents

- Explore current code before editing. Do not assume intent from names alone.
- Do not revert unrelated user changes.
- **Root-cause reports**: only write one under `docs/root-cause/` when debugging or fixing a bug with non-trivial investigation. New feature work does not need one unless it also uncovers and fixes a related bug. Before investigating a bug, read existing reports in `docs/root-cause/` — they capture prior failure modes, evidence, fixes, and verification gaps.
- If a bug spans the AT-SPI → `AtspiBridge` → model → QML chain, inspect the full signal/ownership path before patching symptoms (see the layer rules in *Conventions & Gotchas*).
- If behavior changes, add or update a focused automated test when practical (none exist yet — adding a `tests/` CMake target with `BUILD_TESTING=ON` is the expected pattern).
- Verify changes with the narrowest meaningful build/test command before claiming success. With no tests yet, that means at minimum a clean `cmake --build build`.

## Git And Commit Rules

- Do not create a commit unless the user asks for one.
- Before committing, check `git status --short` and avoid including unrelated changes.
- Follow Conventional Commits 1.0.0 (`https://www.conventionalcommits.org/`).

### Format

```text
<type>[scope]: <subject>

<body>
```

- **type**: `feat`, `fix`, `refactor`, `perf`, `test`, `docs`, `build`, `chore`, `ci`.
- **scope** (optional, lower-case): affected area, e.g. `atspicore`, `models`, `qml`, `root-cause`.

### Subject

- Imperative mood, lowercase, no trailing period.
- Scope the actual change, not the whole feature. Max 50 chars (72 hard).

### Body

- Required for every non-trivial commit.
- Explain *why* and *what* — not how (read the diff for that).
- Wrap at 72 chars; never exceed 80. Blank line after the subject.

### Example

```text
fix(models): drop stale child rows on children-changed:remove

AccessibleTreeModel appended new children correctly but left removed
children visible until the parent was re-expanded. Track removals by
index from the event and begin/endRemoveRows around them.
```

When amending or squashing, rewrite the final message to follow this section rather than concatenating subjects.

## Notes

- `docs/root-cause/` holds root-cause reports (e.g. `startup-warnings.md`, `treeview-indicator-tap-swallowed.md`, `splitview-blocks-window-drag.md`). `.zcode/plans/` holds session plan files and is gitignored (along with the rest of `.zcode/`).
- No release-packaging/install logic beyond `install(TARGETS ... RUNTIME DESTINATION bin)`.

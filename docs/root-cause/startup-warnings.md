# Startup warnings on deepin session (Qt 6.8.0 / DTK 6.7.44)

## Symptoms

Four warnings at app startup:

1. `setHighDpiScaleFactorRoundingPolicy must be called before creating the QGuiApplication instance`
2. `"a11y-inspector" can not find qm files for locales QList("zh_CN")`
3. `cast AboutDialog_QMLTYPE_*(...) to platform window failed`
4. `QML Palette: Binding loop detected for property "windowText": qrc:/org/deepin/dtk/Button.qml:27:5`

## Root causes

### 1. High-DPI warning — session env var, not call ordering

`main.cpp` already called `setHighDpiScaleFactorRoundingPolicy` before
constructing `DApplication`, so the ordering was not at fault.

deepin sessions export `QT_SCALE_FACTOR_ROUNDING_POLICY=PassThrough`. During
`QApplication` construction, `QHighDpiScaling::initHighDpiScaling()`
(libQt6Gui) reads this env var and re-applies it through the public setter —
at which point `QCoreApplication::self` is already set, so the setter's guard
prints the warning. Disassembly shows the guard falls through to the store
anyway, so the warning is purely cosmetic.

Evidence: minimal repro (`QGuiApplication` only) warns iff the env var is set;
`env -u QT_SCALE_FACTOR_ROUNDING_POLICY` silences it. Verified the policy
value is still applied via `highDpiScaleFactorRoundingPolicy()`.

Fix: `qunsetenv("QT_SCALE_FACTOR_ROUNDING_POLICY")` at the top of `main()`.
The app sets the policy explicitly (PassThrough, physical pixels for the
Highlighter), so the env override only added noise — and would otherwise have
*overridden* the explicit choice during app construction.

### 2. Missing qm files — `loadTranslator()` with no translations

`DGuiApplicationHelper::loadTranslator` (dtk6gui,
`src/kernel/dguiapplicationhelper.cpp:1734`) warns for every non-English
locale when no `<appname>_<locale>.qm` is found. The app ships no
translations, so the call in `main.cpp` only produced this warning.

Fix: dropped the `app.loadTranslator()` call. Re-add when `.ts`/`.qm`
files exist.

### 3. AboutDialog platform-window cast — upstream DTK, not fixed

DTK6 `DialogWindow.qml` (base of `AboutDialog`) sets
`D.DWindow.wmWindowTypes: DialogType` at component completion.
`DQuickWindowAttached::setWmWindowTypes` (dtk6declarative
`src/dquickwindow.cpp:933`) forwards it unconditionally to
`DWindowManagerHelper::setWmWindowTypes` (dtk6gui
`src/kernel/dwindowmanagerhelper.cpp:498`), where `window->handle()` is null
for a not-yet-shown dialog → warning. Unlike `setEnableBlurWindow`, the setter
does not call `ensurePlatformHandle()` and never re-applies once the handle
exists. Cosmetic; Qt's own `Qt::Dialog` flag covers the window type in
practice. No clean app-side workaround (lazy instantiation still completes the
component before the handle exists). Would need a DTK patch.

### 4. Palette binding loop — upstream DTK, not fixable here

dtk6declarative `qt6/src/qml/Button.qml:27` binds
`palette.windowText: D.ColorSelector.textColor`, while `ColorSelector` derives
from the same palette → binding loop inside DTK's own Button. Any `D.Button`
triggers it; unrelated to app code. Needs a DTK fix.

## Verification

`cmake --build build` clean; `timeout 6 ./build/a11y-inspector` now prints
only warning 4 (upstream DTK). High-DPI policy remains `PassThrough`.

Update (UI DTK-ification): the AboutDialog is now created lazily via
`AboutAction`, so warning 3 moved off the startup path (fires on first
About open instead). Startup stderr is clean except warning 4. For the
AboutDialog content-layout bug found later, see
`dtk-aboutdialog-empty-content.md`.

## Gaps

- Warnings 3 and 4 persist until fixed in dtk6gui/dtk6declarative; re-check
  after DTK upgrades. (Warning 3 moved off startup — see Verification.)
- No automated test covers startup stderr; the check above is manual.

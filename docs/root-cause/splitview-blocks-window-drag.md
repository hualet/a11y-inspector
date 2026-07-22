# SplitView breaks DTK title-bar window dragging (Qt 6.8.0 / DTK6)

## Symptoms

After the body layout switched to `QQC2.SplitView`, the window could no
longer be moved by dragging the title bar or empty areas. (Regression
caught before the layout change was committed.)

## Root cause

DTK frameless windows move via press-through: a mouse press that no QML
item accepts reaches the platform window, and DTK's window helper starts a
move drag (logs `Starting mouse drag for window ID: ...`). The old body
wrapper was a plain `Item` — no acceptance — so title-bar presses fell
through.

`QQC2.SplitView` is a `QQuickContainer`, whose internal
`QQuickContentItem` accepts all mouse buttons. The SplitView also extended
under the TitleBar (`anchors.topMargin: -mainHeader.height`), so title-bar
presses were accepted by the SplitView's contentItem before reaching the
platform.

Evidence: with the pre-SplitView code the same title-bar drag moved the
window and printed the DTK log line; with SplitView, no log line and no
movement.

## Fix (`src/qml/main.qml`)

- The under-header strip is plain items again — a sidebar blur twin and a
  content-bg twin, both tracking the now-draggable `sidebarShell.width` —
  so presses there still fall through to the platform.
- The `SplitView` starts below the header; the pane top margins inside it
  were removed accordingly. Visuals are unchanged.

## Verification

Live `xdotool` tests on the running app: title-bar drag moves the window
(DTK log line present), double-click on the title bar toggles
maximize/restore (note: DTK recreates the platform window on maximize —
the X window id changes), split-handle drag, tree arrow toggle, row
selection and full-width inspector all re-verified after the change.

## Gaps

- Any future Container/Control placed under the header strip reintroduces
  the regression — the wrapper comment in `main.qml` warns about this.
- No automated GUI test; verification was manual via xdotool.

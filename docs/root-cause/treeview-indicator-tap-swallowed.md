# TreeView disclosure arrow does not expand/collapse (Qt 6.8.0 / DTK6)

## Symptoms

Clicking the "▸/▾" disclosure arrow in the accessibility tree did nothing:
no expand, no collapse, and the row was not even selected. Clicking the row
body selected fine, and keyboard Left/Right expanded/collapsed fine.

## Root cause

`QQuickTreeViewDelegate` (qtdeclarative
`src/quicktemplates/qquicktreeviewdelegate.cpp`) installs its own
`QQuickTapHandler` on **any non-null indicator item**
(`updateIndicatorPointerHandlers()`, also re-applied on `indicatorChanged`),
with `gestPolicy: ReleaseWithinBounds` and the explicit comment "Work-around
to block taps from passing through to TreeView". Its `tapped` is wired to
`toggleExpanded()`, which reads `row` from the delegate's QML context and
calls `view->toggleExpanded(row)`.

The app replaced `indicator` with a styled `Label`, so the C++ handler moved
onto that Label. In this app (TreeView nested inside a `D.ScrollView`,
delegate ignoring `mousePressEvent` by design), that C++ handler:

- **wins the exclusive grab for any press in the indicator zone** — proven by
  adding a QML `TapHandler` to the same indicator (never saw a press) and a
  delegate-level `TapHandler` (fired for row-body clicks, cancelled for
  indicator-zone clicks), and
- **never completes the toggle** — the row stays put.

So the indicator zone is dead for everything: toggle, selection, custom
handlers. Setting `TableView.pointerNavigationEnabled: false` does not help:
the C++ tap handler is installed regardless of the flag (the flag only gates
its slots, not the grab).

The exact reason the C++ handler's `tapped` never fires (or fires without
effect) was not pinned down — likely the grab is cancelled before release,
plausibly by the outer `D.ScrollView` flickable, which sees the delegate's
deliberately ignored press. Not worth chasing further: any non-null
indicator is a dead zone regardless, so the fix avoids the mechanism
entirely.

## Fix (`src/qml/TreePanel.qml`)

- `indicator: null` on the delegate. With a null indicator,
  `updateIndicatorPointerHandlers()` returns early and no C++ tap handler
  exists in the arrow zone at all. This also kills the dead zone.
- The disclosure arrow is drawn as a `Label` inside `contentItem` (end of
  the indent spacer), so the look is unchanged.
- A single row-wide `TapHandler` handles both actions by position (since
  `AbstractButton.clicked()` carries no position): tap within the arrow
  column (`leftPadding + depth*indentation`, +18px) →
  `tree.toggleExpanded(td.row)`; anywhere else → the previous selection
  logic. Delegate-level handlers were proven to fire reliably everywhere
  once no indicator handler exists.

## Verification

Live `xdotool` click tests on the running app (X11, scale 1.75), confirmed
by before/after screenshots: arrow click expands and collapses at depth 0
and depth 1, row-body click still selects and populates the inspector,
keyboard Right still expands, and arrow clicks do not change the selection.

## Gaps

- The precise Qt-internal reason the C++ handler's `tapped` never completes
  is unproven (grab-cancellation hypothesis). Re-check after Qt upgrades;
  if fixed upstream, the custom position-based toggle is still harmless.
- No automated GUI test covers this; verification was manual via xdotool.
- `D.ScrollView` still wraps the `TreeView` (redundant nested flickable,
  possibly implicated in the grab cancellation) — left in place; removing
  it means re-styling scrollbars.

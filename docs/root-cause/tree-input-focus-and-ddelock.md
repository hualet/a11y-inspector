# Tree keyboard nav / indicator tap appears dead — input focus vs. dde-lock

## Symptoms (during interactive testing on deepin/X11)

- Tree rows select fine with the mouse, but Left/Right to expand appears
  to do nothing, most of the time.
- Clicking the disclosure indicator never toggles expansion (stock
  QQC2.TreeViewDelegate indicator behaves the same).
- Failures are intermittent: occasionally a Right press does work.

## Root causes (two separate things)

### 1. TreeView needs active focus for key navigation (app-side, fixed)

Qt 6.8's QML TreeView only handles its built-in key navigation while it
has active focus, and nothing in the app gave the tree focus after a row
click. Fix: `focus: true` on the TreeView and `forceActiveFocus()` on
row click (commit `a84bee4`/`3434a62`).

### 2. dde-lock overlay steals keyboard input (environment)

A full-screen, invisible `org.deepin.dde.lock` window (2881x1801 at 0,0)
sits above normal windows and intermittently grabs keyboard input even
though the session is not locked (`loginctl` shows `LockedHint=no`).
Mouse events still reach the window under the cursor, so clicks work
while keys vanish — and `_NET_ACTIVE_WINDOW` can still point at our
window, which makes it look like the app is ignoring keys. Reliable
recipe for scripted tests: `xdotool windowactivate --sync` and verify
`_NET_ACTIVE_WINDOW` before sending keys.

### 3. Indicator tap not toggling (Qt-side, not ours)

Qt 6.8's `QQuickTreeViewDelegate` installs a TapHandler on the indicator
item (`qquicktreeviewdelegate.cpp:updateIndicatorPointerHandlers`), so
tapping a custom indicator should toggle. In this environment it does
not fire even for the stock indicator — suspected dxcb/Qt quirk, needs a
minimal repro to report upstream. Keyboard expansion (after fix 1) is
the reliable path.

## Coordinate pitfalls that polluted test evidence

- xdotool uses physical X11 pixels; pyatspi reports logical sizes
  (1.75x scale on this machine). Mixing them made scripted clicks land
  off-target and masqueraded as feature bugs.
- The desktop a11y tree is live: app rows appear/disappear during tests,
  shifting row positions mid-script.

## Verification

With `windowactivate --sync` + verified active window: click selects,
Right expands (dde-file-manager's 70 children load — also confirming the
fetchMore full-fetch fix). pyatspi readback of our own tree used for
ground truth instead of screenshots where possible.

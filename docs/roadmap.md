# Roadmap — a11y-inspector

Goal: a full-featured AT-SPI accessibility inspector for deepin/DDE, at
feature parity with GNOME Accerciser (3.48) where it makes sense, plus a
few differentiators (tree search, validator).

Explicitly out of scope (decided): embedded script console / API
reflection browser (no practical REPL for C++/AT-SPI objects), script
record/replay (removed upstream in Accerciser too).

## M1 — Interface coverage (inspector core)

Prerequisite refactor: split `InterfaceInspector` (600-line god-object)
into per-interface sub-objects exposed to QML (`inspector.text`,
`inspector.action`, …), each with an `available` flag and its own
change signals.

- [x] Refactor: per-interface inspector sub-objects; update all QML
      sections to the new property paths; no functional change.
- [x] Text: `getTextAttributes` at offset (with start/end run offsets),
      attribute-run highlight, selection `getRangeExtents` screen
      highlight, live `text-caret-moved` / `text-changed` updates.
- [x] New panels: Document (locale + attributes), Image (extents,
      description, locale), Hypertext/Hyperlink (anchors, URIs,
      jump-to-target), Table/TableCell (dims, headers, jump),
      EditableText (insert/delete/setText with IPC echo suppression).
- [x] Selection: list selectable children with two-way checkboxes
      (cap population, e.g. 50, like Accerciser).
- [x] Component: extents in SCREEN/WINDOW/PARENT coords, MDI z-order.
- [x] Status bar: numeric index path of the current node.
- [x] Menu: Refresh Registry / Refresh Node.
- [x] Jump infrastructure: select an arbitrary accessible in the tree
      (walk `getIndexInParent` to build the path, expand + select).
      Shared by relation/anchor/header jumps and later bookmarks.

## M2 — Monitoring & locating

- [x] Event Monitor panel: dynamic event registration in
      `EventListener`, checkbox event tree (classes focus:/object:/
      window:/mouse:/document:), filter by application/source,
      click-to-jump log, save-to-file.
- [x] Global hotkeys via `atspi_register_keystroke_listener`:
      "inspect under pointer" (`getAccessibleAtPoint` descent,
      topmost-frame tiebreak) and "inspect last focused" (passive
      state-changed:focused tracking).
- [x] Bookmarks: (application name, index path) persisted entries with
      menu jump (uses M1 jump infrastructure).

## M3 — Audit & automation

- [ ] Validator: port Accerciser's `basic.py` rule set (15 checks:
      focusable/selectable consistency, reciprocal relations, naming,
      table index round-trips, …); subtree traversal with progress,
      click-to-jump report rows, save report.
- [ ] Tree search: `QSortFilterProxyModel` or Collection
      `getMatches`, scoped to an application subtree to avoid
      forcing a full-tree fetch.
- [ ] Settings persistence: window geometry, highlighter
      color/duration.

## M4 — Productization

- [ ] i18n: `.ts` workflow + restore `loadTranslator()` (zh_CN first).
- [ ] App icon + .desktop file; debian / linglong packaging.
- [ ] Tests: `tests/` with `BUILD_TESTING` (AtspiHandle RAII, model
      roles, event normalization); QML tests offscreen.
- [ ] 1.0 version bump.

## Notes

- Accerciser's Collection section is a stub and it has no search —
  tree search (M3) is a differentiator, not parity work.
- Accerciser does hotkey-triggered "inspect under pointer", not hover
  tracking; do the same (cheaper, no pointer-motion flood).

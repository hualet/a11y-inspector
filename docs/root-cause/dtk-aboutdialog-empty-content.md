# D.AboutDialog right column renders empty (upstream DTK layout bug)

## Symptoms

Opening the `D.AboutDialog` shows only the title bar, product name and
license. The whole right column (Version / Homepage / Description /
Acknowledgements) never renders. stderr gets two:

```
Qt Quick Layouts: Detected recursive rearrange. Aborting after two iterations.
```

## Evidence

- Reproduced with the documented usage identical to DTK's own examples
  (`AboutAction.aboutDialog` → lazily created `D.AboutDialog`), with both
  `Qt.WindowModal` and `Qt.NonModal`.
- dtk6declarative `qt6/src/qml/AboutDialog.qml`: the root `RowLayout`
  (`contentView`) mixes `Layout.preferredWidth: Math.max(control.width / 5 * 2, ...)`
  with a `Flickable` whose inner `ColumnLayout` binds
  `width: rightContentView.width` — the rearrange abort leaves the right
  `Flickable` content unlaid-out (effectively invisible).
- File is unchanged between tags 6.7.44 (installed) and 6.7.46
  (linuxdeepin/dtkdeclarative master), so both behave the same.

## Conclusion

Upstream DTK bug in `AboutDialog.qml`'s layout; nothing app-side triggers or
fixes it (properties set make no difference). The dialog predates the UI
DTK-ification — it was equally broken before. Needs a DTK patch; re-check
after dtk6declarative upgrades.

## Related (pre-existing, not from this change)

- The startup warning `cast AboutDialog to platform window failed`
  (see `startup-warnings.md`) now fires on first About open instead of at
  startup, because `AboutAction` creates the dialog lazily.

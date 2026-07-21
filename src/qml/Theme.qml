pragma Singleton

import QtQuick
import org.deepin.dtk 1.0 as D

// Design tokens for a11y-inspector. Mirrors the DTK visual language used by
// the UOS design skill demo: same spacing scale, radius scale, text styles,
// and light/dark surface tokens. All palette-derived code reads from here so
// the rest of the QML stays free of hardcoded colors.
QtObject {
    id: theme

    // Follows the DTK palette type (ThemeMenu / ApplicationHelper); resolves
    // "follow system" to the effective scheme.
    readonly property bool dark: D.DTK.themeType === D.ApplicationHelper.DarkType
    readonly property string fontSans: Qt.application.font.family
    readonly property string fontMono: "monospace"

    // Spacing scale.
    readonly property int spacingXs: 6
    readonly property int spacingSm: 8
    readonly property int spacingMd: 12
    readonly property int spacingLg: 16
    readonly property int spacingXl: 20
    readonly property int pagePadding: 24
    readonly property int sectionGap: 16
    readonly property int contentGap: 12
    readonly property int cardPadding: 16
    readonly property int cardInnerGap: 10
    readonly property int cardSectionGap: 12

    // Radius scale.
    readonly property int radiusSm: 8
    readonly property int radiusMd: 12
    readonly property int radiusLg: 14

    // Typography (pixel sizes track DTK's font levels; assign via
    // `font.pixelSize: Theme.fontX` so weight/family can still be combined).
    readonly property int fontCaption: D.DTK.fontManager.t9.pixelSize
    readonly property int fontLabel: D.DTK.fontManager.t8.pixelSize
    readonly property int fontBody: D.DTK.fontManager.t7.pixelSize
    readonly property int fontTitle: D.DTK.fontManager.t5.pixelSize
    readonly property int fontHeading: D.DTK.fontManager.t4.pixelSize
    readonly property int fontWeightNormal: Font.Normal
    readonly property int fontWeightMedium: Font.Medium
    readonly property int fontWeightSemiBold: Font.DemiBold

    // Accent (follows DTK highlight palette).
    readonly property color fallbackAccent: dark ? "#1D56C6" : "#3678E6"
    readonly property color systemAccent: D.DTK.palette.highlight.a > 0
        ? D.DTK.palette.highlight : fallbackAccent
    readonly property color accent: systemAccent
    readonly property color accentForeground: dark ? Qt.lighter(accent, 1.18) : Qt.darker(accent, 1.12)
    readonly property color accentSurface: mixColors(bg, accent, dark ? 0.26 : 0.14)
    readonly property color accentOn: "#FFFFFF"

    // Surfaces.
    readonly property color bg: dark ? "#181818" : "#F8F8F8"
    readonly property color cardBg: dark ? Qt.rgba(1, 1, 1, 0.05) : Qt.rgba(1, 1, 1, 0.80)
    readonly property color cardBgHover: dark ? Qt.lighter(cardBg, 1.06) : Qt.darker(cardBg, 1.03)
    readonly property color panelBg: dark ? Qt.rgba(24 / 255, 24 / 255, 24 / 255, 0.70)
                                         : Qt.rgba(240 / 255, 240 / 255, 240 / 255, 0.70)
    readonly property color surface: dark ? Qt.rgba(1, 1, 1, 0.06) : Qt.rgba(0, 0, 0, 0.05)
    readonly property color surfaceHover: dark ? Qt.rgba(1, 1, 1, 0.10) : Qt.rgba(0, 0, 0, 0.08)
    readonly property color surfaceActive: dark ? Qt.rgba(1, 1, 1, 0.14) : Qt.rgba(0, 0, 0, 0.10)
    readonly property color surfaceSubtle: dark ? Qt.rgba(1, 1, 1, 0.04) : Qt.rgba(0, 0, 0, 0.03)
    readonly property color codeBg: dark ? Qt.rgba(1, 1, 1, 0.05) : Qt.rgba(0, 0, 0, 0.035)

    // Borders / dividers.
    readonly property color border: dark ? Qt.rgba(1, 1, 1, 0.08) : Qt.rgba(0, 0, 0, 0.08)
    readonly property color borderStrong: dark ? Qt.rgba(1, 1, 1, 0.14) : Qt.rgba(0, 0, 0, 0.14)
    readonly property color divider: dark ? Qt.rgba(1, 1, 1, 0.08) : Qt.rgba(0, 0, 0, 0.08)

    // Text.
    readonly property color textPrimary: dark ? Qt.rgba(1, 1, 1, 0.70) : Qt.rgba(0, 0, 0, 0.70)
    readonly property color textStrong: dark ? Qt.rgba(1, 1, 1, 1.00) : Qt.rgba(0, 0, 0, 1.00)
    readonly property color textSecondary: dark ? "#9C9CA2" : "#767676"
    readonly property color textMuted: dark ? "#727278" : "#A1A1A6"
    readonly property color textDisabled: dark ? "#5C5C61" : "#C2C2C7"

    // Status tones.
    readonly property color success: dark ? "#00C853" : "#4CAF7D"
    readonly property color successSoft: dark ? "#153727" : "#E6F6EE"
    readonly property color warning: dark ? "#FF9800" : "#F0A050"
    readonly property color warningSoft: dark ? "#3A2A14" : "#FFF1DE"
    readonly property color danger: dark ? "#F44336" : "#E05555"
    readonly property color dangerSoft: dark ? "#421E1E" : "#FCE9E9"
    readonly property color info: dark ? "#5DA7FF" : "#377DFF"
    readonly property color infoSoft: dark ? "#172D4A" : "#E7F0FF"
    readonly property color neutralSoft: dark ? "#25252A" : "#ECECEF"

    // Tree/list selection.
    readonly property color selectionFill: accent
    readonly property color selectionForeground: accentOn
    readonly property color rowHover: surfaceHover
    readonly property color rowActive: surfaceActive

    // Window chrome.
    readonly property color sidebarBlurBlend: dark ? Qt.rgba(16 / 255, 16 / 255, 16 / 255, 0.8)
                                                   : Qt.rgba(1, 1, 1, 0.8)
    readonly property color sidebarBlurFallback: dark ? "#101010" : "#FFFFFF"
    readonly property color headerBlurFallback: dark ? "#181818" : "#F8F8F8"
    readonly property real headerOverlayOpacity: dark ? 0.6 : 0.7

    function withAlpha(color, alpha) {
        return Qt.rgba(color.r, color.g, color.b, alpha)
    }

    function clamp(value, minValue, maxValue) {
        return Math.max(minValue, Math.min(maxValue, Number(value)))
    }

    function mixColors(fromColor, toColor, ratio) {
        const t = clamp(ratio, 0, 1)
        const inverse = 1 - t
        return Qt.rgba(
            fromColor.r * inverse + toColor.r * t,
            fromColor.g * inverse + toColor.g * t,
            fromColor.b * inverse + toColor.b * t,
            fromColor.a * inverse + toColor.a * t)
    }
}

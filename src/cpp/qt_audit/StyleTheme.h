#pragma once
//  StyleTheme.h — Design system inspired by Style Mission Control UI
//  Colors, typography, and styling constants for the SEA Audit Dashboard

#include <QColor>
#include <QFont>
#include <QString>
#include <QPalette>
#include <QApplication>

namespace Style
{

// Primary Palette
// Style uses a very dark background with crisp white text and blue accents
namespace Colors
{
    // Backgrounds
    constexpr auto BG_PRIMARY      = "#0A0A0A";   // Near-black main background
    constexpr auto BG_SECONDARY    = "#111111";   // Card/panel background
    constexpr auto BG_TERTIARY     = "#1A1A1A";   // Elevated surface
    constexpr auto BG_HOVER        = "#1F1F1F";   // Hover state
    constexpr auto BG_CARD         = "#0F0F0F";   // Glassmorphism card base

    // Borders & Separators
    constexpr auto BORDER_SUBTLE   = "#222222";
    constexpr auto BORDER_ACCENT   = "#2A2A2A";
    constexpr auto BORDER_GLOW     = "#A67C52";   // Active border glow

    // Text
    constexpr auto TEXT_PRIMARY    = "#FFFFFF";
    constexpr auto TEXT_SECONDARY  = "#8A8A8A";
    constexpr auto TEXT_TERTIARY   = "#555555";
    constexpr auto TEXT_LABEL      = "#666666";

    // Accents — Brown (was blue)
    constexpr auto ACCENT_BLUE     = "#A67C52";   // Primary brown
    constexpr auto ACCENT_BLUE_L   = "#C49A6C";   // Lighter brown for hover
    constexpr auto ACCENT_CYAN     = "#E3C29E";   // Telemetry beige
    constexpr auto ACCENT_TEAL     = "#D2B48C";

    // Status Colors
    constexpr auto STATUS_OK       = "#00E676";   // Green — nominal
    constexpr auto STATUS_WARN     = "#FFB300";   // Amber — warning
    constexpr auto STATUS_CRIT     = "#FF1744";   // Red — critical
    constexpr auto STATUS_INFO     = "#E3C29E";   // Info brown

    // Gradients (expressed as start → end for QSS)
    constexpr auto GRAD_BLUE_START = "#A67C52";
    constexpr auto GRAD_BLUE_END   = "#D2B48C";
    constexpr auto GRAD_DARK_START = "#141414";
    constexpr auto GRAD_DARK_END   = "#0A0A0A";
}

// Typography
// Style, X.com, Tesla use clean modern fonts like Chirp, D-DIN, Gotham
namespace Fonts
{
    inline QFont createFont(int size, QFont::Weight weight = QFont::Normal)
    {
        QFont f;
        f.setFamilies({"Chirp", "D-DIN", "Gotham", "Inter", "sans-serif"});
        f.setPointSize(size);
        f.setWeight(weight);
        return f;
    }

    inline QFont heading()
    {
        QFont f = createFont(18, QFont::Bold);
        f.setLetterSpacing(QFont::AbsoluteSpacing, 2.0);
        return f;
    }
    inline QFont subheading()
    {
        QFont f = createFont(12, QFont::DemiBold);
        f.setLetterSpacing(QFont::AbsoluteSpacing, 1.5);
        return f;
    }
    inline QFont body()
    {
        return createFont(11, QFont::Normal);
    }
    inline QFont mono()
    {
        QFont f;
        f.setFamilies({"Chirp", "D-DIN", "JetBrains Mono", "Fira Code", "monospace"});
        f.setPointSize(10);
        return f;
    }
    inline QFont metric()
    {
        QFont f = createFont(28, QFont::Bold);
        f.setLetterSpacing(QFont::AbsoluteSpacing, -0.5);
        return f;
    }
    inline QFont metricSmall()
    {
        return createFont(20, QFont::Bold);
    }
    inline QFont label()
    {
        QFont f = createFont(9, QFont::Normal);
        f.setLetterSpacing(QFont::AbsoluteSpacing, 1.0);
        f.setCapitalization(QFont::AllUppercase);
        return f;
    }
    inline QFont title()
    {
        QFont f = createFont(24, QFont::Bold);
        f.setLetterSpacing(QFont::AbsoluteSpacing, 3.0);
        return f;
    }
}

// Global Stylesheet
QString globalStyleSheet();

// Apply Theme
void applyTheme(QApplication &app);

} // namespace Style

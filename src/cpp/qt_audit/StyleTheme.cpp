//  StyleTheme.cpp — Global stylesheet and palette application

#include "StyleTheme.h"
#include <QPalette>
#include <QFontDatabase>

namespace Style
{

QString globalStyleSheet()
{
    return QStringLiteral(R"(

/* Global Reset */
*
{
    margin: 0;
    padding: 0;
}

QWidget
{
    background-color: #0A0A0A;
    color: #FFFFFF;
    font-family: "Chirp", "D-DIN", "Gotham", "Inter", "Segoe UI", sans-serif;
    font-size: 11px;
}

/* Scroll Area */
QScrollArea
{
    border: none;
    background: transparent;
}
QScrollArea > QWidget > QWidget
{
    background: transparent;
}

/* Scrollbar — Minimal Style Style */
QScrollBar:vertical
{
    background: #0A0A0A;
    width: 6px;
    margin: 0;
    border: none;
}
QScrollBar::handle:vertical
{
    background: #333333;
    min-height: 30px;
    border-radius: 3px;
}
QScrollBar::handle:vertical:hover
{
    background: #A67C52;
}
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical
{
    height: 0;
}
QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical
{
    background: none;
}

QScrollBar:horizontal
{
    background: #0A0A0A;
    height: 6px;
    margin: 0;
    border: none;
}
QScrollBar::handle:horizontal
{
    background: #333333;
    min-width: 30px;
    border-radius: 3px;
}
QScrollBar::handle:horizontal:hover
{
    background: #A67C52;
}

/* Buttons — Style minimal */
QPushButton
{
    background-color: #1A1A1A;
    color: #FFFFFF;
    border: 1px solid #333333;
    padding: 10px 24px;
    font-family: "Chirp", "D-DIN", "Gotham", "Inter", sans-serif;
    font-size: 11px;
    font-weight: bold;
    letter-spacing: 2px;
    text-transform: uppercase;
    border-radius: 2px;
}
QPushButton:hover
{
    background-color: #A67C52;
    border-color: #A67C52;
}
QPushButton:pressed
{
    background-color: #8B633E;
}
QPushButton#refreshButton
{
    background-color: #A67C52;
    border: 1px solid #A67C52;
    padding: 10px 32px;
}
QPushButton#refreshButton:hover
{
    background-color: #C49A6C;
    border-color: #C49A6C;
}

/* Table Widget */
QTableWidget
{
    background-color: #0F0F0F;
    alternate-background-color: #111111;
    gridline-color: #1A1A1A;
    border: 1px solid #1A1A1A;
    selection-background-color: #A67C52;
    font-family: "JetBrains Mono", "Fira Code", monospace;
    font-size: 10px;
}
QTableWidget::item
{
    padding: 6px 12px;
    border-bottom: 1px solid #1A1A1A;
}
QHeaderView::section
{
    background-color: #111111;
    color: #666666;
    padding: 8px 12px;
    border: none;
    border-bottom: 1px solid #222222;
    font-family: "Chirp", "D-DIN", "Gotham", "Inter", sans-serif;
    font-size: 9px;
    font-weight: bold;
    letter-spacing: 1px;
    text-transform: uppercase;
}

/* Labels */
QLabel
{
    background: transparent;
    border: none;
}
QLabel#titleLabel
{
    font-family: "Chirp", "D-DIN", "Gotham", "Inter", sans-serif;
    font-size: 24px;
    font-weight: bold;
    letter-spacing: 3px;
    color: #FFFFFF;
}
QLabel#subtitleLabel
{
    font-family: "Chirp", "D-DIN", "Gotham", "Inter", sans-serif;
    font-size: 10px;
    color: #555555;
    letter-spacing: 1px;
}
QLabel#statusDot
{
    color: #00E676;
    font-size: 8px;
}

/* Frame / Card */
QFrame#card
{
    background-color: #0F0F0F;
    border: 1px solid #1A1A1A;
    border-radius: 4px;
}
QFrame#card:hover
{
    border-color: #A67C52;
}

/* ToolTip */
QToolTip
{
    background-color: #1A1A1A;
    color: #FFFFFF;
    border: 1px solid #333333;
    padding: 6px 10px;
    font-size: 10px;
}

/* Progress Bar */
QProgressBar
{
    background-color: #1A1A1A;
    border: none;
    border-radius: 2px;
    height: 4px;
    text-align: center;
    font-size: 0px;
}
QProgressBar::chunk
{
    background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
        stop:0 #A67C52, stop:1 #D2B48C);
    border-radius: 2px;
}

)");
}

void applyTheme(QApplication &app)
{
    // Try loading Roboto fonts (system should have them, or we use fallbacks)
    QFontDatabase::addApplicationFont(":/fonts/Roboto-Regular.ttf");
    QFontDatabase::addApplicationFont(":/fonts/RobotoCondensed-Bold.ttf");

    // Set application-wide palette
    QPalette palette;
    palette.setColor(QPalette::Window,          QColor(Colors::BG_PRIMARY));
    palette.setColor(QPalette::WindowText,      QColor(Colors::TEXT_PRIMARY));
    palette.setColor(QPalette::Base,            QColor(Colors::BG_SECONDARY));
    palette.setColor(QPalette::AlternateBase,   QColor(Colors::BG_TERTIARY));
    palette.setColor(QPalette::Text,            QColor(Colors::TEXT_PRIMARY));
    palette.setColor(QPalette::Button,          QColor(Colors::BG_TERTIARY));
    palette.setColor(QPalette::ButtonText,      QColor(Colors::TEXT_PRIMARY));
    palette.setColor(QPalette::Highlight,       QColor(Colors::ACCENT_BLUE));
    palette.setColor(QPalette::HighlightedText, QColor(Colors::TEXT_PRIMARY));
    palette.setColor(QPalette::ToolTipBase,     QColor(Colors::BG_TERTIARY));
    palette.setColor(QPalette::ToolTipText,     QColor(Colors::TEXT_PRIMARY));

    app.setPalette(palette);
    app.setStyleSheet(globalStyleSheet());
    app.setFont(Fonts::body());
}

} // namespace Style

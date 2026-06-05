//  SectionHeader.cpp — Painted section divider with blue accent line

#include "widgets/SectionHeader.h"
#include "StyleTheme.h"
#include <QPainter>
#include <QLinearGradient>

SectionHeader::SectionHeader(const QString &title, const QString &subtitle,
                             QWidget *parent)
    : QWidget(parent), m_title(title), m_subtitle(subtitle)
    {
    setMinimumHeight(subtitle.isEmpty() ? 40 : 55);
    setMaximumHeight(subtitle.isEmpty() ? 40 : 55);
}

void SectionHeader::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    // Subtle horizontal line
    p.setPen(QPen(QColor(Style::Colors::BORDER_SUBTLE), 1));
    p.drawLine(16, height() - 1, width(), height() - 1);

    // Title text
    p.setFont(Style::Fonts::subheading());
    p.setPen(QColor(Style::Colors::TEXT_PRIMARY));
    int textY = m_subtitle.isEmpty() ? (height() / 2 + 5) : 20;
    p.drawText(16, textY, m_title.toUpper());

    // Subtitle
    if (!m_subtitle.isEmpty())
    {
        p.setFont(Style::Fonts::label());
        p.setPen(QColor(Style::Colors::TEXT_TERTIARY));
        p.drawText(16, 38, m_subtitle);
    }
}

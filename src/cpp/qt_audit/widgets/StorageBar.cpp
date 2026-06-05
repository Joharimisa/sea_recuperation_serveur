//  StorageBar.cpp — Animated horizontal bar for storage partitions

#include "widgets/StorageBar.h"
#include "StyleTheme.h"
#include <QPainter>
#include <QLinearGradient>
#include <QEasingCurve>

StorageBar::StorageBar(QWidget *parent) : QWidget(parent)
{
    setMinimumHeight(50);
    m_animation = new QPropertyAnimation(this, "animatedPercent", this);
    m_animation->setDuration(1000);
    m_animation->setEasingCurve(QEasingCurve::OutCubic);
}

void StorageBar::setPartition(const StorageInfo &info)
{
    m_info = info;
    QString pctStr = info.usePercent;
    pctStr.remove('%');
    m_percent = pctStr.toDouble();

    m_animation->stop();
    m_animation->setStartValue(0.0);
    m_animation->setEndValue(m_percent);
    m_animation->start();
}

void StorageBar::setAnimatedPercent(double v)
{
    m_animatedPercent = v;
    update();
}

void StorageBar::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    const int barH = 6;
    const int barY = 30;
    const int barW = width() - 20;
    const int barX = 10;

    // Label: mount point + filesystem type
    p.setFont(Style::Fonts::mono());
    p.setPen(QColor(Style::Colors::TEXT_PRIMARY));
    p.drawText(barX, 14, m_info.mountPoint);

    p.setFont(Style::Fonts::label());
    p.setPen(QColor(Style::Colors::TEXT_TERTIARY));
    QString details = QString("%1  |  %2 / %3  |  %4")
        .arg(m_info.type, m_info.used, m_info.size, m_info.usePercent);
    int detailsWidth = p.fontMetrics().horizontalAdvance(details);
    p.drawText(width() - detailsWidth - 10, 14, details);

    // Background track
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(Style::Colors::BORDER_ACCENT));
    p.drawRoundedRect(barX, barY, barW, barH, 3, 3);

    // Fill bar
    double fillW = barW * (m_animatedPercent / 100.0);
    if (fillW > 0)
    {
        QLinearGradient grad(barX, 0, barX + fillW, 0);
        if (m_animatedPercent >= 90.0)
        {
            grad.setColorAt(0.0, QColor(Style::Colors::STATUS_CRIT));
            grad.setColorAt(1.0, QColor("#FF5252"));
        } else if (m_animatedPercent >= 70.0)
        {
            grad.setColorAt(0.0, QColor(Style::Colors::STATUS_WARN));
            grad.setColorAt(1.0, QColor("#FFC107"));
        } else
        {
            grad.setColorAt(0.0, QColor(Style::Colors::ACCENT_BLUE));
            grad.setColorAt(1.0, QColor(Style::Colors::ACCENT_CYAN));
        }
        p.setBrush(grad);
        p.drawRoundedRect(barX, barY, static_cast<int>(fillW), barH, 3, 3);
    }
}

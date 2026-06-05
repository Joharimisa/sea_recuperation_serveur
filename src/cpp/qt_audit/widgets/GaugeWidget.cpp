//  GaugeWidget.cpp — Animated radial gauge with Style aesthetics

#include "widgets/GaugeWidget.h"
#include "StyleTheme.h"
#include <QPainter>
#include <QPainterPath>
#include <QtMath>
#include <QEasingCurve>

GaugeWidget::GaugeWidget(const QString &label, const QString &unit,
                         double maxVal, QWidget *parent)
    : QWidget(parent), m_label(label), m_unit(unit), m_maxValue(maxVal)
    {
    setMinimumSize(160, 180);
    m_animation = new QPropertyAnimation(this, "animatedValue", this);
    m_animation->setDuration(1200);
    m_animation->setEasingCurve(QEasingCurve::OutCubic);
}

void GaugeWidget::setValue(double val)
{
    m_value = qBound(0.0, val, m_maxValue);
    m_animation->stop();
    m_animation->setStartValue(m_animatedValue);
    m_animation->setEndValue(m_value);
    m_animation->start();
}

void GaugeWidget::setAnimatedValue(double v)
{
    m_animatedValue = v;
    update();
}

void GaugeWidget::setColors(const QColor &normal, const QColor &warning, const QColor &critical)
{
    m_colorNormal = normal;
    m_colorWarning = warning;
    m_colorCritical = critical;
}

void GaugeWidget::setThresholds(double warnAt, double critAt)
{
    m_warnThreshold = warnAt;
    m_critThreshold = critAt;
}

void GaugeWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    const int side = qMin(width(), height() - 30);
    const int cx = width() / 2;
    const int cy = (height() - 30) / 2 + 5;
    const int radius = side / 2 - 12;
    const int arcWidth = 6;

    // Determine color based on value
    double percent = (m_maxValue > 0) ? (m_animatedValue / m_maxValue * 100.0) : 0.0;
    QColor activeColor = m_colorNormal;
    if (percent >= m_critThreshold) activeColor = m_colorCritical;
    else if (percent >= m_warnThreshold) activeColor = m_colorWarning;

    // Arc geometry: 240° sweep from 150° (bottom-left) to 30° (bottom-right)
    const double startAngle = 150.0;
    const double totalSweep = 240.0;
    const double valueSweep = totalSweep * (m_animatedValue / m_maxValue);

    QRectF arcRect(cx - radius, cy - radius, radius * 2, radius * 2);

    // Background track
    QPen trackPen(QColor(Style::Colors::BORDER_ACCENT), arcWidth, Qt::SolidLine, Qt::RoundCap);
    p.setPen(trackPen);
    p.drawArc(arcRect, startAngle * 16, totalSweep * 16);

    // Active arc
    QPen activePen(activeColor, arcWidth + 1, Qt::SolidLine, Qt::RoundCap);
    p.setPen(activePen);
    p.drawArc(arcRect, startAngle * 16, valueSweep * 16);

    // Glow effect
    QColor glowColor = activeColor;
    glowColor.setAlpha(40);
    QPen glowPen(glowColor, arcWidth + 8, Qt::SolidLine, Qt::RoundCap);
    p.setPen(glowPen);
    p.drawArc(arcRect, startAngle * 16, valueSweep * 16);

    // Center value text
    p.setPen(Qt::NoPen);

    // Value
    QString valueStr = QString::number(m_animatedValue, 'f', 1);
    p.setFont(Style::Fonts::metric());
    p.setPen(QColor(Style::Colors::TEXT_PRIMARY));
    QRectF valueRect(cx - radius, cy - 20, radius * 2, 40);
    p.drawText(valueRect, Qt::AlignCenter, valueStr);

    // Unit
    p.setFont(Style::Fonts::label());
    p.setPen(QColor(Style::Colors::TEXT_TERTIARY));
    QRectF unitRect(cx - radius, cy + 18, radius * 2, 20);
    p.drawText(unitRect, Qt::AlignCenter, m_unit);

    // Label below gauge
    p.setFont(Style::Fonts::label());
    p.setPen(QColor(Style::Colors::TEXT_SECONDARY));
    QRectF labelRect(0, height() - 22, width(), 20);
    p.drawText(labelRect, Qt::AlignCenter, m_label.toUpper());
}

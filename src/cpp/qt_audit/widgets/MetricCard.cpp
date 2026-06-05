//  MetricCard.cpp — Style-style metric display card

#include "widgets/MetricCard.h"
#include "StyleTheme.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

MetricCard::MetricCard(const QString &label, const QString &value,
                       const QString &iconText, QWidget *parent)
    : QFrame(parent)
    {
    setObjectName("card");
    setFrameShape(QFrame::NoFrame);
    setMinimumHeight(80);

    setStyleSheet(QStringLiteral(
        "MetricCard {"
        "  background-color: %1;"
        "  border: 1px solid %2;"
        "  border-radius: 4px;"
        "  padding: 12px 16px;"
        "}"
        "MetricCard:hover {"
        "  border-color: %3;"
        "}"
    ).arg(Style::Colors::BG_CARD,
          Style::Colors::BORDER_SUBTLE,
          Style::Colors::ACCENT_BLUE));

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(16, 12, 16, 12);
    mainLayout->setSpacing(6);

    // Top row: icon + label
    auto *topRow = new QHBoxLayout();
    topRow->setSpacing(8);

    if (!iconText.isEmpty())
    {
        m_iconWidget = new QLabel(iconText, this);
        m_iconWidget->setFont(Style::Fonts::body());
        m_iconWidget->setStyleSheet(
            QStringLiteral("color: %1; font-size: 14px;").arg(Style::Colors::ACCENT_CYAN));
        topRow->addWidget(m_iconWidget);
    } else
    {
        m_iconWidget = nullptr;
    }

    m_labelWidget = new QLabel(label.toUpper(), this);
    m_labelWidget->setFont(Style::Fonts::label());
    m_labelWidget->setStyleSheet(
        QStringLiteral("color: %1;").arg(Style::Colors::TEXT_LABEL));
    topRow->addWidget(m_labelWidget);
    topRow->addStretch();

    mainLayout->addLayout(topRow);

    // Value
    m_valueWidget = new QLabel(value, this);
    m_valueWidget->setFont(Style::Fonts::metricSmall());
    m_valueWidget->setStyleSheet(
        QStringLiteral("color: %1; font-size: 18px;").arg(Style::Colors::TEXT_PRIMARY));
    m_valueWidget->setWordWrap(true);
    mainLayout->addWidget(m_valueWidget);
}

void MetricCard::setValue(const QString &value)
{
    m_valueWidget->setText(value);
}

void MetricCard::setStatus(const QString &color)
{
    m_valueWidget->setStyleSheet(
        QStringLiteral("color: %1; font-size: 18px;").arg(color));
}

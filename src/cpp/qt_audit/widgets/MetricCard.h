#pragma once
//  MetricCard.h — Key/value card with optional icon indicator

#include <QFrame>
#include <QLabel>
#include <QString>

class MetricCard : public QFrame
{
    Q_OBJECT

public:
    explicit MetricCard(const QString &label, const QString &value = "—",
                        const QString &iconText = "", QWidget *parent = nullptr);

    void setValue(const QString &value);
    void setStatus(const QString &color);  // "#00E676", "#FFB300", "#FF1744"

    QSize minimumSizeHint() const override { return {200, 80}; }

private:
    QLabel *m_labelWidget;
    QLabel *m_valueWidget;
    QLabel *m_iconWidget;
};

#pragma once
//  GaugeWidget.h — Animated radial gauge (Style telemetry style)

#include <QWidget>
#include <QPropertyAnimation>
#include <QTimer>

class GaugeWidget : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(double animatedValue READ animatedValue WRITE setAnimatedValue)

public:
    explicit GaugeWidget(const QString &label, const QString &unit = "%",
                         double maxVal = 100.0, QWidget *parent = nullptr);

    void setValue(double val);
    void setColors(const QColor &normal, const QColor &warning, const QColor &critical);
    void setThresholds(double warnAt, double critAt);

    double animatedValue() const { return m_animatedValue; }
    void setAnimatedValue(double v);

    QSize minimumSizeHint() const override { return {160, 180}; }
    QSize sizeHint() const override { return {180, 200}; }

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QString m_label;
    QString m_unit;
    double  m_value         = 0.0;
    double  m_animatedValue = 0.0;
    double  m_maxValue      = 100.0;
    double  m_warnThreshold = 70.0;
    double  m_critThreshold = 90.0;

    QColor m_colorNormal   = QColor("#00E676");
    QColor m_colorWarning  = QColor("#FFB300");
    QColor m_colorCritical = QColor("#FF1744");

    QPropertyAnimation *m_animation = nullptr;
};

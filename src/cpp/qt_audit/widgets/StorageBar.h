#pragma once
//  StorageBar.h — Horizontal storage usage bar widget

#include <QWidget>
#include <QPropertyAnimation>
#include "SystemCollector.h"

class StorageBar : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(double animatedPercent READ animatedPercent WRITE setAnimatedPercent)

public:
    explicit StorageBar(QWidget *parent = nullptr);
    void setPartition(const StorageInfo &info);

    double animatedPercent() const { return m_animatedPercent; }
    void setAnimatedPercent(double v);

    QSize minimumSizeHint() const override { return {300, 50}; }

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    StorageInfo m_info;
    double m_percent = 0.0;
    double m_animatedPercent = 0.0;
    QPropertyAnimation *m_animation = nullptr;
};

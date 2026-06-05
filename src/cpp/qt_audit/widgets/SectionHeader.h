#pragma once
//  SectionHeader.h — Section divider with Style horizontal rule accent

#include <QWidget>
#include <QLabel>
#include <QString>

class SectionHeader : public QWidget
{
    Q_OBJECT

public:
    explicit SectionHeader(const QString &title, const QString &subtitle = "",
                           QWidget *parent = nullptr);

    QSize minimumSizeHint() const override { return {200, 40}; }

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QString m_title;
    QString m_subtitle;
};

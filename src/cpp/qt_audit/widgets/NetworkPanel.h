#pragma once
//  NetworkPanel.h — Network info panel with connection indicator

#include <QFrame>
#include <QLabel>
#include <QGridLayout>
#include "SystemCollector.h"

class NetworkPanel : public QFrame
{
    Q_OBJECT

public:
    explicit NetworkPanel(QWidget *parent = nullptr);
    void setData(const NetworkInfo &info);

private:
    QLabel *addRow(QGridLayout *grid, int row, const QString &label, const QString &value = "—");
    QLabel *m_iface, *m_privateIP, *m_publicIP, *m_subnet, *m_gateway;
    QLabel *m_dns, *m_activeIfaces, *m_mac, *m_connections;
};

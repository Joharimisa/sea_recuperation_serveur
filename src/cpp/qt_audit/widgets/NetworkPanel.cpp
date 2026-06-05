//  NetworkPanel.cpp — Network data display grid

#include "widgets/NetworkPanel.h"
#include "StyleTheme.h"

NetworkPanel::NetworkPanel(QWidget *parent) : QFrame(parent)
{
    setObjectName("card");
    setStyleSheet(QStringLiteral(
        "NetworkPanel { background-color: %1; border: 1px solid %2; border-radius: 4px; }"
        "NetworkPanel:hover { border-color: %3; }"
    ).arg(Style::Colors::BG_CARD, Style::Colors::BORDER_SUBTLE, Style::Colors::ACCENT_BLUE));

    auto *grid = new QGridLayout(this);
    grid->setContentsMargins(20, 16, 20, 16);
    grid->setHorizontalSpacing(24);
    grid->setVerticalSpacing(8);

    int row = 0;
    m_iface       = addRow(grid, row++, "Interface principale");
    m_privateIP   = addRow(grid, row++, "Adresse IP Privée");
    m_publicIP    = addRow(grid, row++, "Adresse IP Publique");
    m_subnet      = addRow(grid, row++, "Masque Sous-Réseau");
    m_gateway     = addRow(grid, row++, "Passerelle (GW)");
    m_dns         = addRow(grid, row++, "Serveurs DNS");
    m_activeIfaces= addRow(grid, row++, "Interfaces Actives");
    m_mac         = addRow(grid, row++, "Adresse MAC");
    m_connections = addRow(grid, row++, "Connexions Réseau");
}

QLabel* NetworkPanel::addRow(QGridLayout *grid, int row,
                              const QString &label, const QString &value)
                              {
    auto *lbl = new QLabel(label.toUpper(), this);
    lbl->setFont(Style::Fonts::label());
    lbl->setStyleSheet(QStringLiteral("color: %1;").arg(Style::Colors::TEXT_LABEL));
    grid->addWidget(lbl, row, 0);

    auto *val = new QLabel(value, this);
    val->setFont(Style::Fonts::mono());
    val->setStyleSheet(QStringLiteral("color: %1;").arg(Style::Colors::TEXT_PRIMARY));
    val->setTextInteractionFlags(Qt::TextSelectableByMouse);
    grid->addWidget(val, row, 1);

    return val;
}

void NetworkPanel::setData(const NetworkInfo &info)
{
    m_iface->setText(info.mainInterface.isEmpty() ? "N/A" : info.mainInterface);
    m_privateIP->setText(info.privateIP.isEmpty() ? "N/A" : info.privateIP);
    m_publicIP->setText(info.publicIP.isEmpty() ? "N/A" : info.publicIP);
    m_subnet->setText(info.subnetMask);
    m_gateway->setText(info.gateway.isEmpty() ? "N/A" : info.gateway);
    m_dns->setText(info.dnsServers.isEmpty() ? "N/A" : info.dnsServers);
    m_activeIfaces->setText(info.activeInterfaces.isEmpty() ? "N/A" : info.activeInterfaces);
    m_mac->setText(info.macAddress.isEmpty() ? "N/A" : info.macAddress);
    m_connections->setText(QString::number(info.activeConnections) + " actives");

    // Highlight public IP in cyan
    if (!info.publicIP.isEmpty() && info.publicIP != "N/A")
    {
        m_publicIP->setStyleSheet(
            QStringLiteral("color: %1;").arg(Style::Colors::ACCENT_CYAN));
    }
}

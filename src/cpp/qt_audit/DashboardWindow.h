#pragma once
//  DashboardWindow.h — Main Style-styled audit dashboard window

#include <QMainWindow>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QProgressBar>
#include <QTimer>

#include "SystemCollector.h"
#include "widgets/GaugeWidget.h"
#include "widgets/MetricCard.h"
#include "widgets/SectionHeader.h"
#include "widgets/ProcessTable.h"
#include "widgets/NetworkPanel.h"
#include "widgets/StorageBar.h"

class DashboardWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit DashboardWindow(QWidget *parent = nullptr);

private slots:
    void startCollection();
    void onCollectionFinished(const AuditData &data);
    void onProgressChanged(int percent, const QString &section);

private:
    void buildUI();
    void populateData(const AuditData &data);
    QWidget* createTitleBar();
    QWidget* createMetadataSection();
    QWidget* createOsSection();
    QWidget* createHardwareSection();
    QWidget* createNetworkSection();
    QWidget* createProcessSection();
    QWidget* createSoftwareSection();
    QWidget* createSecuritySection();

    // UI components
    QScrollArea *m_scrollArea = nullptr;
    QWidget     *m_contentWidget = nullptr;
    QVBoxLayout *m_mainLayout = nullptr;

    // Title bar
    QLabel      *m_statusDot = nullptr;
    QLabel      *m_statusLabel = nullptr;
    QPushButton *m_refreshBtn = nullptr;
    QProgressBar *m_progressBar = nullptr;

    // Metadata cards
    MetricCard *m_cardDate = nullptr, *m_cardUser = nullptr, *m_cardVersion = nullptr;

    // OS cards
    MetricCard *m_cardDistro = nullptr, *m_cardKernel = nullptr, *m_cardHostname = nullptr;
    MetricCard *m_cardFqdn = nullptr, *m_cardTimezone = nullptr, *m_cardUptime = nullptr;
    MetricCard *m_cardBootDate = nullptr;

    // Hardware
    MetricCard *m_cardCpuModel = nullptr, *m_cardArch = nullptr;
    MetricCard *m_cardCoresPhys = nullptr, *m_cardCoresLog = nullptr;
    MetricCard *m_cardFreq = nullptr, *m_cardTemp = nullptr;
    GaugeWidget *m_gaugeRAM = nullptr, *m_gaugeSwap = nullptr, *m_gaugeCPU = nullptr;
    MetricCard *m_cardMemDetail = nullptr, *m_cardSwapDetail = nullptr;
    MetricCard *m_cardDiskCount = nullptr;
    QVBoxLayout *m_storageLayout = nullptr;

    // Network
    NetworkPanel *m_networkPanel = nullptr;

    // Processes
    GaugeWidget  *m_gaugeCpuLoad = nullptr;
    MetricCard   *m_cardTotalProcs = nullptr, *m_cardLoadAvg = nullptr;
    ProcessTable *m_tableCpu = nullptr, *m_tableMem = nullptr;

    // Software
    MetricCard *m_cardPkgMgr = nullptr, *m_cardPkgCount = nullptr, *m_cardUpdates = nullptr;
    MetricCard *m_cardBash = nullptr, *m_cardPython = nullptr, *m_cardGcc = nullptr;

    // Security
    MetricCard *m_cardLocalUsers = nullptr, *m_cardConnected = nullptr;
    MetricCard *m_cardSSH = nullptr, *m_cardSudo = nullptr;
    QTableWidget *m_sessionTable = nullptr;

    // Collector
    SystemCollector *m_collector = nullptr;
    QTimer *m_autoRefreshTimer = nullptr;
};

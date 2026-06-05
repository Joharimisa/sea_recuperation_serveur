//  DashboardWindow.cpp — Main dashboard implementation
//  Layout mirrors the 7 sections of audit_system.sh in Style visual style

#include "DashboardWindow.h"
#include "StyleTheme.h"
#include <QApplication>
#include <QScreen>
#include <QHeaderView>
#include <QtConcurrent/QtConcurrent>
#include <QFutureWatcher>

//  Constructor
DashboardWindow::DashboardWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("SEA");
    setMinimumSize(1100, 700);

    // Center and size the window
    if (auto *screen = QApplication::primaryScreen())
    {
        QSize screenSize = screen->availableSize();
        resize(qMin(1400, screenSize.width() - 100),
               qMin(900,  screenSize.height() - 100));
        move((screenSize.width() - width()) / 2,
             (screenSize.height() - height()) / 2);
    }

    m_collector = new SystemCollector(this);
    connect(m_collector, &SystemCollector::progressChanged,
            this, &DashboardWindow::onProgressChanged);

    buildUI();

    // Auto-start collection
    QTimer::singleShot(300, this, &DashboardWindow::startCollection);
}

//  Build entire UI
void DashboardWindow::buildUI()
{
    auto *centralWidget = new QWidget(this);
    auto *outerLayout   = new QVBoxLayout(centralWidget);
    outerLayout->setContentsMargins(0, 0, 0, 0);
    outerLayout->setSpacing(0);

    // Title Bar
    outerLayout->addWidget(createTitleBar());

    // Progress bar
    m_progressBar = new QProgressBar(this);
    m_progressBar->setMaximum(100);
    m_progressBar->setValue(0);
    m_progressBar->setMaximumHeight(2);
    m_progressBar->setTextVisible(false);
    outerLayout->addWidget(m_progressBar);

    // Scrollable Content
    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_contentWidget = new QWidget();
    m_mainLayout = new QVBoxLayout(m_contentWidget);
    m_mainLayout->setContentsMargins(32, 24, 32, 40);
    m_mainLayout->setSpacing(20);

        m_mainLayout->addWidget(createMetadataSection());

        m_mainLayout->addWidget(createOsSection());

        m_mainLayout->addWidget(createHardwareSection());

        m_mainLayout->addWidget(createNetworkSection());

        m_mainLayout->addWidget(createProcessSection());

        m_mainLayout->addWidget(createSoftwareSection());

        m_mainLayout->addWidget(createSecuritySection());

    m_mainLayout->addStretch();

    m_scrollArea->setWidget(m_contentWidget);
    outerLayout->addWidget(m_scrollArea);

    setCentralWidget(centralWidget);
}

//  Title Bar
QWidget* DashboardWindow::createTitleBar()
{
    auto *bar = new QWidget(this);
    bar->setStyleSheet(QStringLiteral(
        "background-color: %1; border-bottom: 1px solid %2;")
        .arg(Style::Colors::BG_SECONDARY, Style::Colors::BORDER_SUBTLE));
    bar->setFixedHeight(64);

    auto *layout = new QHBoxLayout(bar);
    layout->setContentsMargins(32, 0, 32, 0);

    // Logo / Title
    auto *titleLabel = new QLabel("SEA", bar);
    titleLabel->setObjectName("titleLabel");
    layout->addWidget(titleLabel);

    auto *sep = new QLabel("  ·  ", bar);
    sep->setStyleSheet(QStringLiteral("color: %1;").arg(Style::Colors::TEXT_TERTIARY));
    layout->addWidget(sep);

    auto *subtitleLabel = new QLabel("SYSTÈME D'EXTRACTION ET D'AUDIT", bar);
    subtitleLabel->setObjectName("subtitleLabel");
    layout->addWidget(subtitleLabel);

    layout->addStretch();

    // Status indicator
    m_statusDot = new QLabel("●", bar);
    m_statusDot->setObjectName("statusDot");
    m_statusDot->setStyleSheet(QStringLiteral("color: %1; font-size: 10px;")
                                .arg(Style::Colors::STATUS_OK));
    layout->addWidget(m_statusDot);

    m_statusLabel = new QLabel("EN ATTENTE", bar);
    m_statusLabel->setFont(Style::Fonts::label());
    m_statusLabel->setStyleSheet(QStringLiteral("color: %1;").arg(Style::Colors::TEXT_SECONDARY));
    layout->addWidget(m_statusLabel);

    layout->addSpacing(24);

    // Refresh button
    m_refreshBtn = new QPushButton("ACTUALISER", bar);
    m_refreshBtn->setObjectName("refreshButton");
    m_refreshBtn->setCursor(Qt::PointingHandCursor);
    connect(m_refreshBtn, &QPushButton::clicked, this, &DashboardWindow::startCollection);
    layout->addWidget(m_refreshBtn);

    return bar;
}

//  Section Builders

QWidget* DashboardWindow::createMetadataSection()
{
    auto *section = new QWidget();
    auto *layout = new QVBoxLayout(section);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    layout->addWidget(new SectionHeader("Prélèvement d'Information", "Métadonnées du rapport"));

    auto *grid = new QHBoxLayout();
    grid->setSpacing(12);
    m_cardDate    = new MetricCard("Date du rapport", "—");
    m_cardUser    = new MetricCard("Exécuté par", "—");
    m_cardVersion = new MetricCard("Version du script", "—");
    grid->addWidget(m_cardDate);
    grid->addWidget(m_cardUser);
    grid->addWidget(m_cardVersion);
    layout->addLayout(grid);

    return section;
}

QWidget* DashboardWindow::createOsSection()
{
    auto *section = new QWidget();
    auto *layout = new QVBoxLayout(section);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    layout->addWidget(new SectionHeader("Système d'Exploitation et Noyau"));

    auto *row1 = new QHBoxLayout();
    row1->setSpacing(12);
    m_cardDistro   = new MetricCard("Distribution", "—");
    m_cardKernel   = new MetricCard("Version du noyau", "—");
    m_cardHostname = new MetricCard("Nom de la machine", "—");
    row1->addWidget(m_cardDistro);
    row1->addWidget(m_cardKernel);
    row1->addWidget(m_cardHostname);
    layout->addLayout(row1);

    auto *row2 = new QHBoxLayout();
    row2->setSpacing(12);
    m_cardFqdn     = new MetricCard("FQDN", "—");
    m_cardTimezone = new MetricCard("Fuseau horaire", "—");
    m_cardUptime   = new MetricCard("Temps d'activité", "—");
    m_cardBootDate = new MetricCard("Date de démarrage", "—");
    row2->addWidget(m_cardFqdn);
    row2->addWidget(m_cardTimezone);
    row2->addWidget(m_cardUptime);
    row2->addWidget(m_cardBootDate);
    layout->addLayout(row2);

    return section;
}

QWidget* DashboardWindow::createHardwareSection()
{
    auto *section = new QWidget();
    auto *layout = new QVBoxLayout(section);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    layout->addWidget(new SectionHeader("Matériel (CPU, RAM, Disques)"));

    // CPU Info row
    auto *cpuRow = new QHBoxLayout();
    cpuRow->setSpacing(12);
    m_cardCpuModel = new MetricCard("Modèle CPU", "—");
    m_cardArch     = new MetricCard("Architecture", "—");
    m_cardCoresPhys = new MetricCard("Cœurs Physiques", "—");
    m_cardCoresLog  = new MetricCard("Cœurs Logiques", "—");
    cpuRow->addWidget(m_cardCpuModel, 2);
    cpuRow->addWidget(m_cardArch, 1);
    cpuRow->addWidget(m_cardCoresPhys, 1);
    cpuRow->addWidget(m_cardCoresLog, 1);
    layout->addLayout(cpuRow);

    // Frequency & Temperature
    auto *freqRow = new QHBoxLayout();
    freqRow->setSpacing(12);
    m_cardFreq = new MetricCard("Fréquence (Max/Min/Actuelle)", "—");
    m_cardTemp = new MetricCard("Température CPU", "—");
    freqRow->addWidget(m_cardFreq, 2);
    freqRow->addWidget(m_cardTemp, 1);
    layout->addLayout(freqRow);

    // Gauges: RAM, Swap, CPU
    auto *gaugeRow = new QHBoxLayout();
    gaugeRow->setSpacing(16);
    gaugeRow->setAlignment(Qt::AlignCenter);

    m_gaugeRAM  = new GaugeWidget("Mémoire RAM", "%");
    m_gaugeSwap = new GaugeWidget("Swap", "%");
    m_gaugeCPU  = new GaugeWidget("CPU Usage", "%");

    gaugeRow->addStretch();
    gaugeRow->addWidget(m_gaugeRAM);
    gaugeRow->addWidget(m_gaugeSwap);
    gaugeRow->addWidget(m_gaugeCPU);
    gaugeRow->addStretch();
    layout->addLayout(gaugeRow);

    // Memory & Swap details
    auto *memRow = new QHBoxLayout();
    memRow->setSpacing(12);
    m_cardMemDetail  = new MetricCard("Mémoire", "—");
    m_cardSwapDetail = new MetricCard("Swap", "—");
    m_cardDiskCount  = new MetricCard("Disques Physiques", "—");
    memRow->addWidget(m_cardMemDetail);
    memRow->addWidget(m_cardSwapDetail);
    memRow->addWidget(m_cardDiskCount);
    layout->addLayout(memRow);

    m_storageLayout = new QVBoxLayout();
    layout->addLayout(m_storageLayout);

    return section;
}

QWidget* DashboardWindow::createNetworkSection()
{
    auto *section = new QWidget();
    auto *layout = new QVBoxLayout(section);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    layout->addWidget(new SectionHeader("Réseau"));

    m_networkPanel = new NetworkPanel();
    layout->addWidget(m_networkPanel);

    return section;
}

QWidget* DashboardWindow::createProcessSection()
{
    auto *section = new QWidget();
    auto *layout = new QVBoxLayout(section);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    layout->addWidget(new SectionHeader("Charge Système & Top Processus"));

    // Overview row
    auto *overviewRow = new QHBoxLayout();
    overviewRow->setSpacing(12);
    m_cardTotalProcs = new MetricCard("Processus Totaux", "—");
    m_cardLoadAvg    = new MetricCard("Charge Moyenne (1m, 5m, 15m)", "—");
    overviewRow->addWidget(m_cardTotalProcs, 1);
    overviewRow->addWidget(m_cardLoadAvg, 2);
    layout->addLayout(overviewRow);

    // Tables side by side
    auto *tableRow = new QHBoxLayout();
    tableRow->setSpacing(16);

    auto *cpuBox = new QVBoxLayout();
    auto *cpuLabel = new QLabel("TOP 3 — CPU");
    cpuLabel->setFont(Style::Fonts::label());
    cpuLabel->setStyleSheet(QStringLiteral("color: %1;").arg(Style::Colors::TEXT_SECONDARY));
    cpuBox->addWidget(cpuLabel);
    m_tableCpu = new ProcessTable(ProcessTable::CPU);
    cpuBox->addWidget(m_tableCpu);
    tableRow->addLayout(cpuBox);

    auto *memBox = new QVBoxLayout();
    auto *memLabel = new QLabel("TOP 3 — MÉMOIRE");
    memLabel->setFont(Style::Fonts::label());
    memLabel->setStyleSheet(QStringLiteral("color: %1;").arg(Style::Colors::TEXT_SECONDARY));
    memBox->addWidget(memLabel);
    m_tableMem = new ProcessTable(ProcessTable::Memory);
    memBox->addWidget(m_tableMem);
    tableRow->addLayout(memBox);

    layout->addLayout(tableRow);

    return section;
}

QWidget* DashboardWindow::createSoftwareSection()
{
    auto *section = new QWidget();
    auto *layout = new QVBoxLayout(section);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    layout->addWidget(new SectionHeader("Logiciels et Paquets"));

    auto *row1 = new QHBoxLayout();
    row1->setSpacing(12);
    m_cardPkgMgr   = new MetricCard("Gestionnaire", "—");
    m_cardPkgCount = new MetricCard("Paquets Installés", "—");
    m_cardUpdates  = new MetricCard("Mises à Jour Disponibles", "—");
    row1->addWidget(m_cardPkgMgr);
    row1->addWidget(m_cardPkgCount);
    row1->addWidget(m_cardUpdates);
    layout->addLayout(row1);

    auto *row2 = new QHBoxLayout();
    row2->setSpacing(12);
    m_cardBash   = new MetricCard("Version Bash", "—");
    m_cardPython = new MetricCard("Version Python 3", "—");
    m_cardGcc    = new MetricCard("Version GCC", "—");
    row2->addWidget(m_cardBash);
    row2->addWidget(m_cardPython);
    row2->addWidget(m_cardGcc);
    layout->addLayout(row2);

    return section;
}

QWidget* DashboardWindow::createSecuritySection()
{
    auto *section = new QWidget();
    auto *layout = new QVBoxLayout(section);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    layout->addWidget(new SectionHeader("Sécurité et Utilisateurs"));

    auto *row1 = new QHBoxLayout();
    row1->setSpacing(12);
    m_cardLocalUsers = new MetricCard("Utilisateurs Locaux", "—");
    m_cardConnected  = new MetricCard("Utilisateurs Connectés", "—");
    m_cardSSH        = new MetricCard("Sessions SSH", "—");
    m_cardSudo       = new MetricCard("Privilèges Sudo", "—");
    row1->addWidget(m_cardLocalUsers);
    row1->addWidget(m_cardConnected);
    row1->addWidget(m_cardSSH);
    row1->addWidget(m_cardSudo);
    layout->addLayout(row1);

    // Active sessions table
    auto *sessLabel = new QLabel("SESSIONS ACTIVES DÉTAILLÉES");
    sessLabel->setFont(Style::Fonts::label());
    sessLabel->setStyleSheet(QStringLiteral("color: %1;").arg(Style::Colors::TEXT_SECONDARY));
    layout->addWidget(sessLabel);

    m_sessionTable = new QTableWidget(0, 3);
    m_sessionTable->setHorizontalHeaderLabels({"UTILISATEUR", "TERMINAL", "CONNEXION"});
    m_sessionTable->setAlternatingRowColors(true);
    m_sessionTable->setShowGrid(false);
    m_sessionTable->setFrameShape(QFrame::NoFrame);
    m_sessionTable->verticalHeader()->setVisible(false);
    m_sessionTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_sessionTable->horizontalHeader()->setStretchLastSection(true);
    m_sessionTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_sessionTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_sessionTable->setMaximumHeight(140);
    layout->addWidget(m_sessionTable);

    return section;
}

//  Data Collection (async via QtConcurrent)
void DashboardWindow::startCollection()
{
    m_refreshBtn->setEnabled(false);
    m_refreshBtn->setText("COLLECTE...");
    m_statusDot->setStyleSheet(QStringLiteral("color: %1; font-size: 10px;")
                                .arg(Style::Colors::STATUS_WARN));
    m_statusLabel->setText("COLLECTE EN COURS");
    m_progressBar->setValue(0);

    auto *watcher = new QFutureWatcher<AuditData>(this);
    connect(watcher, &QFutureWatcher<AuditData>::finished, this, [this, watcher]()
    {
        AuditData data = watcher->result();
        onCollectionFinished(data);
        watcher->deleteLater();
    });

    QFuture<AuditData> future = QtConcurrent::run([this]()
    {
        return m_collector->collectAll();
    });
    watcher->setFuture(future);
}

void DashboardWindow::onProgressChanged(int percent, const QString &section)
{
    QMetaObject::invokeMethod(this, [this, percent, section]()
    {
        m_progressBar->setValue(percent);
        m_statusLabel->setText(section.toUpper());
    }, Qt::QueuedConnection);
}

void DashboardWindow::onCollectionFinished(const AuditData &data)
{
    populateData(data);

    m_refreshBtn->setEnabled(true);
    m_refreshBtn->setText("ACTUALISER");
    m_statusDot->setStyleSheet(QStringLiteral("color: %1; font-size: 10px;")
                                .arg(Style::Colors::STATUS_OK));
    m_statusLabel->setText("NOMINAL — DONNÉES À JOUR");
    m_progressBar->setValue(100);
}

//  Populate all widgets with collected data
void DashboardWindow::populateData(const AuditData &data)
{
    if (!m_cardDate) return; // Basic sanity check

    m_cardDate->setValue(data.metadata.reportDate);
    m_cardUser->setValue(data.metadata.initiator);
    m_cardVersion->setValue(data.metadata.scriptVersion);

    m_cardDistro->setValue(data.os.distroName + " " + data.os.distroVersion);
    m_cardKernel->setValue(data.os.kernelVersion);
    m_cardHostname->setValue(data.os.hostname);
    m_cardFqdn->setValue(data.os.fqdn);
    m_cardTimezone->setValue(data.os.timezone);
    m_cardUptime->setValue(data.os.uptimeHuman);
    m_cardBootDate->setValue(data.os.bootDate);

    m_cardCpuModel->setValue(data.hardware.cpu.model);
    m_cardArch->setValue(data.hardware.cpu.architecture);
    m_cardCoresPhys->setValue(QString::number(data.hardware.cpu.physicalCores));
    m_cardCoresLog->setValue(QString::number(data.hardware.cpu.logicalCores));

    const auto &cpu = data.hardware.cpu;
    m_cardFreq->setValue(QString("%1 MHz (Max) / %2 MHz (Min) / %3 MHz (Act.)")
        .arg(cpu.freqMax.isEmpty() ? "N/A" : cpu.freqMax,
             cpu.freqMin.isEmpty() ? "N/A" : cpu.freqMin,
             cpu.freqCurrent.isEmpty() ? "N/A" : cpu.freqCurrent));

    m_cardTemp->setValue(cpu.temperature);
    if (cpu.temperature != "N/A")
    {
        double temp = cpu.temperature.split(' ').first().toDouble();
        m_cardTemp->setStatus(temp >= 80 ? Style::Colors::STATUS_CRIT :
                              temp >= 60 ? Style::Colors::STATUS_WARN : Style::Colors::STATUS_OK);
    }

    m_gaugeRAM->setValue(data.hardware.memory.usedPercent);
    m_gaugeSwap->setValue(data.hardware.memory.swapPercent);
    m_gaugeCPU->setValue(data.systemLoad.cpuUsagePercent);

    m_cardMemDetail->setValue(QString("Utilisé: %1 / Total: %2 / Disponible: %3")
        .arg(data.hardware.memory.usedStr, data.hardware.memory.totalStr, data.hardware.memory.availableStr));
    
    m_cardSwapDetail->setValue(QString("Utilisé: %1 / Total: %2")
        .arg(data.hardware.memory.swapUsedStr, data.hardware.memory.swapTotalStr));

    m_cardDiskCount->setValue(QString::number(data.hardware.physicalDisks));

    // Safely clear the dynamic storage layout without wild casts
    QLayoutItem *child;
    while ((child = m_storageLayout->takeAt(0)) != nullptr)
    {
        if (QWidget *widget = child->widget())
        {
            widget->deleteLater();
        }
        delete child;
    }

    if (!data.hardware.allPartitions.empty())
    {
        auto *partHeader = new QLabel("PARTITIONS ACTIVES (HORS TMPFS)");
        partHeader->setFont(Style::Fonts::label());
        partHeader->setStyleSheet(QStringLiteral("color: %1;").arg(Style::Colors::TEXT_SECONDARY));
        m_storageLayout->addWidget(partHeader);

        for (const auto &part : data.hardware.allPartitions)
        {
            auto *bar = new StorageBar();
            bar->setPartition(part);
            m_storageLayout->addWidget(bar);
        }
    }

    m_networkPanel->setData(data.network);

    m_cardTotalProcs->setValue(QString::number(data.systemLoad.totalProcesses));
    m_cardLoadAvg->setValue(QString("%1, %2, %3")
        .arg(data.systemLoad.loadAvg1, data.systemLoad.loadAvg5, data.systemLoad.loadAvg15));

    m_tableCpu->setProcesses(data.systemLoad.topCpuProcesses);
    m_tableMem->setProcesses(data.systemLoad.topMemProcesses);

    m_cardPkgMgr->setValue(data.software.packageManager);
    m_cardPkgCount->setValue(QString::number(data.software.installedPackages));
    m_cardUpdates->setValue(QString::number(data.software.updatesAvailable));
    m_cardUpdates->setStatus(data.software.updatesAvailable > 0 ? Style::Colors::STATUS_WARN : Style::Colors::STATUS_OK);

    m_cardBash->setValue(data.software.bashVersion);
    m_cardPython->setValue(data.software.pythonVersion.isEmpty() ? "N/A" : data.software.pythonVersion);
    m_cardGcc->setValue(data.software.gccVersion.isEmpty() ? "N/A" : data.software.gccVersion);

    m_cardLocalUsers->setValue(QString::number(data.security.totalLocalUsers));
    m_cardConnected->setValue(QString::number(data.security.connectedUsers));
    m_cardSSH->setValue(QString::number(data.security.sshSessions));
    
    m_cardSudo->setValue(data.security.sudoPrivileges);
    m_cardSudo->setStatus(data.security.sudoPrivileges.contains("OUI") ? Style::Colors::STATUS_OK : Style::Colors::STATUS_WARN);

    m_sessionTable->setRowCount(static_cast<int>(data.security.activeSessions.size()));
    for (int i = 0; i < static_cast<int>(data.security.activeSessions.size()); ++i)
    {
        const auto &s = data.security.activeSessions[i];

        auto *userItem = new QTableWidgetItem(s.user);
        userItem->setFont(Style::Fonts::mono());
        userItem->setForeground(QColor(Style::Colors::ACCENT_CYAN));
        m_sessionTable->setItem(i, 0, userItem);

        auto *termItem = new QTableWidgetItem(s.terminal);
        termItem->setFont(Style::Fonts::mono());
        m_sessionTable->setItem(i, 1, termItem);

        auto *timeItem = new QTableWidgetItem(s.loginTime);
        timeItem->setFont(Style::Fonts::mono());
        timeItem->setForeground(QColor(Style::Colors::TEXT_SECONDARY));
        m_sessionTable->setItem(i, 2, timeItem);
    }
}

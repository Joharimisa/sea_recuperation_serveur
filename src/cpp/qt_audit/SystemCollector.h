#pragma once
//  SystemCollector.h — Linux system data collector (mirrors audit_system.sh)
//  Collects: metadata, OS/kernel, hardware, network, processes, software,
//  security/users — all the same data points as the bash audit script.

#include <QObject>
#include <QString>
#include <QStringList>
#include <QMap>
#include <QVariant>
#include <QDateTime>
#include <vector>

// Data Structures

struct MetadataInfo
{
    QString reportDate;
    QString initiator;
    QString scriptVersion = "2.0 — Qt Edition";
};

struct OsKernelInfo
{
    QString distroName;
    QString distroVersion;
    QString kernelVersion;
    QString hostname;
    QString fqdn;
    QString timezone;
    QString uptimeHuman;
    QString bootDate;
    double  uptimeSeconds = 0.0;
};

struct CpuInfo
{
    QString model;
    QString architecture;
    int     physicalCores = 0;
    int     logicalCores  = 0;
    QString freqMax;
    QString freqMin;
    QString freqCurrent;
    QString temperature;
};

struct MemoryInfo
{
    QString totalStr;
    QString usedStr;
    QString freeStr;
    QString availableStr;
    QString swapTotalStr;
    QString swapUsedStr;
    double  usedPercent = 0.0;
    double  swapPercent = 0.0;
    // Raw values in KB for gauge calculation
    long long totalKB     = 0;
    long long usedKB      = 0;
    long long swapTotalKB = 0;
    long long swapUsedKB  = 0;
};

struct StorageInfo
{
    QString filesystem;
    QString type;
    QString size;
    QString used;
    QString avail;
    QString usePercent;
    QString mountPoint;
};

struct HardwareInfo
{
    CpuInfo    cpu;
    MemoryInfo memory;
    int        physicalDisks = 0;
    std::vector<StorageInfo> rootPartition;
    std::vector<StorageInfo> allPartitions;
};

struct NetworkInfo
{
    QString mainInterface;
    QString privateIP;
    QString publicIP;
    QString subnetMask;
    QString gateway;
    QString dnsServers;
    QString activeInterfaces;
    QString macAddress;
    int     activeConnections = 0;
};

struct ProcessInfo
{
    int     pid;
    QString name;
    double  value;  // CPU% or MEM%
};

struct SystemLoadInfo
{
    int     totalProcesses = 0;
    QString loadAvg1, loadAvg5, loadAvg15;
    double  cpuUsagePercent = 0.0;
    std::vector<ProcessInfo> topCpuProcesses;
    std::vector<ProcessInfo> topMemProcesses;
};

struct SoftwareInfo
{
    QString packageManager;
    int     installedPackages = 0;
    int     updatesAvailable  = 0;
    QString bashVersion;
    QString pythonVersion;
    QString gccVersion;
};

struct SecurityInfo
{
    int     totalLocalUsers  = 0;
    int     connectedUsers   = 0;
    int     sshSessions      = 0;
    QString sudoPrivileges;
    struct ActiveSession
    {
        QString user;
        QString terminal;
        QString loginTime;
    };
    std::vector<ActiveSession> activeSessions;
};

struct AuditData
{
    MetadataInfo   metadata;
    OsKernelInfo   os;
    HardwareInfo   hardware;
    NetworkInfo    network;
    SystemLoadInfo systemLoad;
    SoftwareInfo   software;
    SecurityInfo   security;
    bool           isComplete = false;
};

// Collector Class

class SystemCollector : public QObject
{
    Q_OBJECT

public:
    explicit SystemCollector(QObject *parent = nullptr);

    // Blocking full collection
    AuditData collectAll();

signals:
    void progressChanged(int percent, const QString &section);
    void collectionFinished(const AuditData &data);
    void errorOccurred(const QString &message);

private:
    // Individual collection methods matching audit_system.sh sections
    MetadataInfo   collectMetadata();
    OsKernelInfo   collectOsKernel();
    HardwareInfo   collectHardware();
    NetworkInfo    collectNetwork();
    SystemLoadInfo collectSystemLoad();
    SoftwareInfo   collectSoftware();
    SecurityInfo   collectSecurity();

    // Utility
    QString exec(const QString &cmd);
    QString execTrimmed(const QString &cmd);
};

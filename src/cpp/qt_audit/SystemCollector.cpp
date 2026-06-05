//  SystemCollector.cpp — Linux system data collector implementation
//  Each method mirrors a section of audit_system.sh using native C++/Qt APIs

#include "SystemCollector.h"
#include <QProcess>
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>
#include <QHostInfo>
#include <QSysInfo>
#include <QDebug>
#include <fstream>
#include <sstream>
#include <cmath>

SystemCollector::SystemCollector(QObject *parent) : QObject(parent) {}

// Utility: Execute a shell command and return output
QString SystemCollector::exec(const QString &cmd)
{
    QProcess proc;
    proc.start("/bin/bash", {"-c", cmd});
    proc.waitForFinished(5000);
    return QString::fromUtf8(proc.readAllStandardOutput());
}

QString SystemCollector::execTrimmed(const QString &cmd)
{
    return exec(cmd).trimmed();
}

// Collect Everything
AuditData SystemCollector::collectAll()
{
    AuditData data;

    emit progressChanged(5, "Métadonnées...");
    data.metadata = collectMetadata();

    emit progressChanged(15, "Système d'exploitation...");
    data.os = collectOsKernel();

    emit progressChanged(30, "Matériel (CPU, RAM, Disques)...");
    data.hardware = collectHardware();

    emit progressChanged(50, "Réseau...");
    data.network = collectNetwork();

    emit progressChanged(65, "Charge système & Processus...");
    data.systemLoad = collectSystemLoad();

    emit progressChanged(80, "Logiciels & Paquets...");
    data.software = collectSoftware();

    emit progressChanged(90, "Sécurité & Utilisateurs...");
    data.security = collectSecurity();

    data.isComplete = true;
    emit progressChanged(100, "Collecte terminée");
    emit collectionFinished(data);
    return data;
}

//  1. MÉTADONNÉES
MetadataInfo SystemCollector::collectMetadata()
{
    MetadataInfo info;
    info.reportDate    = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    info.initiator     = execTrimmed("whoami");
    info.scriptVersion = "2.0 — Qt Edition";
    return info;
}

//  2. SYSTÈME D'EXPLOITATION ET NOYAU
OsKernelInfo SystemCollector::collectOsKernel()
{
    OsKernelInfo info;

    // Distribution from /etc/os-release
    QFile osRelease("/etc/os-release");
    if (osRelease.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream in(&osRelease);
        while (!in.atEnd())
        {
            QString line = in.readLine();
            if (line.startsWith("NAME="))
            {
                info.distroName = line.mid(5).remove('"');
            } else if (line.startsWith("VERSION_ID="))
            {
                info.distroVersion = line.mid(11).remove('"');
            }
        }
        osRelease.close();
    } else
    {
        info.distroName = QSysInfo::productType();
        info.distroVersion = QSysInfo::productVersion();
    }

    info.kernelVersion = execTrimmed("uname -r");
    info.hostname      = execTrimmed("hostname");
    info.fqdn          = execTrimmed("hostname -f 2>/dev/null || hostname");
    info.timezone      = execTrimmed("date +%Z");
    info.uptimeHuman   = execTrimmed("uptime -p");
    info.bootDate      = execTrimmed("uptime -s 2>/dev/null");

    // Uptime in seconds from /proc/uptime
    QFile uptimeFile("/proc/uptime");
    if (uptimeFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QString line = QTextStream(&uptimeFile).readLine();
        info.uptimeSeconds = line.split(' ').first().toDouble();
        uptimeFile.close();
    }

    return info;
}

//  3. MATÉRIEL (CPU, RAM, DISQUES)
HardwareInfo SystemCollector::collectHardware()
{
    HardwareInfo info;

    // CPU
    info.cpu.model = execTrimmed(R"(lscpu | grep "Model name:" | sed -r 's/Model name:\s+//g')");
    info.cpu.architecture = execTrimmed("uname -m");

    QString coresPerSocket = execTrimmed(R"(lscpu | grep "^Core(s) per socket:" | awk '{print $4}')");
    QString sockets = execTrimmed(R"(lscpu | grep "^Socket(s):" | awk '{print $2}')");
    info.cpu.physicalCores = coresPerSocket.toInt() * sockets.toInt();
    info.cpu.logicalCores  = execTrimmed("nproc").toInt();

    info.cpu.freqMax     = execTrimmed(R"(lscpu | grep "CPU max MHz:" | awk '{print $4}')");
    info.cpu.freqMin     = execTrimmed(R"(lscpu | grep "CPU min MHz:" | awk '{print $4}')");
    info.cpu.freqCurrent = execTrimmed(R"(lscpu | grep "CPU MHz:" | awk '{print $3}')");

    // CPU Temperature
    QFile tempFile("/sys/class/thermal/thermal_zone0/temp");
    if (tempFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        double tempMilliC = QTextStream(&tempFile).readLine().trimmed().toDouble();
        info.cpu.temperature = QString::number(tempMilliC / 1000.0, 'f', 1) + " °C";
        tempFile.close();
    } else
    {
        info.cpu.temperature = "N/A";
    }

    // Memory & Swap — Parse /proc/meminfo for precision
    QFile memFile("/proc/meminfo");
    if (memFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QTextStream in(&memFile);
        QMap<QString, long long> memMap;
        while (!in.atEnd())
        {
            QString line = in.readLine();
            QStringList parts = line.split(':');
            if (parts.size() == 2)
            {
                QString key = parts[0].trimmed();
                QString valStr = parts[1].trimmed().split(' ').first();
                memMap[key] = valStr.toLongLong();
            }
        }
        memFile.close();

        info.memory.totalKB     = memMap.value("MemTotal", 0);
        long long freeKB        = memMap.value("MemFree", 0);
        long long availKB       = memMap.value("MemAvailable", 0);
        long long buffersKB     = memMap.value("Buffers", 0);
        long long cachedKB      = memMap.value("Cached", 0);
        info.memory.usedKB      = info.memory.totalKB - freeKB - buffersKB - cachedKB;
        info.memory.swapTotalKB = memMap.value("SwapTotal", 0);
        info.memory.swapUsedKB  = info.memory.swapTotalKB - memMap.value("SwapFree", 0);

        auto formatSize = [](long long kb) -> QString
        {
            if (kb >= 1048576) return QString::number(kb / 1048576.0, 'f', 1) + " GB";
            if (kb >= 1024)    return QString::number(kb / 1024.0, 'f', 0) + " MB";
            return QString::number(kb) + " KB";
        };

        info.memory.totalStr     = formatSize(info.memory.totalKB);
        info.memory.usedStr      = formatSize(info.memory.usedKB);
        info.memory.freeStr      = formatSize(freeKB);
        info.memory.availableStr = formatSize(availKB);
        info.memory.swapTotalStr = formatSize(info.memory.swapTotalKB);
        info.memory.swapUsedStr  = formatSize(info.memory.swapUsedKB);

        if (info.memory.totalKB > 0)
            info.memory.usedPercent = (double)info.memory.usedKB / info.memory.totalKB * 100.0;
        if (info.memory.swapTotalKB > 0)
            info.memory.swapPercent = (double)info.memory.swapUsedKB / info.memory.swapTotalKB * 100.0;
    }

    // Storage — Root partition
    QString dfRoot = exec("df -Th / | tail -n1");
    if (!dfRoot.trimmed().isEmpty())
    {
        QStringList cols = dfRoot.trimmed().split(QRegularExpression("\\s+"));
        if (cols.size() >= 7)
        {
            StorageInfo si;
            si.filesystem  = cols[0]; si.type = cols[1]; si.size = cols[2];
            si.used = cols[3]; si.avail = cols[4]; si.usePercent = cols[5];
            si.mountPoint = cols[6];
            info.rootPartition.push_back(si);
        }
    }

    // Physical disk count
    info.physicalDisks = execTrimmed("lsblk -d -o NAME,TYPE | grep -c disk").toInt();

    // All active partitions (excluding tmpfs)
    QString dfAll = exec("df -Th | grep -vE '^tmpfs|^devtmpfs|^Filesystem'");
    for (const auto &line : dfAll.split('\n', Qt::SkipEmptyParts))
    {
        QStringList cols = line.trimmed().split(QRegularExpression("\\s+"));
        if (cols.size() >= 7)
        {
            StorageInfo si;
            si.filesystem  = cols[0]; si.type = cols[1]; si.size = cols[2];
            si.used = cols[3]; si.avail = cols[4]; si.usePercent = cols[5];
            si.mountPoint = cols[6];
            info.allPartitions.push_back(si);
        }
    }

    return info;
}

//  4. RÉSEAU
NetworkInfo SystemCollector::collectNetwork()
{
    NetworkInfo info;

    info.mainInterface = execTrimmed("ip route | grep default | awk '{print $5}' | head -n1");

    if (!info.mainInterface.isEmpty())
    {
        info.privateIP = execTrimmed(
            QString("ip -4 addr show %1 2>/dev/null | grep -oP '(?<=inet\\s)\\d+(\\.\\d+){3}'")
            .arg(info.mainInterface));
        info.subnetMask = "/" + execTrimmed(
            QString("ip -4 addr show %1 2>/dev/null | grep -oP '(?<=inet\\s)\\d+(\\.\\d+){3}/\\d+' | cut -d/ -f2")
            .arg(info.mainInterface));
        info.macAddress = execTrimmed(
            QString("ip link show %1 2>/dev/null | awk '/ether/ {print $2}'")
            .arg(info.mainInterface));
    }

    info.publicIP = execTrimmed("curl -s --max-time 3 https://api.ipify.org 2>/dev/null || echo 'N/A'");
    info.gateway  = execTrimmed("ip route | grep default | awk '{print $3}' | head -n1");
    info.dnsServers = execTrimmed("grep '^nameserver' /etc/resolv.conf | awk '{print $2}' | paste -sd, -");
    info.activeInterfaces = execTrimmed("ip link show up | grep 'state UP' | awk '{print $2}' | tr -d ':' | paste -sd, -");
    info.activeConnections = execTrimmed("ss -tun | tail -n +2 | wc -l").toInt();

    return info;
}

//  5. CHARGE SYSTÈME & PROCESSUS
SystemLoadInfo SystemCollector::collectSystemLoad()
{
    SystemLoadInfo info;

    info.totalProcesses = execTrimmed("ps -e | wc -l").toInt();

    // Load average from /proc/loadavg
    QFile loadFile("/proc/loadavg");
    if (loadFile.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        QStringList parts = QTextStream(&loadFile).readLine().split(' ');
        if (parts.size() >= 3)
        {
            info.loadAvg1  = parts[0];
            info.loadAvg5  = parts[1];
            info.loadAvg15 = parts[2];
        }
        loadFile.close();
    }

    // CPU usage — parse /proc/stat
    QString cpuIdleStr = execTrimmed(R"cmd(top -bn1 | grep "Cpu(s)" | sed "s/.*, *\([0-9.]*\)%* id.*/\1/")cmd");
    double idle = cpuIdleStr.toDouble();
    info.cpuUsagePercent = 100.0 - idle;

    // Top 3 CPU-hungry processes
    QString topCpu = exec("ps -eo pid,comm,%cpu --sort=-%cpu | head -n 4 | tail -n 3");
    for (const auto &line : topCpu.split('\n', Qt::SkipEmptyParts))
    {
        QStringList cols = line.trimmed().split(QRegularExpression("\\s+"));
        if (cols.size() >= 3)
        {
            ProcessInfo p;
            p.pid   = cols[0].toInt();
            p.name  = cols[1];
            p.value = cols[2].toDouble();
            info.topCpuProcesses.push_back(p);
        }
    }

    // Top 3 Memory-hungry processes
    QString topMem = exec("ps -eo pid,comm,%mem --sort=-%mem | head -n 4 | tail -n 3");
    for (const auto &line : topMem.split('\n', Qt::SkipEmptyParts))
    {
        QStringList cols = line.trimmed().split(QRegularExpression("\\s+"));
        if (cols.size() >= 3)
        {
            ProcessInfo p;
            p.pid   = cols[0].toInt();
            p.name  = cols[1];
            p.value = cols[2].toDouble();
            info.topMemProcesses.push_back(p);
        }
    }

    return info;
}

//  6. LOGICIELS ET PAQUETS
SoftwareInfo SystemCollector::collectSoftware()
{
    SoftwareInfo info;

    // Detect package manager (same logic as audit_system.sh)
    if (execTrimmed("command -v apt").length() > 0)
    {
        info.packageManager   = "APT (Debian/Ubuntu)";
        info.installedPackages = execTrimmed("dpkg-query -f '${binary:Package}\\n' -W | wc -l").toInt();
        info.updatesAvailable  = execTrimmed("apt list --upgradable 2>/dev/null | grep -v Listing | wc -l").toInt();
    } else if (execTrimmed("command -v rpm").length() > 0)
    {
        info.packageManager   = "RPM/YUM (RHEL/CentOS)";
        info.installedPackages = execTrimmed("rpm -qa | wc -l").toInt();
        info.updatesAvailable  = execTrimmed("yum check-update -q | grep -v '^$' | wc -l").toInt();
    } else if (execTrimmed("command -v pacman").length() > 0)
    {
        info.packageManager   = "PACMAN (Arch)";
        info.installedPackages = execTrimmed("pacman -Q | wc -l").toInt();
        info.updatesAvailable  = execTrimmed("pacman -Qu | wc -l").toInt();
    } else
    {
        info.packageManager = "Inconnu";
    }

    info.bashVersion   = execTrimmed("echo $BASH_VERSION");
    info.pythonVersion = execTrimmed("python3 --version 2>/dev/null | awk '{print $2}'");
    info.gccVersion    = execTrimmed("gcc --version 2>/dev/null | head -n1 | grep -oP '\\d+\\.\\d+\\.\\d+' | head -n1");

    return info;
}

//  7. SÉCURITÉ ET UTILISATEURS
SecurityInfo SystemCollector::collectSecurity()
{
    SecurityInfo info;

    info.totalLocalUsers = execTrimmed("wc -l < /etc/passwd").toInt();
    info.connectedUsers  = execTrimmed("who | wc -l").toInt();
    info.sshSessions     = execTrimmed("ss -tn state established | grep -c ':22'").toInt();
    info.sudoPrivileges  = execTrimmed(
        "timeout 1 sudo -n -l 2>/dev/null >/dev/null && echo 'OUI (Root/Sudoer)' || echo 'NON (Utilisateur standard)'");

    // Active sessions
    QString whoOutput = exec("who");
    for (const auto &line : whoOutput.split('\n', Qt::SkipEmptyParts))
    {
        QStringList cols = line.trimmed().split(QRegularExpression("\\s+"));
        if (cols.size() >= 4)
        {
            SecurityInfo::ActiveSession s;
            s.user      = cols[0];
            s.terminal  = cols[1];
            s.loginTime = cols[2] + " " + cols[3];
            info.activeSessions.push_back(s);
        }
    }

    return info;
}

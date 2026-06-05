#pragma once
//  ProcessTable.h — Styled process list table

#include <QTableWidget>
#include <vector>
#include "SystemCollector.h"

class ProcessTable : public QTableWidget
{
    Q_OBJECT

public:
    enum Mode { CPU, Memory };

    explicit ProcessTable(Mode mode, QWidget *parent = nullptr);

    void setProcesses(const std::vector<ProcessInfo> &procs);
};

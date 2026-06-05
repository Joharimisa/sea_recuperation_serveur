//  ProcessTable.cpp — Dark-themed process table with color-coded values

#include "widgets/ProcessTable.h"
#include "StyleTheme.h"
#include <QHeaderView>

ProcessTable::ProcessTable(Mode mode, QWidget *parent)
    : QTableWidget(parent)
    {
    setColumnCount(3);

    QString valueHeader = (mode == CPU) ? "CPU %" : "MEM %";
    setHorizontalHeaderLabels({"PID", "PROCESSUS", valueHeader});

    // Styling
    setAlternatingRowColors(true);
    setSelectionBehavior(QAbstractItemView::SelectRows);
    setSelectionMode(QAbstractItemView::SingleSelection);
    setShowGrid(false);
    setFrameShape(QFrame::NoFrame);
    verticalHeader()->setVisible(false);
    setEditTriggers(QAbstractItemView::NoEditTriggers);

    horizontalHeader()->setStretchLastSection(false);
    horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);

    setMinimumHeight(120);
    setMaximumHeight(160);
}

void ProcessTable::setProcesses(const std::vector<ProcessInfo> &procs)
{
    setRowCount(static_cast<int>(procs.size()));
    for (int i = 0; i < static_cast<int>(procs.size()); ++i)
    {
        const auto &proc = procs[i];

        auto *pidItem = new QTableWidgetItem(QString::number(proc.pid));
        pidItem->setFont(Style::Fonts::mono());
        pidItem->setForeground(QColor(Style::Colors::TEXT_SECONDARY));
        pidItem->setTextAlignment(Qt::AlignCenter);
        setItem(i, 0, pidItem);

        auto *nameItem = new QTableWidgetItem(proc.name);
        nameItem->setFont(Style::Fonts::mono());
        nameItem->setForeground(QColor(Style::Colors::TEXT_PRIMARY));
        setItem(i, 1, nameItem);

        auto *valItem = new QTableWidgetItem(QString::number(proc.value, 'f', 1) + " %");
        valItem->setFont(Style::Fonts::mono());
        valItem->setTextAlignment(Qt::AlignCenter);

        // Color code the value
        if (proc.value >= 50.0)
            valItem->setForeground(QColor(Style::Colors::STATUS_CRIT));
        else if (proc.value >= 20.0)
            valItem->setForeground(QColor(Style::Colors::STATUS_WARN));
        else
            valItem->setForeground(QColor(Style::Colors::STATUS_OK));

        setItem(i, 2, valItem);
    }
}

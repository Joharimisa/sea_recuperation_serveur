//  main.cpp — SEA Audit Dashboard Entry Point
//  Style-styled Qt6 interface for Linux server data recovery

#include <QApplication>
#include "StyleTheme.h"
#include "DashboardWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("SEA Audit Dashboard");
    app.setApplicationVersion("2.0");
    app.setOrganizationName("SEA");

    // Apply Style dark theme
    Style::applyTheme(app);

    DashboardWindow dashboard;
    dashboard.show();

    return app.exec();
}

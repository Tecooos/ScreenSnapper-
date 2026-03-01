#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setApplicationName("ScreenSnapper");
    app.setOrganizationName("CourseProject");

    MainWindow mainWindow;
    mainWindow.show();

    return app.exec();
}

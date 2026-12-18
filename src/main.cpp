#include "mainwindow.h"

#include <QApplication>
#include <QFont>
#include <QPalette>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("Webcode");
    QApplication::setApplicationVersion("0.1.0");
    QApplication::setOrganizationName("Madec");

    QFont font("Segoe UI", 10);
    app.setFont(font);

    MainWindow window;
    window.show();
    return app.exec();
}

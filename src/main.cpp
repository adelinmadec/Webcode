#include "mainwindow.h"

#include <QApplication>
#include <QFont>
#include <QIcon>
#include <QPalette>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("Webcode");
    QApplication::setApplicationVersion("0.2.0");
    QApplication::setOrganizationName("Madec");
    QApplication::setWindowIcon(QIcon(":/icons/programming.png"));

    QFont font("Segoe UI", 10);
    app.setFont(font);

    MainWindow window;
    window.setWindowIcon(QIcon(":/icons/programming.png"));
    window.show();
    return app.exec();
}

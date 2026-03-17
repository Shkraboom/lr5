#include "mainwindow.h"
#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName(QStringLiteral("lr5-qt"));
    MainWindow w;
    w.show();
    return app.exec();
}

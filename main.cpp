#include "gamemainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    qApp->setStyleSheet("QMessageBox QLabel { color: white; } QPushButton {color: white;}");
    GameMainWindow w;
    w.show();
    return a.exec();
}

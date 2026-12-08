#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication aplikasi(argc, argv);
    QApplication::setApplicationName("Taskly");

    MainWindow window;
    window.show();

    return aplikasi.exec();
}

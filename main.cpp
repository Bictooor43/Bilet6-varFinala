#include <QApplication>
#include "MainWindow.h"
using namespace std;

int main(int arcg, char* argv[]) {
    QApplication app(arcg, argv);
    MainWindow w;
    w.show();
    return QApplication::exec();
}


#include <QApplication>
#include "MainWindow.h"
#include "style.h"

int main(int argc, char *argv[])
{
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);

    QApplication app(argc, argv);

    MainWindow w;
    w.setWindowTitle("Симуляция ОЗУ");
    w.setWindowIcon(QIcon(":/icons/img/icon.png"));
    app.setStyleSheet(loadStyle());
    w.show();

    return app.exec();
}

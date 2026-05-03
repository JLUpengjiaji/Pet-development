#include <QApplication>
#include <QFont>
#include "MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QFont font("微软雅黑", 10);
    app.setFont(font);

    MainWindow window;
    window.show();

    return app.exec();
}

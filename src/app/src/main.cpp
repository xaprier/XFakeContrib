#include <QDebug>
#include <QGuiApplication>

int main(int argc, char* argv[]) {
    QGuiApplication application(argc, argv);
    qDebug() << "Hello World!";
    return application.exec();
}

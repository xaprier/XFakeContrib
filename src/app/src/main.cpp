/// @file main.cpp — application entry point.
#include <QCoreApplication>
#include <QDebug>

int main(int argc, char* argv[]) {
    QCoreApplication application(argc, argv);
    qDebug() << "Hello World!";
    return application.exec();
}

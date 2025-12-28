#include "videoplayer.h"

#include <QApplication>
#include <QDir>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    qDebug() << "Current working directory: " << QDir::currentPath();

    VideoPlayer player;
    player.resize(1000, 600);
    player.setWindowTitle("Qt Video Player");
    player.show();

    return app.exec();
}

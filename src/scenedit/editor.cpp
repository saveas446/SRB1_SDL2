#include <QApplication>
#include <QGraphicsView>
#include <QtWidgets>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QMainWindow window;

    QWidget *widget = new QWidget;
    window.setCentralWidget(widget);

    window.setWindowTitle(window.tr("SceneEdit"));
    window.setMinimumSize(160, 160);
    window.resize(480, 320);

    window.show();

    QGraphicsScene scene;
    scene.addText("Hello, world!");

    QGraphicsView view(&scene, widget);
    view.show();

    return app.exec();
}
#include "editor.h"

class SceneObject : public QGraphicsPixmapItem {
public:
    int objectid;

    SceneObject(int parm1) : QGraphicsPixmapItem() {
        objectid = parm1;
    }
};

class SceneGeo : public QGraphicsPixmapItem {
public:
    int geoid;
    coltype_t coltype;

    SceneGeo(int parm1, coltype_t parm2) : QGraphicsPixmapItem() {
        geoid = parm1;
        coltype = parm2;
    }
};

class SceneEdit : public QGraphicsView {
public:
    SceneEdit(QWidget *parent = nullptr) : QGraphicsView(parent) {
        scene = new QGraphicsScene(this);
        setScene(scene);

        setSceneRect(0, 0, 640, 480);

        // Load object data
        for (int i = 0; i < num_objecttypes; i++) {
            sprintf(namebuffer, "img/%s.bmp", objnames[i]);
            // Load the image to be placed
            objimage[i].load(namebuffer);
        }
        // Load geo data
        for (int i = 0; i < num_geotypes; i++) {
            sprintf(namebuffer, "img/%s.bmp", geonames[i]);
            // Load the image to be placed
            geoimage[i].load(namebuffer);
        }

        QColor bgcolor(0, 255, 255);
        background = new QBrush(bgcolor);

        scene->setBackgroundBrush(*background);
    }

    std::vector<SceneObject*> objects;
    std::vector<SceneGeo*> geos;

    int selectedobject = 1;
    int selectedgeo = 0;
    
    enum {
        MODE_OBJECT,
        MODE_GEO
    };
    int mode = MODE_OBJECT;

protected:
    void mousePressEvent(QMouseEvent *event) override {
        if (event->button() == Qt::LeftButton) {
            // Convert mouse position to scene coordinates
            QPointF pos = mapToScene(event->position().toPoint());

            
            switch (mode) {
                case MODE_OBJECT:
                    {
                    // Place object
                    SceneObject* obj = new SceneObject(selectedobject);
                    obj->setPixmap(objimage[selectedobject]);
                    // Position object at cursor
                    obj->setPos(pos);
                    scene->addItem(obj);

                    // Store the object
                    objects.push_back(obj);
                    }
                    break;
                case MODE_GEO:
                    {
                    // Place geo
                    SceneGeo* geo = new SceneGeo(selectedgeo, COL_SOLID);
                    geo->setPixmap(geoimage[selectedgeo]);
                    // Position geo at cursor
                    geo->setPos(pos);
                    scene->addItem(geo);

                    // Store the geo
                    geos.push_back(geo);
                    }
                    break;                    
            } 
        }
        QGraphicsView::mousePressEvent(event);
    }
    void keyPressEvent(QKeyEvent *event) override {
        if (event->key() == Qt::Key_O) {
            mode = MODE_OBJECT;
        }
        if (event->key() == Qt::Key_P) {
            mode = MODE_GEO;
        }

        // Selection logic
        switch (mode) {
            case MODE_OBJECT:
                if (event->key() == Qt::Key_BracketLeft) {
                    selectedobject--;
                }
                if (event->key() == Qt::Key_BracketRight) {
                    selectedobject++;
                }
                if (selectedobject < 0)
                    selectedobject = num_objecttypes - 1;
                if (selectedobject > num_objecttypes - 1)
                    selectedobject = 0;
                break;
            case MODE_GEO:
                if (event->key() == Qt::Key_BracketLeft) {
                    selectedgeo--;
                }
                if (event->key() == Qt::Key_BracketRight) {
                    selectedgeo++;
                }
                if (selectedgeo < 0)
                    selectedgeo = num_geotypes - 1;
                if (selectedgeo > num_geotypes - 1)
                    selectedgeo = 0;
                break;
        }
    }

private:
    QGraphicsScene *scene;
    QBrush* background;

    const static int num_objecttypes = 4;
    char* objnames[num_objecttypes] = {
        "BLANK",
        "EAR_00R",
        "CRW_00R",
        "RING_01R"
    };
    QPixmap objimage[num_objecttypes];

    const static int num_geotypes = 4;
    char* geonames[num_geotypes] = {
        "KBZ001",
        "KBZ002",
        "KBZ003",
        "KBZ004"
    };
    QPixmap geoimage[num_geotypes];

    char namebuffer[30];
};


class MainWindow : public QMainWindow {
public:
    void createActions() {
        // Exit
        exitAction = new QAction(tr("E&xit"), this);
        exitAction->setShortcuts(QKeySequence::Quit);
        exitAction->setStatusTip(tr("Quit the editor"));
        connect(exitAction, &QAction::triggered, this, &QWidget::close);

        // Save
        saveAction = new QAction(tr("&Save"), this);
        saveAction->setShortcuts(QKeySequence::Save);
        saveAction->setStatusTip(tr("Quit the editor"));
        connect(saveAction, &QAction::triggered, this, &MainWindow::saveFile);
    }

    void saveFile() {
        QString selectedFilter;
        QString fileName = QFileDialog::getSaveFileName(this,
                                    tr("Save"),
                                    "",
                                    tr("All Files (*);;Scene Files (*.scn)"));
    }

    MainWindow() : QMainWindow() {
        createActions();

        fileMenu = menuBar()->addMenu(tr("&File"));
        fileMenu->addAction(exitAction);
        fileMenu->addAction(saveAction);
    }
private:
    QMenu* fileMenu;
    QAction* exitAction;
    QAction* saveAction;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    SceneEdit scene;
    scene.resize(640, 480);

    MainWindow* window = new MainWindow();
    window->setCentralWidget(&scene);
    window->setWindowTitle("SceneEdit");
    window->resize(640, 480);
    scene.show();
    window->show();

    return app.exec();
}

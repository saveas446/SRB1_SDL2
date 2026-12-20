#include "editor.h"

class SceneObject : public QGraphicsPixmapItem {
public:
    int objectid;

    SceneObject(int parm1, QPixmap pixmap) : QGraphicsPixmapItem() {
        objectid = parm1;
        setPixmap(pixmap);
        setFlag(QGraphicsItem::ItemIsMovable);
        setFlag(QGraphicsItem::ItemIsSelectable);
        setFlag(QGraphicsItem::ItemSendsGeometryChanges);
    }
};

class SceneGeo : public QGraphicsPixmapItem {
public:
    int geoid;
    coltype_t coltype;
    int scalex, scaley;
    QRectF rect;

    QPainterPath shape() const {
        QPainterPath path;
        path.addRect(boundingRect());
        return path;
    }

    void setScale(int x, int y) {
        prepareGeometryChange();
        scalex = x;
        scaley = y;
        rect = QRectF(0, 0, pixmap().width() * scalex, pixmap().height() * scaley);
        update();
    }

    SceneGeo(int parm1, coltype_t parm2, QPixmap pixmap) : QGraphicsPixmapItem() {
        geoid = parm1;
        coltype = parm2;
        setPixmap(pixmap);
        setScale(1, 1);
        setFlag(QGraphicsItem::ItemIsMovable);
        setFlag(QGraphicsItem::ItemIsSelectable);
        setFlag(QGraphicsItem::ItemSendsGeometryChanges);
    }

    // This function exists to snap geos to the grid
    QVariant itemChange(GraphicsItemChange change, const QVariant &value) {
        if (change == ItemPositionChange) {
            QPointF newPos = value.toPointF();
            qreal xv = round(newPos.x()/8)*8;
            qreal yv = round(newPos.y()/8)*8;
            return QPointF(xv, yv);
        }
        return QGraphicsItem::itemChange(change, value);
    }


    QRectF boundingRect() const override {
        return rect;
    }

    void paint(QPainter* painter, const QStyleOptionGraphicsItem*, QWidget*) override {
        painter->fillRect(rect, QBrush(pixmap()));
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
    // Used for adjusting a geo's scale
    void geo_scale(int type) {
        QList<QGraphicsItem*> selected = scene->selectedItems();

        // Only if we're selecting geos
        if (mode == MODE_OBJECT)
            return;

        for (QGraphicsItem* item : selected) {
            SceneGeo* geo = dynamic_cast<SceneGeo*>(item);
            if (geo) {
                auto it = std::find(geos.begin(), geos.end(), geo);

                if (it != geos.end()) {
                    // This is terrible. Use an ENUM!
                    switch (type) {
                        // Right
                        case 0:
                            geo->setScale(geo->scalex + 1, geo->scaley);
                            break;
                        // Left
                        case 1:
                            geo->setScale(geo->scalex - 1, geo->scaley);
                            break;
                        // Up
                        case 2:
                            geo->setScale(geo->scalex, geo->scaley - 1);
                            break;
                        // Down
                        case 3:
                            geo->setScale(geo->scalex, geo->scaley + 1);
                            break;
                    }
                }
            }
        }
    }

    void mousePressEvent(QMouseEvent *event) override {

        // Convert mouse position to scene coordinates
           QPointF pos = mapToScene(event->position().toPoint());
 
        // Object placement
        if (event->button() == Qt::LeftButton && scene->items(pos).isEmpty()) {            
            switch (mode) {
                case MODE_OBJECT:
                    {
                    // Place object
                    SceneObject* obj = new SceneObject(selectedobject, objimage[selectedobject]);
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
                    SceneGeo* geo = new SceneGeo(selectedgeo, COL_SOLID, geoimage[selectedgeo]);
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
        int key = event->key();

        switch (key) {
            // Change mode
            case Qt::Key_O:
                mode = MODE_OBJECT;
                break;
            case Qt::Key_P: 
                mode = MODE_GEO;
                break;
            // Adjust geo scale
            case Qt::Key_Right:
                geo_scale(0);
                scene->update();
                break;
            case Qt::Key_Left:
                geo_scale(1);
                scene->update();
                break;
            case Qt::Key_Up:
                geo_scale(2);
                scene->update();
                break;
            case Qt::Key_Down:
                geo_scale(3);
                scene->update();
                break;
            // Delete object
            case Qt::Key_Delete:
                {
                QList<QGraphicsItem*> selected = scene->selectedItems();

                for (QGraphicsItem* item : selected) {
                    if (SceneObject* obj = dynamic_cast<SceneObject*>(item)) {
                        auto it = std::find(objects.begin(), objects.end(), obj);

                        if (it != objects.end())
                            objects.erase(it);
                    }
                    else if (SceneGeo* geo = dynamic_cast<SceneGeo*>(item)) {
                        auto it = std::find(geos.begin(), geos.end(), geo);

                        if (it != geos.end())
                            geos.erase(it);
                    }

                    scene->removeItem(item);
                    delete item;
                }
                }
                break;
            // Change object/geo to place down
            case Qt::Key_BracketLeft:
            case Qt::Key_BracketRight:
                // Spaghetti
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
        exitAction = new QAction(tr("&Exit"), this);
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

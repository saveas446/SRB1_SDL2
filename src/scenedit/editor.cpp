#include "../types.h"
#include "editor.h"
#include "ui_geoedit.h"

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

    // TODO: This is horrible. Hardcoding gets you nowhere
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override {
        if (event->button() == Qt::RightButton) {
            QDialog* dialog = new QDialog();
            Ui::GeoEdit ui;
            ui.setupUi(dialog);
            QStringList options = {"Non-solid", "Semi-solid", "Solid"};
            ui.coltype->addItems(options);
            if (coltype == COL_SOLID) {
                ui.coltype->setCurrentText("Solid");
            }
            if (coltype == COL_ONEWAY) {
                ui.coltype->setCurrentText("Semi-solid");
            }
            if (coltype == COL_NONSOLID) {
                ui.coltype->setCurrentText("Non-solid");
            }
            if(dialog->exec() == QDialog::Accepted) {
                QString selected = ui.coltype->currentText();
                if (selected == "Non-solid") {
                    coltype = COL_NONSOLID;
                }         
                if (selected == "Semi-solid") {
                    coltype = COL_ONEWAY;
                }   
                if (selected == "Solid") {
                    coltype = COL_SOLID;
                }   
            }
        }
        QGraphicsPixmapItem::mousePressEvent(event);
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

        scene->setSceneRect(0, 0, 640, 480);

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

        bg_red = 0;
        bg_green = 255;
        bg_blue = 255;

        QColor bgcolor(bg_red, bg_green, bg_blue);
        background = new QBrush(bgcolor);

        scene->setBackgroundBrush(*background);
    }

    std::vector<SceneObject*> objects;
    std::vector<SceneGeo*> geos;

    QGraphicsScene *scene;

    int selectedobject = 1;
    int selectedgeo = 0;

    u8 bg_red;
    u8 bg_green;
    u8 bg_blue;
   
    u8 bounds[4] = {};

    const static int num_objecttypes = 5;
    char* objnames[num_objecttypes] = {
        "BLANK",
        "EAR_00",
        "CRW_00",
        "RING_01",
        "KBZROCK"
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
    QBrush* background;
    char namebuffer[30];
};

SceneEdit* loadedscene;

typedef struct {
	u8 type;
	u8 x;
	u8 y;
	u8 scalex;
	u8 scaley;
	u8 coltype;
} filegeo_t;

typedef struct {
	u8 type;
	s16 x;
	s16 y;
    u8 param1;
    u8 param2;
} fileobj_t;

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
        saveAction->setStatusTip(tr("Save current scene to file"));
        connect(saveAction, &QAction::triggered, this, &MainWindow::saveFile);

        // New
        newAction = new QAction(tr("&New"), this);
        newAction->setShortcuts(QKeySequence::New);
        newAction->setStatusTip(tr("Clear scene"));
        connect(newAction, &QAction::triggered, this, &MainWindow::clearScene);

        // Open
        openAction = new QAction(tr("&Open"), this);
        openAction->setShortcuts(QKeySequence::Open);
        openAction->setStatusTip(tr("Open scene file"));
        connect(openAction, &QAction::triggered, this, &MainWindow::openFile);
    }

    void saveFile() {
        QString selectedFilter;
        QString fileName = QFileDialog::getSaveFileName(this,
                                    tr("Save"),
                                    "",
                                    tr("All Files (*);;Scene Files (*.scn)"));

        // Convert to char array so we can use the C file functions
        QByteArray ba = fileName.toLatin1();
        char *c_str2 = ba.data();

        FILE* file = fopen(c_str2, "wb");
        
        // Write header
        char header[4] = "SCN";
        fwrite(&header, sizeof(char) * 4, 1, file);

        // Only BG_SOLIDCOLOR for now
        u8 u8_buffer = BG_SOLIDCOLOR;
        fwrite(&u8_buffer, sizeof(u8), 1, file);

        // Write color1 (used as background color for solid color backgrounds)
        fwrite(&loadedscene->bg_red, sizeof(u8), 1, file);  
        fwrite(&loadedscene->bg_green, sizeof(u8), 1, file);  
        fwrite(&loadedscene->bg_blue, sizeof(u8), 1, file);  

        u8_buffer = 0;
        // Write color2 (unused right now, so all zeros)
        fwrite(&u8_buffer, sizeof(u8), 1, file);  
        fwrite(&u8_buffer, sizeof(u8), 1, file);  
        fwrite(&u8_buffer, sizeof(u8), 1, file);  

        // Write boundary data
        fwrite(&loadedscene->bounds[0], sizeof(u8), 1, file);
        fwrite(&loadedscene->bounds[1], sizeof(u8), 1, file);
        fwrite(&loadedscene->bounds[2], sizeof(u8), 1, file);
        fwrite(&loadedscene->bounds[3], sizeof(u8), 1, file);        

        // Get number of geos in current scene
        u16 u16_buffer = loadedscene->geos.size();
        fwrite(&u16_buffer, sizeof(u16), 1, file);
        
        // Write geo data
        for (auto geo: loadedscene->geos) {
            u8_buffer = geo->geoid;
            fwrite(&u8_buffer, sizeof(u8), 1, file);
            u8_buffer = (qRound(geo->x())) >> 3;
            fwrite(&u8_buffer, sizeof(u8), 1, file);
            u8_buffer = (qRound(geo->y())) >> 3;
            fwrite(&u8_buffer, sizeof(u8), 1, file);
            u8_buffer = geo->scalex;
            fwrite(&u8_buffer, sizeof(u8), 1, file);
            u8_buffer = geo->scaley;
            fwrite(&u8_buffer, sizeof(u8), 1, file);
            u8_buffer = geo->coltype;
            fwrite(&u8_buffer, sizeof(u8), 1, file);
        }

        // Get number of objects in current scene
        u16_buffer = loadedscene->objects.size();
        fwrite(&u16_buffer, sizeof(u16), 1, file);
        
        // Object positions use s16 for coordinates, so we need a new buffer
        s16 s16_buffer;

        // Write object data
        for (auto obj: loadedscene->objects) {
            u8_buffer = obj->objectid;
            fwrite(&u8_buffer, sizeof(u8), 1, file);

            // Center coordinates before saving
            s16_buffer = qRound(obj->x()) + (obj->pixmap().width() / 2);
            fwrite(&s16_buffer, sizeof(s16), 1, file);
            s16_buffer = qRound(obj->y()) + (obj->pixmap().height() / 2);
            fwrite(&s16_buffer, sizeof(s16), 1, file);
            
            u8_buffer = 0;
            // Write 0 to unused parameters
            fwrite(&u8_buffer, sizeof(u8), 1, file);
            fwrite(&u8_buffer, sizeof(u8), 1, file);
        }

        fclose(file);
    }

    void clearScene() {
        for (auto* geo: loadedscene->geos) {
            delete geo;
        }
        loadedscene->geos.clear();
        for (auto* obj: loadedscene->objects) {
            delete obj;
        }
        loadedscene->objects.clear();
    }

    void openFile() {
        QString selectedFilter;
        QString fileName = QFileDialog::getOpenFileName(this,
                                    tr("Open"),
                                    "",
                                    tr("All Files (*);;Scene Files (*.scn)"));

        // Convert to char array so we can use the C file functions
        QByteArray ba = fileName.toLatin1();
        char *c_str2 = ba.data();

        FILE* file = fopen(c_str2, "rb");

        clearScene();

        // TODO: read in magic number and verify?

        fseek(file, 0x0B, SEEK_SET);

        fread(&loadedscene->bounds[0], sizeof(u8), 1, file);
        fread(&loadedscene->bounds[1], sizeof(u8), 1, file);
        fread(&loadedscene->bounds[2], sizeof(u8), 1, file);
        fread(&loadedscene->bounds[3], sizeof(u8), 1, file);

        // get number of geos
        u16 num_geos = 0;
        fread(&num_geos, sizeof(u16), 1, file);

        for (int i = 0; i < num_geos; i++) {
            filegeo_t geobuffer;
            fread(&geobuffer, sizeof(filegeo_t), 1, file);
            // Place geo
            SceneGeo* geo = new SceneGeo(geobuffer.type, static_cast<coltype_t>(geobuffer.coltype), loadedscene->geoimage[geobuffer.type]);
            geo->setPos(geobuffer.x << 3, geobuffer.y << 3);
            geo->setScale(geobuffer.scalex, geobuffer.scaley);
            loadedscene->scene->addItem(geo);

            // Store the geo
            loadedscene->geos.push_back(geo);
        }
    
        // get number of objects
        u16 num_objs = 0;
        fread(&num_objs, sizeof(u16), 1, file);

        for (int i = 0; i < num_objs; i++) {
            fileobj_t objbuffer;
            // Alrighty!! Since it REFUSES to do this the correct way, THIS is what I'm doing
            fread(&objbuffer.type, sizeof(u8), 1, file);
            fread(&objbuffer.x, sizeof(s16), 1, file);
            fread(&objbuffer.y, sizeof(s16), 1, file);
            fread(&objbuffer.param1, sizeof(u8), 1, file);
            fread(&objbuffer.param2, sizeof(u8), 1, file);

            SceneObject* obj = new SceneObject(objbuffer.type, loadedscene->objimage[objbuffer.type]);
            obj->setPos(objbuffer.x - (obj->pixmap().width() / 2), objbuffer.y - (obj->pixmap().width() / 2));
            loadedscene->scene->addItem(obj);
            // Store the object
            loadedscene->objects.push_back(obj);
        }

        fclose(file);
    }


    MainWindow() : QMainWindow() {
        createActions();

        fileMenu = menuBar()->addMenu(tr("&File"));
        fileMenu->addAction(newAction);
        fileMenu->addAction(openAction);
        fileMenu->addAction(saveAction);
        fileMenu->addAction(exitAction);
    }
private:
    QMenu* fileMenu;
    QAction* exitAction;
    QAction* saveAction;
    QAction* newAction;
    QAction* openAction;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    SceneEdit scene;
    loadedscene = &scene;
    scene.resize(640, 480);

    MainWindow* window = new MainWindow();
    window->setCentralWidget(&scene);
    window->setWindowTitle("SceneEdit");
    window->resize(640, 512);
    scene.show();
    window->show();

    return app.exec();
}

#ifndef EDITOR_H
#define EDITOR_H

#include <QApplication>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QMouseEvent>
#include <QPixmap>
#include <QDebug>
#include <QtWidgets>

#include <algorithm>
#include <vector>

typedef enum bgtype_e {
	BG_SOLIDCOLOR,
	BG_GRADIENT, // TODO
	BG_TILE // TODO
} bgtype_t;

typedef enum coltype_e {
	COL_SOLID = 0,
	COL_ONEWAY,
	COL_NONSOLID,
	NUM_COLLISIONTYPES
} coltype_t;

#endif
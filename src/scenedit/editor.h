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
#include <stdio.h>
#include <vector>

typedef enum coltype_e {
	COL_SOLID = 0,
	COL_ONEWAY,
	COL_NONSOLID,
	NUM_COLLISIONTYPES
} coltype_t;

#endif
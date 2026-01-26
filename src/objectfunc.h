#ifndef OBJECTFUNC_H
#define OBJECTFUNC_H

#include "object.h"
#include "types.h"

extern objectinfo_t objectinfo[NUMOBJECTS];
extern object_t objects[MAX_OBJECTS];
extern u8 numobjects;

extern void LoadObjects(scene_t* scene);
extern void BlankFunction(void* object);

#endif
#ifndef OBJECTFUNC_H
#define OBJECTFUNC_H

#include "object.h"
#include "types.h"

extern objectinfo_t objectinfo[NUMOBJECTS];
extern object_t* objects;

extern void CreateObject(s16 x, s16 y, s16 type, bool adjustpos);
extern void DestroyObject(object_t* obj);
extern void MarkForDeletion(object_t* obj);
extern void BlankFunction(void* object);
extern void FreeObjects();

#endif
#ifndef OBJECT_H
#define OBJECT_H

#include "types.h"

typedef enum objecttype_e {
	OBJ_DUMMY = 0, // Does nothing when placed. Just occupies slot 0
	OBJ_EARLESS,
	OBJ_CRAWLA,
} objecttype_e; 
	
typedef struct object_s {
	objecttype_e type;
	u16 x;
	u16 y;
	u16 flags;
	u8 numtextures;
	char* textures[]; // Pointer to array of texture names, for use when loading it
} object_t;

typedef struct mapobject_s {
	objecttype_e type;
	u16 x;
	u16 y;
	// This will be used for level editing later, unused for now
	u8 param1;
	u8 param2;
} mapobject_t;

typedef struct scene_s {
	u8 numobjects;
	mapobject_t objects[];
} scene_t;

extern void LoadObjects(scene_t* scene);

#endif
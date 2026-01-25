#ifndef OBJECT_H
#define OBJECT_H

#include "types.h"

// I don't think we will need more than 50 objects... I hope?
#define MAX_OBJECTS 50

// This should be enough for now
#define MAX_FRAMES 10

typedef enum objecttype_e {
	OBJ_DUMMY = 0, // Does nothing when placed. Just occupies slot 0
	OBJ_EARLESS,
	OBJ_CRAWLA,
	NUMOBJECTS
} objecttype_t;

// Object directions
typedef enum direction_e {
	DIR_NULL = 0,
	DIR_LEFT,
	DIR_RIGHT,
	DIR_UP,
	DIR_DOWN
} direction_t;	

// Object directions
typedef enum animation_e {
	ANIM_NULL = 0,
	ANIM_IDLE,
	ANIM_WALKING,
	ANIM_RUNNING,
	ANIM_JUMPING,
	NUMANIMATIONS
} animation_t;	


// Extremely rudimentary for now
typedef struct animdef_s {
	bool hasanimations;
	bool hasidle;
	u8 numframes;
	u8 animspeed;
} animdef_t;
	
// It's a void pointer because you can't use a pointer to a structure that hasn't been defined in the header yet
typedef struct object_s {
	objecttype_t type;
	u16 x;
	u16 y;
	u16 flags;
	void (*initfunc)(void*); // Run when the object is created
	void (*loopfunc)(void*); // Run every frame by the object
	direction_t direction; // Object direction
	animation_t animation; // Object animation
	u8 frame; // Current animation frame
	u8 animtimer; // Amount of frames left before the frame changes
} object_t;

typedef struct mapobject_s {
	objecttype_t type;
	u16 x;
	u16 y;
	// This will be used for level editing later, unused for now
	u8 param1;
	u8 param2;
} mapobject_t;

typedef struct objectinfo_s {
	char* texturename; // Name of the texture to be displayed
	void (*initfunc)(void*); // Run when the object is created
	void (*loopfunc)(void*); // Run every frame by the object
	bool hasdirections; // Does this object have directions or just face one way?
	animdef_t animations; // Defines how this object animates, NULL if it does not
} objectinfo_t;

typedef struct scene_s {
	u8 numobjects;
	mapobject_t objects[];
} scene_t;

extern objectinfo_t objectinfo[NUMOBJECTS];
extern object_t objects[MAX_OBJECTS];
extern u8 numobjects;

extern void LoadObjects(scene_t* scene);
extern void BlankFunction();

#endif
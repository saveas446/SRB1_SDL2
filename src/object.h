#ifndef OBJECT_H
#define OBJECT_H

// This should be enough for now
#define MAX_FRAMES 8

typedef enum objecttype_e {
	OBJ_DUMMY = 0, // Does nothing when placed. Just occupies slot 0
	OBJ_EARLESS,
	OBJ_CRAWLA,
	OBJ_RING,
	OBJ_KBZROCK,
	OBJ_END,
	NUMOBJECTS
} objecttype_t;

// Object directions
typedef enum direction_e {
	DIR_NULL = 0,
	DIR_LEFT,
	DIR_RIGHT
} direction_t;	

// Object directions
typedef enum animation_e {
	ANIM_NULL = 0,
	ANIM_0,
	ANIM_1,
	ANIM_2,
	ANIM_3,
	ANIM_4,
	NUMANIMATIONS
} animation_t;	

// Object flags
typedef enum objectflag_e {
	OBF_ONGROUND = 0x01,
	NUMFLAGS
} objectflag_t;	

// Extremely rudimentary for now
typedef struct animdef_s {
	bool exists;
	u8 numframes;
	u8 animspeed;
	u8 looppoint;
} animdef_t;
	
// It's a void pointer because you can't use a pointer to a structure that hasn't been defined in the header yet
typedef struct object_s {
	struct object_s* prev;
	struct object_s* next;

	objecttype_t type;
	// Position
	// 1 unit is 1/8th of a pixel
	s16 x;
	s16 y;
	// Velocity
	s16 vx;
	s16 vy;
	u16 flags;
	void (*initfunc)(void*); // Run when the object is created
	void (*loopfunc)(void*); // Run every frame by the object
	direction_t direction; // Object direction
	animation_t anim; // Object animation
	u8 frame; // Current animation frame
	u8 animtimer; // Amount of frames left before the frame changes
	bool display; // Should this object be displayed or not
	bool gonnadie;
	// OBJECT SCRATCH SPACE
	bool scratch_1;
} object_t;

typedef struct mapobject_s {
	objecttype_t type;
	s16 x;
	s16 y;
	// This will be used for level editing later, unused for now
	u8 param1;
	u8 param2;
} mapobject_t;

typedef struct objectinfo_s {
	char* texturename; // Name of the texture to be displayed
	void (*initfunc)(void*); // Run when the object is created
	void (*loopfunc)(void*); // Run every frame by the object
	bool hasdirections; // Does this object have directions or just face one way?
	bool hasanims; // Does this object have animations or use one static sprite?
	animdef_t anims[5]; // Defines how this object animates (anim 0-4)
} objectinfo_t;

extern u8 numobjects;

#endif
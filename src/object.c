#include "backend.h"
#include "main.h"
#include "object.h"
#include "objectfunc.h"

#include "obj_earless.h"

#include <stddef.h>
#include <stdlib.h>

object_t* objects;

// For now every object just has one texture, later we'll add more
objectinfo_t objectinfo[NUMOBJECTS] = {
	// OBJ_DUMMY
	{
	"BLANK", // Texture name
	&BlankFunction, // Init function
	&BlankFunction, // Loop function
	false, // Has directions?
	false, // Has animations?
	{
		{false,0,0,0}, // Anim 0
		{false,0,0,0}, // Anim 1
		{false,0,0,0}, // Anim 2
		{false,0,0,0}, // Anim 3
		{false,0,0,0}  // Anim 4
	}
	},
	
	// OBJ_EARLESS
	{
	"EAR", // Texture name
	&EarlessInit, // Init function
	&EarlessLoop, // Loop function
	true, // Has directions?
	true, // Has animations?
	{
		// ANIM 0 - IDLE
		{
		true, // Animation exists
		6, // Number of frames
		10, // Animation speed
		1  // Looping point
		},
		// ANIM 1 - ROLL
		{
		true, // Animation exists
		4, // Number of frames
		5, // Animation speed
		1  // Looping point
		},
		{false,0,0,0}, // Anim 2
		{false,0,0,0}, // Anim 3
		{false,0,0,0}  // Anim 4
	}
	},
	
	// OBJ_CRAWLA
	{
	"CRW",
	&BlankFunction, // Init function
	&BlankFunction, // Loop function
	true, // Has directions?
	true, // Has animations?
	{
		// ANIM 0 - WALK
		{
		true, // Animation exists
		3, // Number of frames
		10, // Animation speed
		0  // Looping point
		},
		{false,0,0,0}, // Anim 1
		{false,0,0,0}, // Anim 2
		{false,0,0,0}, // Anim 3
		{false,0,0,0}  // Anim 4
	}
	},
	
	// OBJ_RING
	{
	"RING",
	&BlankFunction, // Init function
	&BlankFunction, // Loop function
	false, // Has directions?
	true, // Has animations?
	{
		// ANIM 0 - IDLE
		{
		true, // Animation exists
		4, // Number of frames
		10, // Animation speed
		0	// Looping point
		},
		{false,0,0,0}, // Anim 1
		{false,0,0,0}, // Anim 2
		{false,0,0,0}, // Anim 3
		{false,0,0,0}  // Anim 4
	}
	},
	// OBJ_KBZROCK
	{
	"KBZROCK", // Texture name
	&BlankFunction, // Init function
	&BlankFunction, // Loop function
	false, // Has directions?
	false, // Has animations?
	{
		{false,0,0,0}, // Anim 0
		{false,0,0,0}, // Anim 1
		{false,0,0,0}, // Anim 2
		{false,0,0,0}, // Anim 3
		{false,0,0,0}  // Anim 4
	}
	},
	// OBJ_END
	{
	"END", // Texture name
	&BlankFunction, // Init function
	&BlankFunction, // Loop function
	false, // Has directions?
	false, // Has animations?
	{
		{false,0,0,0}, // Anim 0
		{false,0,0,0}, // Anim 1
		{false,0,0,0}, // Anim 2
		{false,0,0,0}, // Anim 3
		{false,0,0,0}  // Anim 4
	}
	},
};

// Create new object
void CreateObject(s16 x, s16 y, s16 type, bool adjustpos) {
	object_t* obj;
	point_t dimensions;

	obj = Backend_Malloc(sizeof(object_t));

	obj->type = type;
		
	obj->display = true;
	obj->gonnadie = false; // Not marked for deletion

	obj->initfunc = objectinfo[type].initfunc;
	obj->loopfunc = objectinfo[type].loopfunc;
		
	// Set direction
	if (objectinfo[type].hasdirections) {
		obj->direction = DIR_RIGHT;
	} else {
		obj->direction = DIR_NULL;
	}
		
	// Set animation
	if (objectinfo[type].hasanims) {
		obj->anim = ANIM_0;
	} else {
		obj->anim = ANIM_NULL;
	}
		
	obj->frame = 0;
	obj->animtimer = objectinfo[type].anims[0].animspeed;
		
	// If texture is not already loaded, load it
	if (!objtextureloaded[type]) {
		objtextureloaded[type] = true; // Mark texture as loaded
		if (objectinfo[type].hasanims) {
			// Go through each animation and load it, if it exists
			for (u8 i = 0; i < NUMANIMATIONS - 1; i++) {
				if (objectinfo[type].anims[0].exists) {
					// Go through each frame and load it
					for (u8 j = 0; j < objectinfo[type].anims[i].numframes; j++) {
						objtextures[type][ANIM_0 + i][j] = Backend_LoadObjTexture(objectinfo[type].texturename, ANIM_0 + i, j); // Load texture
					}
				}
			}
		} else {
			objtextures[type][obj->anim][0] = Backend_LoadObjTexture(objectinfo[type].texturename, ANIM_NULL, 0); // Load texture
		}
	}
		
	// Just make sure we're not executing a NULL pointer
	if (obj->initfunc != NULL) {
		// Run the object's init function
		obj->initfunc(obj);
	} else {
		LogMessage("Object's init function is NULL!\n");
	}
		
	obj->x = x << 3;
	obj->y = y << 3;
	
	if (adjustpos) {
		dimensions = Backend_GetTextureDimensions(objtextures[obj->type][obj->anim][obj->frame]);
		obj->x += (dimensions.x / 2) << 3;
		obj->y += (dimensions.y / 2) << 3;
	}
		
	if (objects == NULL) {
		obj->prev = NULL;
		obj->next = NULL;
		objects = obj;
	} else {
		// Go to end of objects list
		object_t* obj2 = objects;
		while (obj2->next != NULL) {
			obj2 = obj2->next;
		}

		// Append new object to the list
		obj2->next = obj;
		obj->prev = obj2;
		obj->next = NULL;
	}
}

void MarkForDeletion(object_t* obj) {
	obj->gonnadie = true;
}

void DestroyObject(object_t* obj) {
    if (obj->prev)
        obj->prev->next = obj->next;
    else
        objects = obj->next; // Remove the first object

    // Connect the next object to the previous object
    if (obj->next)
        obj->next->prev = obj->prev;

	Backend_Free(obj);
}

// Free every single object in the scene
void FreeObjects() {
	object_t* obj;
	object_t* next;
	
	obj = objects;
	while (obj != NULL) {
		next = obj->next;
		DestroyObject(obj);
		obj = next;
	}
}

void BlankFunction(void* object) {
	return;
}
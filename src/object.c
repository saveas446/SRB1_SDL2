#include "backend.h"
#include "main.h"
#include "object.h"
#include "objectfunc.h"

#include "obj_earless.h"

#include <stddef.h>

object_t objects[MAX_OBJECTS]; // All currently loaded objects
u8 numobjects = 0; // None loaded on startup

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
		{false,0,0}, // Anim 0
		{false,0,0}, // Anim 1
		{false,0,0}, // Anim 2
		{false,0,0}, // Anim 3
		{false,0,0}  // Anim 4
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
		10 // Animation speed
		},
		{false,0,0}, // Anim 1
		{false,0,0}, // Anim 2
		{false,0,0}, // Anim 3
		{false,0,0}  // Anim 4
	}
	},
	
	// OBJ_CRAWLA
	{
	"CRW",
	&BlankFunction, // Init function
	&BlankFunction, // Loop function
	false, // Has directions?
	false, // Has animations?
	{
		{false,0,0}, // Anim 0
		{false,0,0}, // Anim 1
		{false,0,0}, // Anim 2
		{false,0,0}, // Anim 3
		{false,0,0}  // Anim 4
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
		10 // Animation speed
		},
		{false,0,0}, // Anim 1
		{false,0,0}, // Anim 2
		{false,0,0}, // Anim 3
		{false,0,0}  // Anim 4
	}
	}
};

void LoadObjects(scene_t* scene) {
	objecttype_t objecttype;
	for (int i = 0; i < scene->numobjects; i++) {
		numobjects = scene->numobjects;
		objecttype = scene->objects[i].type;
		objects[i].type = objecttype;
		
		objects[i].initfunc = objectinfo[objecttype].initfunc;
		objects[i].loopfunc = objectinfo[objecttype].loopfunc;
		
		// Set direction
		if (objectinfo[objecttype].hasdirections) {
			objects[i].direction = DIR_RIGHT;
		} else {
			objects[i].direction = DIR_NULL;
		}
		
		// Set animation
		if (objectinfo[objecttype].hasanimations) {
			objects[i].animation = ANIM_0;
		} else {
			objects[i].animation = ANIM_NULL;
		}
		
		objects[i].frame = 0;
		objects[i].animtimer = objectinfo[objecttype].animations[0].animspeed;
		
		// If texture is not already loaded, load it
		if (!objtextureloaded[objecttype]) {
			objtextureloaded[objecttype] = true; // Mark texture as loaded
			if (objectinfo[objecttype].hasanimations) {
				// Go through each frame and load it
				for (u8 j = 0; j < objectinfo[objecttype].animations[0].numframes; j++) {
					objtextures[objecttype][objects[i].animation][j] = Backend_LoadObjTexture(objectinfo[objecttype].texturename, ANIM_0, j); // Load texture
				}
			} else {
				objtextures[objecttype][objects[i].animation][0] = Backend_LoadObjTexture(objectinfo[objecttype].texturename, ANIM_NULL, 0); // Load texture
			}
		}
		
		// Just make sure we're not executing a NULL pointer
		if (objects[i].initfunc != NULL) {
			// Run the object's init function
			objects[i].initfunc(&objects[i]);
		} else {
			LogMessage("Object %d's init function is NULL!\n", i);
		}
		
		objects[i].x = scene->objects[i].x << 3;
		objects[i].y = scene->objects[i].y << 3;
		
		objects[i].enabled = true;
	}
}

void BlankFunction(void* object) {
	return;
}
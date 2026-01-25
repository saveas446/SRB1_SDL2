#include "backend.h"
#include "main.h"
#include "object.h"

#include "obj_earless.h"

#include <stddef.h>

object_t objects[MAX_OBJECTS]; // All currently loaded objects
u8 numobjects = 0; // None loaded on startup

// For now every object just has one texture, later we'll add more
objectinfo_t objectinfo[NUMOBJECTS] = {
	// OBJ_DUMMY
	{
	"blank", // Texture name
	&BlankFunction, // Init function
	&BlankFunction // Loop function
	},
	// OBJ_EARLESS
	{
	"earless_idle0_r",
	&EarlessInit, // Init function
	&EarlessLoop // Loop function
	},
	// OBJ_CRAWLA
	{
	"crawla_idle0_r",
	&BlankFunction, // Init function
	&BlankFunction // Loop function
	}
};

void LoadObjects(scene_t* scene) {
	objecttype_t objecttype;
	for (int i = 0; i < scene->numobjects; i++) {
		numobjects = scene->numobjects;
		objecttype = scene->objects[i].type;
		objects[i].type = objecttype;
		
		// If texture is not already loaded, load it
		if (!textureloaded[objecttype]) {
			textureloaded[objecttype] = true; // Mark texture as loaded
			textures[objecttype] = Backend_LoadTexture(objectinfo[objecttype].texturename); // Load texture
		}
		
		objects[i].initfunc = objectinfo[objecttype].initfunc;
		objects[i].loopfunc = objectinfo[objecttype].loopfunc;
		
		// Just make sure we're not executing a NULL pointer
		if (objects[i].initfunc != NULL) {
			// Run the object's init function
			objects[i].initfunc(&objects[i]);
		} else {
			LogMessage("Object %d's init function is NULL!\n", i);
		}
		
		objects[i].x = scene->objects[i].x;
		objects[i].y = scene->objects[i].y;
	}
}

void BlankFunction(void* object) {
	return;
}
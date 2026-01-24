#include "backend.h"
#include "main.h"
#include "object.h"

object_t objects[MAX_OBJECTS]; // All currently loaded objects
u8 numobjects = 0; // None loaded on startup

// For now every object just has one texture, later we'll add more
char* frames[] = {
	"blank",
	"earless_idle0_r",
	"crawla_idle0_r"
};

void LoadObjects(scene_t* scene) {
	objecttype_e objecttype;
	for (int i = 0; i < scene->numobjects; i++) {
		numobjects = scene->numobjects;
		objecttype = scene->objects[i].type;
		objects[i].type = objecttype;
		
		// If texture is not already loaded, load it
		if (!textureloaded[objecttype]) {
			textureloaded[objecttype] = true; // Mark texture as loaded
			textures[objecttype] = Backend_LoadTexture(frames[objecttype]); // Load texture
		}
		objects[i].x = scene->objects[i].x;
		objects[i].y = scene->objects[i].y;
	}
}
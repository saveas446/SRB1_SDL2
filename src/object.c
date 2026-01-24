#include "main.h"
#include "object.h"

// I don't think we will need more than 50 objects... I hope?
#define MAX_OBJECTS 50
object_t object[MAX_OBJECTS]; // All currently loaded objects
u8 numobjects;

// stub for now
void LoadObjects(scene_t* scene) {
	for (int i = 0; i < scene->numobjects; i++) {
		LogMessage("Object %d type: %d X: %d Y: %d\n", i, scene->objects[i].type, scene->objects[i].x, scene->objects[i].y);
	}
}
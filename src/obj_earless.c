#include "main.h"
#include "object.h"

void EarlessInit(void* object) {
	LogMessage("Earless init\n");
	return;
}

void EarlessLoop(void* obj) {
	object_t* object;
	
	// Convert from void* to object_t*
	object = (object_t*)obj;
	
	if (input.axis_x < 0) 
		object->x -= 3;
	if (input.axis_x > 0) 
		object->x += 3;
	
	// Y positions are weird in SDL
	if (input.axis_y < 0) 
		object->y += 3;
	if (input.axis_y > 0) 
		object->y -= 3;
	return;
}
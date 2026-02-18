#include "backend.h"	
#include "main.h"
#include "objectfunc.h"

void EarlessInit(void* obj) {
	return;
}

void EarlessCollision(object_t* object) {
	int overlapx, overlapy;
	int geox, geoy;
	point_t playdimensions = Backend_GetTextureDimensions(objtextures[object->type][object->animation][object->frame]);
	
	playdimensions.x <<= 3;
	playdimensions.y <<= 3;
	// Handle geo collision
	for (int i = 0; i < scene->geo->numrects; i++) {
		
		point_t geodimensions = Backend_GetTextureDimensions(geotextures[scene->geo->rects[i].type]);
		
		
		// Adjust geo position and scale
		geox = scene->geo->rects[i].x * 8 * 8;
		geoy = scene->geo->rects[i].y * 8 * 8;
		
		
			
		geodimensions.x = (geodimensions.x + (geodimensions.x * scene->geo->rects[i].scalex)) << 3;
		geodimensions.y = (geodimensions.y + (geodimensions.y * scene->geo->rects[i].scaley)) << 3;
		
		// Is the player colliding with the ground?
		if (/* object->x < geox + geodimensions.x && object->x + playdimensions.x > scene->geo->rects[i].x && */                             
			object->y + playdimensions.y > geoy && object->y < geoy + geodimensions.y) {	
			
			overlapy = Backend_Min(object->y + playdimensions.y, geoy + geodimensions.y) - Backend_Max(object->y, geoy);
			
			object->y -= overlapy;
			
			// Resolve Y-axis
			if ((object->y + (playdimensions.y / 2)) < (geoy + (geodimensions.y / 2))) {
				object->flags |= OBF_ONGROUND;
			} else {
				object->flags &= ~OBF_ONGROUND;
			}
			
			object->vy = 0;
			
			LogMessage("Collision! overlap: %d\n", overlapy);
		} else {
			object->flags &= ~OBF_ONGROUND;
			object->vy += 2;
		}
	}
}

void EarlessLoop(void* obj) {
	object_t* object;
	
	// Convert from void* to object_t*
	object = (object_t*)obj;
	
	if (input.axis_x < 0) 
		object->x -= 32;
	if (input.axis_x > 0) 
		object->x += 32;
	
 	if (input.buttons & BT_BUTTON1 && object->flags & OBF_ONGROUND) 
		object->vy = -70;
	
	object->y += object->vy;
	
	EarlessCollision(object); 
	
	return;
}
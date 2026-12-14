#include <stddef.h>

#include "backend.h"	
#include "main.h"
#include "objectfunc.h"

void EarlessInit(void* obj) {
	return;
}

void EarlessCollision(object_t* object) {
	int overlapx, overlapy;
	int geox, geoy;
	point_t playdimensions = Backend_GetTextureDimensions(objtextures[object->type][object->anim][object->frame]);
	
	playdimensions.x <<= 3;
	playdimensions.y <<= 3;

	// Use center of sprite for collision
	int playerx = object->x - (playdimensions.x >> 1);
	int playery = object->y - (playdimensions.y >> 1);

	object->flags &= ~OBF_ONGROUND;
	
	// Handle geo collision
	for (int i = 0; i < numgeos; i++) {
		
		if (geos[i].coltype == COL_NONSOLID)
			continue;

			point_t geodimensions = Backend_GetTextureDimensions(geotextures[geos[i].type]);
			
			
			// Adjust geo position and scale
			geox = geos[i].x * 8 * 8;
			geoy = geos[i].y * 8 * 8;
			
			
				
			geodimensions.x = (geodimensions.x * geos[i].scalex) << 3;
			geodimensions.y = (geodimensions.y * geos[i].scaley) << 3;
			
			// Shortened version that only handles collisions from above
			if (geos[i].coltype == COL_ONEWAY) {
				if (playerx + playdimensions.x > geox && playerx < geox + geodimensions.x &&                            
					playery + playdimensions.y > geoy && playery < geoy + geodimensions.y) {	
					
					overlapy = Backend_Min(playery + playdimensions.y, geoy + geodimensions.y) - Backend_Max(playery, geoy);
					
					if (!(overlapx < overlapy)) {
						// Resolve Y-axis
						if ((playery + (playdimensions.y >> 1)) < (geoy + (geodimensions.y / 2)) && object->vy > 0) {
							playery -= overlapy;
							object->flags |= OBF_ONGROUND;
							object->vy = 0;
						}
					}
				}
			}
				
			if (geos[i].coltype == COL_SOLID) {
				// Is the player colliding with the ground?
				if (playerx + playdimensions.x > geox && playerx < geox + geodimensions.x &&                            
					playery + playdimensions.y > geoy && playery < geoy + geodimensions.y) {	
					
					overlapx = Backend_Min(playerx + playdimensions.x, geox + geodimensions.x) - Backend_Max(object->x, geox);
					overlapy = Backend_Min(playery + playdimensions.y, geoy + geodimensions.y) - Backend_Max(object->y, geoy);
					
					
					if (overlapx < overlapy) {
						// Resolve X-axis
						if ((playerx + (playdimensions.x / 2)) < (geox + (geodimensions.x / 2)))
							playerx -= overlapx;
						else
							playerx += overlapx;
						object->vx = 0;
					} else {
						// Resolve Y-axis
						if ((playery + (playdimensions.y / 2)) < (geoy + (geodimensions.y / 2))) {
							playery -= overlapy;
							object->flags |= OBF_ONGROUND;
						} else {
							playery += overlapy;
						}
						object->vy = 0;
					}
				}
			}
				
	}
	
	if (!object->flags & OBF_ONGROUND) {
		object->vy += 2;
	}

	// Save back to player position values
	object->x = playerx + (playdimensions.x >> 1);
	object->y = playery + (playdimensions.y >> 1);
}

void EarlessObjectCollision(object_t* object) {
	
	// Get player dimensions
	point_t playdimensions = Backend_GetTextureDimensions(objtextures[object->type][object->anim][object->frame]);
	playdimensions.x <<= 3;
	playdimensions.y <<= 3;

	// Go to end of objects list
	object_t* obj2 = objects;
	while (obj2->next != NULL) {
		switch (obj2->type) {
			case OBJ_RING:
				// Get ring dimensions
				point_t ringdimensions = Backend_GetTextureDimensions(objtextures[obj2->type][obj2->anim][obj2->frame]);	
				ringdimensions.x <<= 3;
				ringdimensions.y <<= 3;

				// Check for collision
				if (object->x + playdimensions.x > obj2->x && object->x < obj2->x + ringdimensions.x &&                            
					object->y + playdimensions.y > obj2->y && object->y < obj2->y + ringdimensions.y) {	
					DestroyObject(obj2); // Destroy the object
					plr_rings++; // Increment rings counter
				}
				break;
		}

		obj2 = obj2->next;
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
	
 	if (input.buttons & BT_BUTTON1 && object->flags & OBF_ONGROUND) {
		object->vy = -52;
		//object->anim = ANIM_1;
	}
	
	if (!(framecounter & 15)) {
		LogMessage("%d %d\n", object->x, object->y);
	}

	object->y += object->vy;
	
	// Check for geo collision
	EarlessCollision(object); 
	
	// Check for object collision
	EarlessObjectCollision(object);

	if (object->flags & OBF_ONGROUND) 
		object->anim = ANIM_0;	// Use standing animation

	return;
}
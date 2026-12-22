#include <stddef.h>
#include <stdio.h>

#include "backend.h"	
#include "main.h"
#include "obj_earless.h"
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

	s16 playerx = object->x - (playdimensions.x >> 1);
	s16 playery = object->y - (playdimensions.y >> 1);
	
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
						if ((playery + (playdimensions.y / 2)) < (geoy + (geodimensions.y / 2)) && object->vy > 0) {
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
					
					overlapx = Backend_Min(playerx + playdimensions.x, geox + geodimensions.x) - Backend_Max(playerx, geox);
					overlapy = Backend_Min(playery + playdimensions.y, geoy + geodimensions.y) - Backend_Max(playery, geoy);
					
					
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
	
	// Check left boundary
	if (playerx < 0) {
		switch (bound_left) {
			case BOUND_STOP:
				playerx = 0;
				break;
			case BOUND_NEXTLEVEL:
				// go to next level
				break;
			case BOUND_DONTCARE:
				break;
		}
	}

	// Check right boundary
	if (playerx > (GAME_WIDTH << 3) - playdimensions.x) {
		switch (bound_right) {
			case BOUND_STOP:
				playerx = (GAME_WIDTH << 3) - playdimensions.x;
				break;
			case BOUND_NEXTLEVEL:
				// go to next level
				break;
			case BOUND_DONTCARE:
				break;
		}
	}

	// Check top boundary
	if (playery < 0) {
		switch (bound_top) {
			case BOUND_STOP:
				playery = 0;
				break;
			case BOUND_NEXTLEVEL:
				// go to next level
				break;
			case BOUND_DONTCARE:
				break;
		}
	}

	// Check bottom boundary
	if (playery > (GAME_HEIGHT << 3) - playdimensions.y) {
		switch (bound_bottom) {
			case BOUND_STOP:
				playery = (GAME_HEIGHT << 3) - playdimensions.y;
				break;
			case BOUND_NEXTLEVEL:
				// go to next level
				break;
			case BOUND_DONTCARE:
				break;
		}
	}

	// Save back to player position values
	object->x = playerx + (playdimensions.x >> 1);
	object->y = playery + (playdimensions.y >> 1);

	object->vy += 2;
}

void EarlessObjectCollision(object_t* object) {
	object_t* obj3;
	object_t* next;

	// Get player dimensions
	point_t plrdm = Backend_GetTextureDimensions(objtextures[object->type][object->anim][object->frame]);
	plrdm.x <<= 3;
	plrdm.y <<= 3;

	// Go to end of objects list
	object_t* obj2 = objects;
	
	while (obj2 != NULL) {
		next = obj2->next;

		// Don't bother checking for collision if this is an object of a type we don't care about
		if (obj2->type != OBJ_RING && obj2->type != OBJ_CRAWLA) {
			obj2 = next;
			continue;
		}
		// Get object dimensions
		point_t objdm = Backend_GetTextureDimensions(objtextures[obj2->type][obj2->anim][obj2->frame]);	
		objdm.x <<= 3;
		objdm.y <<= 3;

		// Check for collision
		if (object->x + plrdm.x > obj2->x && object->x < obj2->x + objdm.x &&                            
			object->y + plrdm.y > obj2->y && object->y < obj2->y + objdm.y) {	
			switch (obj2->type) {
				case OBJ_RING:
					obj3 = obj2;
					obj2 = obj2->prev;
					MarkForDeletion(obj3);
					plr_rings++; // Increment rings counter
					break;
				case OBJ_CRAWLA:
					if (object->anim == ANIM_1) {
						obj3 = obj2;
						obj2 = obj2->prev;
						MarkForDeletion(obj3);
					} else {
						if (plr_rings == 0 && !object->earless_hit) {
							MarkForDeletion(object); // die
							return;
						} else if (!object->earless_hit) {
							// get hit
							plr_rings = 0;
							object->earless_hit = true;
						}
					}
					break;
			}
		}

		obj2 = next;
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
		object->anim = ANIM_1;
		object->frame = 0;
	} else if (object->flags & OBF_ONGROUND && object->anim != ANIM_0) {
		object->anim = ANIM_0;	// Use standing animation
	}

	// Position display
	//if (!(framecounter % 16))
	//	printf("Pos: %d %d\n", object->x, object->y);

	if (object->earless_hit) {
		if (framecounter & 4)
			object->display = true;
		else
			object->display = false;

		// Every 5 seconds (because this is how it works in the original)
		if (!(framecounter % 360)) {
			object->display = true;
			object->earless_hit = false;
		}
	}

	// Apply vertical force
	object->y += object->vy;
	
	// Check for geo collision
	EarlessCollision(object); 
	
	// Check for object collision
	EarlessObjectCollision(object);

	return;
}
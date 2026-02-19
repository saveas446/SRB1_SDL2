#include "backend.h"
#include "debug.h"
#include "object.h"
#include "objectfunc.h"
#include "main.h"
#include "types.h"


#include <stdbool.h>
#include <stddef.h>

#ifndef SATURNRINGLIB
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#endif

void SRB1_Main();
void SRB1_Loop();

// Updated by the backend, read by the game itself.
input_t input;
bool quitting = false;

bool editmode = false;

void* objtextures[MAX_OBJECTS][NUMANIMATIONS][MAX_FRAMES]; // Textures are marked as void pointers, what format they are in is irrelevant except if you're the backend
bool objtextureloaded[MAX_OBJECTS];

//KBZ1 first screen
geometry_t kbz1_1geo = {
	14,
	{
	{GEO_KBZGROUND, 68, 0, 3, 8, COL_SOLID},
	{GEO_KBZGRASS, 34, 14, 14, 1, COL_SOLID},
	{GEO_KBZGROUND, 34, 16, 3, 2, COL_SOLID},
	{GEO_KBZGRASS, 0, 18, 10, 1, COL_SOLID},
	{GEO_KBZGROUND, 0, 20, 5, 2, COL_SOLID},
	{GEO_KBZGRASS, 30, 28, 8, 1, COL_SOLID},
	{GEO_KBZGROUNDFLIP, 30, 30, 4, 3, COL_SOLID},
	{GEO_KBZGROUND, 46, 16, 4, 20, COL_SOLID},
	{GEO_KBZGRASS, 0, 34, 8, 1, COL_SOLID},
	{GEO_KBZGROUND, 0, 36, 4, 1, COL_SOLID},
	{GEO_KBZGROUND, 0, 40, 6, 2, COL_SOLID},
	{GEO_KBZGRASS, 0, 38, 12, 1, COL_SOLID},
	{GEO_KBZGROUND, 0, 50, 24, 3, COL_SOLID},
	{GEO_KBZGRASS, 0, 48, 40, 1, COL_SOLID}
	},	
};

scene_t kbz1_1 = {
// BACKGROUND
	BG_SOLIDCOLOR,
	{0, 255, 255},
	{0, 0, 0},
// GEOMETRY
	&kbz1_1geo,
// OBJECTS
	4, // number of objects in scene
	{
	{OBJ_EARLESS, 64, 64, 0, 0},
	{OBJ_CRAWLA, 96, 128, 0, 0},
	{OBJ_CRAWLA, 256, 64, 0, 0},
	{OBJ_CRAWLA, 384, 384, 0, 0}
	}
};

//Collision testing map
geometry_t coltestgeo = {
	6,
	{
	{GEO_KBZGROUND, 0, 50, 24, 3, COL_SOLID},
	{GEO_KBZGRASS, 0, 48, 40, 1, COL_SOLID},
	{GEO_KBZGROUND, 28, 40, 3, 2, COL_SOLID},
	{GEO_KBZGROUND, 52, 26, 3, 3, COL_SOLID},
	{GEO_KBZBREAKABLE, 66, 26, 3, 3, COL_NONSOLID},
	{GEO_KBZGROUND, 0, 34, 3, 2, COL_ONEWAY},
	},	
};

scene_t coltest = {
// BACKGROUND
	BG_SOLIDCOLOR,
	{255, 255, 255},
	{0, 0, 0},
// GEOMETRY
	&coltestgeo,
// OBJECTS
	1, // number of objects in scene
	{
	{OBJ_EARLESS, 64, 64, 0, 0}
	}
};


scene_t* scene; // Currently loaded scene

int main(int argc, char *argv[])
{
	SRB1_Main();
	SRB1_Loop();
    return 0;
}

void SRB1_Main() {
	
	scene = &coltest;
	
	Backend_InitGraphics(GAME_WIDTH, GAME_HEIGHT);
	Backend_SetTitle("SONIC THE HEDGEHOG ROBO-BLAST!");
	
	LoadGeo(scene->geo);
	
	LoadObjects(scene);
}

void SRB1_Loop() {
	objecttype_t objecttype = OBJ_DUMMY;
	color_t color;
	
	while (!quitting) {
		
	// I don't care enough to implement this on other platforms. Logically editing should only happen on PC
	#ifndef SATURNRINGLIB
		if (input.buttons & BT_DEBUG) { 
			editmode = true;
			LogMessage("Enabled edit mode!\n");
				
			// Reset object X and Y positions
			for (int i = 0; i < scene->numobjects; i++) {
				objects[i].x = scene->objects[i].x << 3;
				objects[i].y = scene->objects[i].y << 3;
			}
		}
	
		EditMode();
	#endif
		
			// Only run game logic if not in edit mode
			if (!editmode) {
				// Run game logic
				for (int i = 0; i < numobjects; i++) {
					// Make sure it's not NULL
					if (objects[i].loopfunc != NULL) {
						// Run the object's loop function
						objects[i].loopfunc(&objects[i]);
					} else {
						LogMessage("Object %d's loop function is NULL!\n", i);
					}
					
					// Animation updates
					objecttype = objects[i].type;
					
					// If object has animations, update animation state
					if (objectinfo[objecttype].animations.hasanimations) {
						if (!objects[i].animtimer) {
							objects[i].frame++;
							objects[i].frame %= objectinfo[objecttype].animations.numframes; // Make sure to only use frames that exist
							objects[i].animtimer = objectinfo[objecttype].animations.animspeed;
						} else {
							objects[i].animtimer--;
						}
					}
				}
			}
			
			Backend_RenderBackground(scene->bg, scene->color1, scene->color2);
			
			// Geometry is just visual for now, collision will be done with it later
			DrawGeo();
			
			// Draw objects
			for (int i = 0; i < numobjects; i++) {
				if (objtextureloaded[objects[i].type]) {
					// oh god
					Backend_DrawObjTexture(objtextures[objects[i].type][objects[i].animation][objects[i].frame], objects[i].x >> 3, objects[i].y >> 3);
				} else {
					LogMessage("Texture not loaded for object index %d!\n", objects[i].type);
				}
			}
		
		Backend_Update();
	}
}

void LogMessage(char *msg, ...)
{
#ifdef SATURNRINGLIB
	Backend_LogString(msg);
#else
	va_list args;
	va_start(args, msg);

	int len = vsnprintf(NULL, 0, msg, args);
	va_end(args);

	char* buffer = (char*)malloc(len + 1);

	va_start(args, msg);
	vsnprintf(buffer, len + 1, msg, args);
	va_end(args);

	Backend_LogString(buffer);
#endif
}
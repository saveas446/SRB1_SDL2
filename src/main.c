#include "backend.h"
#include "object.h"
#include "objectfunc.h"
#include "main.h"
#include "types.h"

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void SRB1_Main();
void SRB1_Loop();

// Updated by the backend, read by the game itself.
input_t input;
bool quitting = false;

void* objtextures[MAX_OBJECTS][NUMANIMATIONS][MAX_FRAMES]; // Textures are marked as void pointers, what format they are in is irrelevant except if you're the backend
bool objtextureloaded[MAX_OBJECTS];

//KBZ1 first screen
geometry_t testgeo = {
	14,
	{
	{GEO_KBZGROUND, 68, 0, 3, 8},
	{GEO_KBZGRASS, 34, 14, 14, 1},
	{GEO_KBZGROUND, 34, 16, 3, 2},
	{GEO_KBZGRASS, 0, 18, 10, 1},
	{GEO_KBZGROUND, 0, 20, 5, 2},
	{GEO_KBZGRASS, 30, 28, 8, 1},
	{GEO_KBZGROUNDFLIP, 30, 30, 4, 3},
	{GEO_KBZGROUND, 46, 16, 4, 20},
	{GEO_KBZGRASS, 0, 34, 8, 1},
	{GEO_KBZGROUND, 0, 36, 4, 1},
	{GEO_KBZGROUND, 0, 40, 6, 2},
	{GEO_KBZGRASS, 0, 38, 12, 1},
	{GEO_KBZGROUND, 0, 50, 24, 3},
	{GEO_KBZGRASS, 0, 48, 40, 1}
	},	
};

scene_t testscene = {
// BACKGROUND
	BG_SOLIDCOLOR,
	{0, 255, 255},
	{0, 0, 0},
// GEOMETRY
	&testgeo,
// OBJECTS
	4, // number of objects in scene
	{
	{OBJ_EARLESS, 64, 64, 0, 0},
	{OBJ_CRAWLA, 96, 128, 0, 0},
	{OBJ_CRAWLA, 256, 64, 0, 0},
	{OBJ_CRAWLA, 384, 384, 0, 0}
	}
};

int main(int argc, char *argv[])
{
	SRB1_Main();
	SRB1_Loop();
    return 0;
}

void SRB1_Main() {
	Backend_InitGraphics(GAME_WIDTH, GAME_HEIGHT);
	Backend_SetTitle("SONIC THE HEDGEHOG ROBO-BLAST!");
	
	// This just loads the required textures for the geo, 
	// it might do more when we're running collision checks and stuff later
	LoadGeo(testscene.geo);
	
	LoadObjects(&testscene);
}

void SRB1_Loop() {
	objecttype_t objecttype = OBJ_DUMMY;
	color_t color;
	
	while (!quitting) {
		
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
#ifdef SATURNRINGLIB
					objects[i].animtimer = objectinfo[objecttype].animations.animspeed / 2;
#else
					objects[i].animtimer = objectinfo[objecttype].animations.animspeed;
#endif
				} else {
					objects[i].animtimer--;
				}
			}	
		}
		
		Backend_RenderBackground(testscene.bg, testscene.color1, testscene.color2);
		
		// Geometry is just visual for now, collision will be done with it later
		DrawGeo(testscene.geo);
		
		// Draw objects
		for (int i = 0; i < numobjects; i++) {
			if (objtextureloaded[objects[i].type]) {
				// oh god
				Backend_DrawObjTexture(objtextures[objects[i].type][objects[i].animation][objects[i].frame], objects[i].x, objects[i].y);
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
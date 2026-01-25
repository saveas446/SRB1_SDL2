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

// For now every object just has one texture, later we'll add more
void* textures[MAX_OBJECTS][NUMANIMATIONS][MAX_FRAMES]; // Textures are marked as void pointers, what format they are in is irrelevant except if you're the backend
bool textureloaded[MAX_OBJECTS];

geometry_t testgeo = {
	2,
	{
	{GEO_KBZGROUND, 24, 24, 1, 1},	
	{GEO_KBZGROUND, 0, 40, 24, 3}	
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
	5, // number of objects in scene
	{
	{OBJ_EARLESS, 64, 64, 0, 0},
	{OBJ_CRAWLA, 96, 128, 0, 0},
	{OBJ_CRAWLA, 256, 64, 0, 0},
	{OBJ_CRAWLA, 384, 384, 0, 0},
	{OBJ_DUMMY, 0, 320, 0, 0}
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
					objects[i].animtimer = objectinfo[objecttype].animations.animspeed;
				} else {
					objects[i].animtimer--;
				}
			}	
		}
		
		Backend_RenderBackground(testscene.bg, testscene.color1, testscene.color2);
		
		// Draw objects
		for (int i = 0; i < numobjects; i++) {
			if (textureloaded[objects[i].type]) {
				Backend_DrawTexture(textures[objects[i].type][objects[i].animation][objects[i].frame], objects[i].x, objects[i].y);
			} else {
				LogMessage("Texture not loaded for object index %d!\n", objects[i].type);
			}
		}
		Backend_Update();
	}
}

void LogMessage(char *msg, ...)
{
	va_list args;
	va_start(args, msg);

	int len = vsnprintf(NULL, 0, msg, args);
	va_end(args);

	char* buffer = (char*)malloc(len + 1);

	va_start(args, msg);
	vsnprintf(buffer, len + 1, msg, args);
	va_end(args);

	Backend_LogString(buffer);
}
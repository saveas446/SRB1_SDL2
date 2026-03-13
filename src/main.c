#include "backend.h"
#ifndef SATURNRINGLIB
#include "debug.h"
#endif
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

u16 framecounter;

void* objtextures[MAX_OBJECTS][NUMANIMATIONS][MAX_FRAMES]; // Textures are marked as void pointers, what format they are in is irrelevant except if you're the backend
bool objtextureloaded[MAX_OBJECTS];

void* rings;
void* numbers[10]; // 0-9 graphics
void* soniclives;

geometry_t kbz1_1_geo = {
	14,
	{
	{0, 68, 0, 3, 8, COL_SOLID},
	{2, 34, 14, 14, 1, COL_ONEWAY},
	{0, 34, 16, 3, 2, COL_NONSOLID},
	{2, 0, 18, 10, 1, COL_ONEWAY},
	{0, 0, 20, 5, 2, COL_NONSOLID},
	{2, 30, 28, 8, 1, COL_ONEWAY},
	{1, 30, 30, 4, 3, COL_NONSOLID},
	{0, 46, 16, 4, 20, COL_SOLID},
	{2, 0, 34, 8, 1, COL_ONEWAY},
	{0, 0, 36, 4, 1, COL_NONSOLID},
	{0, 0, 40, 6, 2, COL_NONSOLID},
	{2, 0, 38, 12, 1, COL_ONEWAY},
	{0, 0, 50, 24, 3, COL_SOLID},
	{2, 0, 48, 40, 1, COL_SOLID}
	}
};
scene_t kbz1_1 = {
// BACKGROUND
	0,
	{0, 255, 255},
	{0, 0, 0},
// GEOMETRY
	&kbz1_1_geo,
// OBJECTS
	5, // number of objects in scene
	{
	{1, 311, 316, 0, 0},
	{2, 146, 271, 0, 0},
	{2, 130, 111, 0, 0},
	{2, 176, 351, 0, 0},
	{OBJ_RING, 64, 351, 0, 0}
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

void LoadScene(scene_t* scene) {
	LoadGeo(scene->geo);
	LoadObjects(scene);
}

// Load HUD textures
void LoadHUD() {
	rings = Backend_LoadTexture("HUD_RNGS");
	soniclives = Backend_LoadTexture("HUD_SONC");
	numbers[0] = Backend_LoadTexture("HUD_0");
	numbers[1] = Backend_LoadTexture("HUD_1");
	numbers[2] = Backend_LoadTexture("HUD_2");
	numbers[3] = Backend_LoadTexture("HUD_3");
	numbers[4] = Backend_LoadTexture("HUD_4");
	numbers[5] = Backend_LoadTexture("HUD_5");
	numbers[6] = Backend_LoadTexture("HUD_6");
	numbers[7] = Backend_LoadTexture("HUD_7");
	numbers[8] = Backend_LoadTexture("HUD_8");
	numbers[9] = Backend_LoadTexture("HUD_9");
}

void SRB1_Main() {
	
	scene = &kbz1_1;
	
	Backend_InitGraphics(GAME_WIDTH, GAME_HEIGHT);
	Backend_SetTitle("SONIC THE HEDGEHOG ROBO-BLAST!");
	
	LoadScene(scene);
	LoadHUD();
}

// Draw number with the default Clickteam counter graphics
// Maxes out at 999
void DrawNumber(u16 number, u16 x, u16 y) {
	
	// Ones digit
	Backend_DrawTexture(numbers[number % 10], x, y);
		
	// Tens digit
	if (number > 9) {
		Backend_DrawTexture(numbers[((number % 100) - number % 10) / 10], x-12, y);
	}
	
	// Hundreds digit
	if (number > 99) {
		Backend_DrawTexture(numbers[(number % 1000 - (number % 100) - (number % 10)) / 100], x-24, y);
	}
}

// Draw HUD
void DrawHUD() {
	Backend_DrawTexture(rings, 5, 11);
	Backend_DrawTexture(soniclives, 0, 435);
	DrawNumber(0, 67, 5); // Rings counter
	DrawNumber(3, 76, 453); // Rings counter
}

void SRB1_Loop() {
	objecttype_t objecttype = OBJ_DUMMY;
	color_t color;
	
	framecounter = 0;
	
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
					
					if (!objects[i].enabled)
						continue;
					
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
					if (objectinfo[objecttype].hasanimations) {
						if (!objects[i].animtimer) {
							objects[i].frame++;
							objects[i].frame %= objectinfo[objecttype].animations[objects[i].animation-1].numframes; // Make sure to only use frames that exist
							objects[i].animtimer = objectinfo[objecttype].animations[objects[i].animation-1].animspeed;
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
				
				if (!objects[i].enabled)
					continue;
					
				if (objtextureloaded[objects[i].type]) {
					// oh god
					
#ifndef SATURNRINGLIB
					// Flash if selected and changing objects in edit mode
					if (!editmode || !(currentmode == OBJECT_MODE && selection == i && enableblinking && !(framecounter & 16)))
#endif
						Backend_DrawObjTexture(objtextures[objects[i].type][objects[i].animation][objects[i].frame], objects[i].x >> 3, objects[i].y >> 3);
				} else {
					LogMessage("Texture not loaded for object index %d!\n", objects[i].type);
				}
			}
			
			DrawHUD();
			
		Backend_Update();
		framecounter++;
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
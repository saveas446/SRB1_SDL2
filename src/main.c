#include "backend.h"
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

u16 framecounter;

void* objtextures[NUMOBJECTS][NUMANIMATIONS][MAX_FRAMES]; // Textures are marked as void pointers, what format they are in is irrelevant except if you're the backend
bool objtextureloaded[NUMOBJECTS];

bgtype_t bg;
color_t color1;
color_t color2;

// HUD graphics
void* gfx_rings;
void* gfx_numbers[10]; // 0-9 graphics
void* gfx_soniclives;

u16 plr_rings;
u16 plr_lives;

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
	{OBJ_EARLESS, 320, 348, 0, 0},
	{OBJ_CRAWLA, 146, 288, 0, 0},
	{OBJ_CRAWLA, 130, 128, 0, 0},
	{OBJ_RING, 256, 368, 0, 0},
	{OBJ_CRAWLA, 176, 368, 0, 0}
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
	bg = scene->bg;
	color1 = scene->color1;
	color2 = scene->color2;
}

// Load HUD textures
void LoadHUD() {
	gfx_rings = Backend_LoadTexture("HUD_RNGS");
	gfx_soniclives = Backend_LoadTexture("HUD_SONC");
	gfx_numbers[0] = Backend_LoadTexture("HUD_0");
	gfx_numbers[1] = Backend_LoadTexture("HUD_1");
	gfx_numbers[2] = Backend_LoadTexture("HUD_2");
	gfx_numbers[3] = Backend_LoadTexture("HUD_3");
	gfx_numbers[4] = Backend_LoadTexture("HUD_4");
	gfx_numbers[5] = Backend_LoadTexture("HUD_5");
	gfx_numbers[6] = Backend_LoadTexture("HUD_6");
	gfx_numbers[7] = Backend_LoadTexture("HUD_7");
	gfx_numbers[8] = Backend_LoadTexture("HUD_8");
	gfx_numbers[9] = Backend_LoadTexture("HUD_9");
}

void SRB1_Main() {
	scene = &kbz1_1;
	plr_lives = 3;
	plr_rings = 0;
	
	Backend_InitGraphics(GAME_WIDTH, GAME_HEIGHT);
	Backend_SetTitle("SONIC THE HEDGEHOG ROBO-BLAST!");
	
	LoadScene(scene);
	LoadHUD();
}

// Draw number with the default Clickteam counter graphics
// Maxes out at 999
void DrawNumber(u16 number, u16 x, u16 y) {
	// Ones digit
	Backend_DrawTexture(gfx_numbers[number % 10], x, y);
		
	// Tens digit
	if (number > 9) {
		Backend_DrawTexture(gfx_numbers[((number % 100) - number % 10) / 10], x-12, y);
	}
	
	// Hundreds digit
	if (number > 99) {
		Backend_DrawTexture(gfx_numbers[(number % 1000 - (number % 100) - (number % 10)) / 100], x-24, y);
	}
}

// Draw HUD
void DrawHUD() {
	Backend_DrawTexture(gfx_rings, 5, 11);
	Backend_DrawTexture(gfx_soniclives, 0, 435);
	DrawNumber(plr_rings, 67, 5); // Rings counter
	DrawNumber(plr_lives, 76, 453); // Lives counter
}

void SRB1_Loop() {
	objecttype_t objecttype = OBJ_DUMMY;
	object_t* obj;
	object_t* next;
	color_t color;
	
	framecounter = 0;
	
	while (!quitting) {		
		// Run game logic
		obj = objects;
		while (obj != NULL) {
			next = obj->next;														
			// If object has animations, update animation state
			if (objectinfo[obj->type].hasanims) {

				//LogMessage("Object frame: %d\n", obj->frame);
				if (!obj->animtimer) {
					obj->frame++;

					// Loop back to loop point if over the amount of frames in this animation
					if (obj->frame >= objectinfo[obj->type].anims[obj->anim-1].numframes)
						obj->frame = objectinfo[obj->type].anims[obj->anim-1].looppoint;

					obj->animtimer = objectinfo[obj->type].anims[obj->anim-1].animspeed;
				} else {
					obj->animtimer--;
				}
			}

			// Make sure it's not NULL
			if (obj->loopfunc != NULL) {
				// Run the object's loop function
				obj->loopfunc(obj);
			} else {
				LogMessage("Object's loop function is NULL!\n");
			}

			// Iterate
			obj = next;
		}

		// Delete objects that need to be deleted
		obj = objects;
		while (obj != NULL) {
			next = obj->next;
			if (obj->gonnadie) {
				DestroyObject(obj);
			}
			obj = next;
		}

		Backend_RenderBackground(bg, color1, color2);
		
		DrawGeo();
				
		// Draw objects
		obj = objects;
		while (obj != NULL) {	
			next = obj->next;		
			if (objtextureloaded[obj->type]) {
				if (obj->display) {
					point_t dimensions = Backend_GetTextureDimensions(objtextures[obj->type][obj->anim][obj->frame]);
					
					// Object position converted to screen position - center of sprite
					point_t drawpos = {(obj->x >> 3) - (dimensions.x >> 1), (obj->y >> 3) - (dimensions.y >> 1)};

					// oh god
					Backend_DrawObjTexture(objtextures[obj->type][obj->anim][obj->frame], drawpos.x, drawpos.y);
				}
			} else {
				LogMessage("Texture not loaded for object index %d!\n", obj->type);
			}

			// Iterate
			obj = next;	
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
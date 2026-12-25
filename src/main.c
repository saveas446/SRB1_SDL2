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

u8 bound_left;
u8 bound_right;
u8 bound_top;
u8 bound_bottom;

// Set to true if we should go to the next scene
bool nextlvl;

u8 scenenum;
char* scenenames[] = {
	"kbz1_1",
	"kbz1_2",
	"kbz1_3",
	"kbz1boss",
	"kbz2_1",
	"kbz2_2",
	"kbz2_3",
	"kbz2boss"
};

// HUD graphics
void* gfx_rings;
void* gfx_numbers[10]; // 0-9 graphics
void* gfx_soniclives;

u16 plr_rings;
u16 plr_lives;

int main(int argc, char *argv[])
{
	SRB1_Main();
	SRB1_Loop();
    return 0;
}

#ifndef SATURNRINGLIB
typedef struct {
	u8 type;
	u8 x;
	u8 y;
	u8 scalex;
	u8 scaley;
	u8 coltype;
} filegeo_t;

typedef struct {
	u8 type;
	s16 x;
	s16 y;
    u8 param1;
    u8 param2;
} fileobj_t;
#endif

void LoadScene(char* path) {
#ifndef SATURNRINGLIB
	char path2[20]; 
	sprintf(path2, "levels/%s.scn", path);
	
	FILE* file = fopen(path2, "rb");

	// Whoops! No file
	if (!file) {
		LogMessage("Could not find scene %s!\n", path);
		quitting = true;
		return;
	}

	LogMessage("Loading scene %s\n", path);

	// Skip header
	fseek(file, 0x04, SEEK_SET);

	// Read in background info
	u8 u8_buffer;
	fread(&u8_buffer, sizeof(u8), 1, file);
	bg = u8_buffer;

	fread(&color1, sizeof(color_t), 1, file);
	fread(&color2, sizeof(color_t), 1, file);

	fread(&bound_left, sizeof(u8), 1, file);
	fread(&bound_right, sizeof(u8), 1, file);
	fread(&bound_top, sizeof(u8), 1, file);
	fread(&bound_bottom, sizeof(u8), 1, file);

	// Read in geos
	u16 u16_buffer;
	fread(&u16_buffer, sizeof(u16), 1, file);
	numgeos = u16_buffer & 0xFF;

	for (int i = 0; i < numgeos; i++) {
		filegeo_t geobuf;
		fread(&geobuf, sizeof(filegeo_t), 1, file);

		geotextures[geobuf.type] = Backend_LoadTexture(geonames[geobuf.type]);
		geotextureloaded[geobuf.type] = true;

		geos[i].type = geobuf.type;
		geos[i].x = geobuf.x;
		geos[i].y = geobuf.y;
		geos[i].scalex = geobuf.scalex;
		geos[i].scaley = geobuf.scaley;
		geos[i].coltype = geobuf.coltype;
	}

	// Read in objects
	fread(&u16_buffer, sizeof(u16), 1, file);
	u16 numobjs = u16_buffer;

	for (int i = 0; i < numobjs; i++) {
		fileobj_t objbuf;
		fread(&objbuf.type, sizeof(u8), 1, file);
		fread(&objbuf.x, sizeof(s16), 1, file);
		fread(&objbuf.y, sizeof(s16), 1, file);
		fread(&objbuf.param1, sizeof(u8), 1, file);
		fread(&objbuf.param2, sizeof(u8), 1, file);

		CreateObject(objbuf.x, objbuf.y, objbuf.type, true);
	}

	fclose(file);
#else
	#error "Scene loading from file is not implemented!!"
#endif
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
	plr_lives = 3;
	plr_rings = 0;
	
	Backend_InitGraphics(GAME_WIDTH, GAME_HEIGHT);
	Backend_SetTitle("SONIC THE HEDGEHOG ROBO-BLAST!");
	
	// Load first scene
	scenenum = 0;
	LoadScene(scenenames[scenenum]);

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
		// Go to next level, the flag is set
		if (nextlvl) {
			nextlvl = false;
			FreeObjects();
			numgeos = 0;
			scenenum++;
			LoadScene(scenenames[scenenum]);
		}
		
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
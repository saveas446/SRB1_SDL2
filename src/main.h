#ifndef MAIN_H
#define MAIN_H

#include "geo.h"
#include "object.h"

#include <stdbool.h>

#define GAME_WIDTH 640
#define GAME_HEIGHT 480

// 8x8 tiles
#define TILE_SIZE 8

#define TILEMAP_WIDTH GAME_WIDTH / TILE_SIZE
#define TILEMAP_HEIGHT GAME_HEIGHT / TILE_SIZE

// Button flags
enum {
	BT_BUTTON1 = 1, // Used for jumping in the original
	BT_BUTTON2 = 2, // Unused in the original, kept because it might be needed for something else
	BT_PAUSE = 4,
	BT_SKIPCUTSCENE = 8, // This is both Enter and Space in the original... it's inconsistent. Nobody will notice if we make it one button.
	// Password has its own button too, because it having no hotkey is annoying.
	BT_PASSWORD = 16,
	// Yes. Every TGF menu option is a "button" here.
	BT_NEWGAME = 32,
	BT_CONTROLS = 64,
	BT_QUIT = 128,
	BT_TOGGLEMUSIC = 256,
	BT_TOGGLESFX = 512,
	BT_HIDEMENU = 1024,
	BT_HOWTOUSE = 2048,
}; 

// The structure of the input gathered every frame
typedef struct input_s {
	// Directional input, set to very high values when not using a joystick
	s16 axis_x;
	s16 axis_y;
	u16 buttons;
} input_t; 

typedef enum bgtype_e {
	BG_SOLIDCOLOR,
	BG_GRADIENT, // TODO
	BG_TILE // TODO
} bgtype_t;
	
typedef struct scene_s {
	bgtype_t bg;
	color_t color1; // BG color for solid color, 
	color_t color2;
	geometry_t* geo;
	u8 numobjects;
	mapobject_t objects[];
} scene_t;


extern scene_t* scene;

extern input_t input;

extern bool quitting;

extern void LogMessage(char *msg, ...);

extern void* objtextures[MAX_OBJECTS][NUMANIMATIONS][MAX_FRAMES];
extern bool objtextureloaded[MAX_OBJECTS];

#endif
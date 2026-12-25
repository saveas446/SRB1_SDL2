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
	BT_BUTTON1 = 0x01, // Used for jumping in the original
	BT_BUTTON2 = 0x02, // Unused in the original, kept because it might be needed for something else
	BT_PAUSE = 0x04,
	BT_SKIPCUTSCENE = 0x08, // This is both Enter and Space in the original... it's inconsistent. Nobody will notice if we make it one button.
	// Password has its own button too, because it having no hotkey is annoying.
	BT_PASSWORD = 0x10,
	// Yes. Every TGF menu option is a "button" here.
	BT_NEWGAME = 0x20,
	BT_CONTROLS = 0x40,
	BT_QUIT = 0x80,
	BT_TOGGLEMUSIC = 0x100,
	BT_TOGGLESFX = 0x200,
	BT_HIDEMENU = 0x400,
	BT_HOWTOUSE = 0x800,
	// Enable/disable debug mode
	BT_DEBUG = 0x1000
}; 

// The structure of the input gathered every frame
typedef struct input_s {
	// Directional input, set to very high values when not using a joystick
	s16 axis_x;
	s16 axis_y;
	u16 buttons; // Are the buttons pressed?
} input_t; 

typedef enum bgtype_e {
	BG_SOLIDCOLOR,
	BG_GRADIENT, // TODO
	BG_TILE // TODO
} bgtype_t;
	
typedef enum boundary_e {
	BOUND_STOP = 0,
	BOUND_NEXTLEVEL,
	BOUND_DONTCARE
} boundary_t;
typedef struct scene_s {
	bgtype_t bg;
	color_t color1; // BG color for solid color, 
	color_t color2;
	geometry_t* geo;
	u8 numobjects;
	mapobject_t objects[];
} scene_t;

extern u8 bound_left;
extern u8 bound_right;
extern u8 bound_top;
extern u8 bound_bottom;

extern scene_t* scene;
extern input_t input;
extern bool quitting;
extern u16 framecounter;

extern bool nextlvl;

extern u16 plr_rings;
extern u16 plr_lives;

extern void LogMessage(char *msg, ...);

extern void* objtextures[NUMOBJECTS][NUMANIMATIONS][MAX_FRAMES];
extern bool objtextureloaded[NUMOBJECTS];

#endif
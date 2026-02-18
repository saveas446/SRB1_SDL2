#ifndef GEO_H
#define GEO_H

	#include "types.h"
	
	typedef enum groundtype_e {
		GEO_KBZGROUND,
		GEO_KBZGROUNDFLIP,
		GEO_KBZGRASS,
		GEO_KBZBREAKABLE,
		NUM_GROUNDTYPES
	} groundtype_t;
	
	typedef struct rect_s {
		groundtype_t type;
		u8 x;
		u8 y;
		u8 scalex;
		u8 scaley;
	} rect_t;

	typedef struct geometry_s {
		u8 numrects;
		rect_t rects[];
	} geometry_t;
	
	extern void* geotextures[NUM_GROUNDTYPES];
	
	extern void LoadGeo(geometry_t* geo);
	extern void DrawGeo(geometry_t* geo);
	
#endif
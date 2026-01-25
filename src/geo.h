#ifndef GEO_H
#define GEO_H

	#include "types.h"
	
	typedef enum groundtype_e {
		GEO_KBZGROUND,
		GEO_KBZGRASS,
		GEO_KBZBREAKABLE,
		NUM_GROUNDTYPES
	} groundtype_t;
	
	typedef struct rect_s {
		groundtype_t type;
		u8 xpos;
		u8 ypos;
		u8 scalex;
		u8 scaley;
	} rect_t;

	typedef struct geometry_s {
		u8 numrects;
		rect_t rects[];
	} geometry_t;
	
#endif
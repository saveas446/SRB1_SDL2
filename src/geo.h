#ifndef GEO_H
#define GEO_H

	#include "types.h"
	
	#define MAX_GEOS 50
	
	typedef enum groundtype_e {
		GEO_KBZGROUND,
		GEO_KBZGROUNDFLIP,
		GEO_KBZGRASS,
		GEO_KBZBREAKABLE,
		NUM_GROUNDTYPES
	} groundtype_t;
	
	typedef enum coltype_e {
		COL_SOLID = 0,
		COL_ONEWAY,
		COL_NONSOLID,
		NUM_COLLISIONTYPES
	} coltype_t;
	
	typedef struct rect_s {
		groundtype_t type;
		u8 x;
		u8 y;
		u8 scalex;
		u8 scaley;
		coltype_t coltype;
	} rect_t;

	typedef struct geometry_s {
		u8 numrects;
		rect_t rects[];
	} geometry_t;
	
	extern void* geotextures[NUM_GROUNDTYPES];
	extern bool geotextureloaded[NUM_GROUNDTYPES];
	extern char* geonames[NUM_GROUNDTYPES];
	
	extern u8 numgeos;
	extern rect_t geos[MAX_GEOS];
	
	//extern void LoadGeo(geometry_t* geo);
	extern void DrawGeo();
	
#endif
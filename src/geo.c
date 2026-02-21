#include "backend.h"
#ifndef SATURNRINGLIB
#include "debug.h"
#endif
#include "geo.h"

void* geotextures[NUM_GROUNDTYPES]; // Textures are marked as void pointers
bool geotextureloaded[NUM_GROUNDTYPES];

u8 numgeos;
rect_t geos[MAX_GEOS];

char* geonames[NUM_GROUNDTYPES] = {
	"KBZ001",
	"KBZ002",
	"KBZ003",
	"KBZ004"
};

void LoadGeo(geometry_t* geo) {
	
	numgeos = geo->numrects;
	groundtype_t recttype;
	for (int i = 0; i < geo->numrects; i++) {
		recttype = geo->rects[i].type;
		if (!geotextureloaded[recttype]) {
			geotextures[recttype] = Backend_LoadTexture(geonames[recttype]);
			geotextureloaded[recttype] = true;
		}
		
		// Copy geo data to the list of geos
		geos[i] = geo->rects[i];
	}
}

void DrawGeo() {
	groundtype_t recttype;
	u16 x;
	u16 y;
	point_t dimensions;
	
	for (int i = 0; i < numgeos; i++) {
		recttype = geos[i].type;
		x = geos[i].x * 8;
		y = geos[i].y * 8;
			
#ifndef SATURNRINGLIB
		// Flash if selected and changing objects in edit mode
		if (!editmode || !(currentmode == GEO_MODE && selection == i && enableblinking && !(framecounter & 16))) {
#endif
			dimensions = Backend_GetTextureDimensions(geotextures[recttype]);
				
			// Draw as many times as we need to for scalex and scaley
			for (int k = 0; k < geos[i].scaley; k++) {
				for (int j = 0; j < geos[i].scalex; j++) {
					Backend_DrawGeoTexture(geotextures[recttype], x + (j*dimensions.x), y + (k*dimensions.y));
				}
			}
#ifndef SATURNRINGLIB
		}
#endif
	}
}
#include "backend.h"
#include "geo.h"

void* geotextures[NUM_GROUNDTYPES]; // Textures are marked as void pointers
bool geotextureloaded[NUM_GROUNDTYPES];

char* geonames[NUM_GROUNDTYPES] = {
	"KBZ001",
	"KBZ002",
	"KBZ003",
	"KBZ004"
};

void LoadGeo(geometry_t* geo) {
	groundtype_t recttype;
	for (int i = 0; i < geo->numrects; i++) {
		recttype = geo->rects[i].type;
		if (!geotextureloaded[recttype]) {
			geotextures[recttype] = Backend_LoadTexture(geonames[recttype]);
			geotextureloaded[recttype] = true;
		}
	}
}

void DrawGeo(geometry_t* geo) {
	groundtype_t recttype;
	u16 x;
	u16 y;
	point_t dimensions;
	
	for (int i = 0; i < geo->numrects; i++) {
		recttype = geo->rects[i].type;
		x = geo->rects[i].x * 8;
		y = geo->rects[i].y * 8;
			
		dimensions = Backend_GetTextureDimensions(geotextures[recttype]);
			
 		// Draw as many times as we need to for scalex and scaley
		for (int k = 0; k < geo->rects[i].scaley; k++) {
			for (int j = 0; j < geo->rects[i].scalex; j++) {
				Backend_DrawGeoTexture(geotextures[recttype], x + (j*dimensions.x), y + (k*dimensions.y));
			}
		}
		
		//Backend_DrawGeoTexture(geotextures[recttype], x, y);
	}
}
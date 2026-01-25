#include "backend.h"
#include "geo.h"

void* geotextures[NUM_GROUNDTYPES]; // Textures are marked as void pointers
bool geotextureloaded[NUM_GROUNDTYPES];

char* geonames[NUM_GROUNDTYPES] = {
	"geo_kbzground",
	"geo_kbzgroundf",
	"geo_kbzgrass",
	"geo_kbzbreak"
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
	u32 width;
	u32 height;
	for (int i = 0; i < geo->numrects; i++) {
		recttype = geo->rects[i].type;
		x = geo->rects[i].x * 8;
		y = geo->rects[i].y * 8;
			
		Backend_GetTextureDimensions(geotextures[recttype], &width, &height);
			
		// Draw as many times as we need to for scalex and scaley
		for (int k = 0; k < geo->rects[i].scaley; k++) {
			for (int j = 0; j < geo->rects[i].scalex; j++) {
				Backend_DrawTexture(geotextures[recttype], x + (j*width), y + (k*height));
			}
		}
	}
}
#ifndef SATURNRINGLIB
#include "debug.h"
#include "main.h"
#include "objectfunc.h"

#include <string.h>
#include <stdio.h>

void EditMode() {		
	// Edit mode functionality (SDL only!!!)
	if (editmode) {
		// Export current scene as C array
		if (input.buttons & BT_PAUSE) {
			char exportbuf[100];
			
			// SDL2's file handling wasn't working
			FILE* export = fopen("out.c", "w");
			
			// General scene info 
			snprintf(exportbuf, 100, "scene_t scene = {\n// BACKGROUND\n\t%d,\n\t{%d, %d, %d},\n\t{%d, %d, %d},\n", scene->bg, scene->color1.red, scene->color1.green, scene->color1.blue, scene->color2.red, scene->color2.green, scene->color2.blue);
			fwrite(exportbuf, sizeof(char), strlen(exportbuf), export);
			

			snprintf(exportbuf, 100, "// GEOMETRY\n\t&scene_geo,\n// OBJECTS\n");
			fwrite(exportbuf, sizeof(char), strlen(exportbuf), export);

			// Object data
			snprintf(exportbuf, 100, "\t%d, // number of objects in scene\n\t{\n", numobjects);
			fwrite(exportbuf, sizeof(char), strlen(exportbuf), export);
			
			for (int i = 0; i < numobjects; i++) {
				
				// Make sure the last element has no comma
				if (i == numobjects - 1) 
					snprintf(exportbuf, 100, "\t{%d, %d, %d, 0, 0}\n", objects[i].type, objects[i].x >> 3, objects[i].y >> 3);
				else
					snprintf(exportbuf, 100, "\t{%d, %d, %d, 0, 0},\n", objects[i].type, objects[i].x >> 3, objects[i].y >> 3);
				
				fwrite(exportbuf, sizeof(char), strlen(exportbuf), export);
			}
			
			snprintf(exportbuf, 100, "\t}\n};\n");
			fwrite(exportbuf, sizeof(char), strlen(exportbuf), export);
			
			// Geo data
			snprintf(exportbuf, 100, "geometry_t scene_geo = {\n\t%d,\n\t{\n", numgeos);
			fwrite(exportbuf, sizeof(char), strlen(exportbuf), export);		

			for (int i = 0; i < numgeos; i++) {
				
				// Make sure the last element has no comma
				if (i == numgeos - 1) 
					snprintf(exportbuf, 100, "\t{%d, %d, %d, 0, 0}\n", geos[i].type, geos[i].x, geos[i].y, geos[i].scalex, geos[i].scaley, geos[i].coltype);
				else
					snprintf(exportbuf, 100, "\t{%d, %d, %d, 0, 0},\n", geos[i].type, geos[i].x, geos[i].y, geos[i].scalex, geos[i].scaley, geos[i].coltype);
				
				fwrite(exportbuf, sizeof(char), strlen(exportbuf), export);
			}		

			snprintf(exportbuf, 100, "\t}\n};\n");			
			fwrite(exportbuf, sizeof(char), strlen(exportbuf), export);
			
			fclose(export);
		}
	}
}
#else
void EditMode() {}	
#endif
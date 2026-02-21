#ifndef SATURNRINGLIB
#include "debug.h"
#include "main.h"
#include "objectfunc.h"

#include <string.h>
#include <stdio.h>

u8 currentmode = OBJECT_MODE;
u8 selection = 0;

u8 enableblinking = false;

const char* coltypes[NUM_COLLISIONTYPES] = {
	"COL_SOLID",
	"COL_ONEWAY",
	"COL_NONSOLID"
};

void ExportScene() {
			char exportbuf[100];
			LogMessage("Exporting level...\n");
			
			// SDL2's file handling wasn't working
			FILE* export = fopen("out.c", "w");
						
			// Geo data
			snprintf(exportbuf, 100, "geometry_t scene_geo = {\n\t%d,\n\t{\n", numgeos);
			fwrite(exportbuf, sizeof(char), strlen(exportbuf), export);		

			for (int i = 0; i < numgeos; i++) {
				// Just make sure we don't crash
				if (geos[i].coltype > NUM_COLLISIONTYPES - 1)
					geos[i].coltype = NUM_COLLISIONTYPES - 1;
					
				// Make sure the last element has no comma
				if (i == numgeos - 1) 
					snprintf(exportbuf, 100, "\t{%d, %d, %d, %d, %d, %s}\n", geos[i].type, geos[i].x, geos[i].y, geos[i].scalex, geos[i].scaley, coltypes[geos[i].coltype]);
				else
					snprintf(exportbuf, 100, "\t{%d, %d, %d, %d, %d, %s},\n", geos[i].type, geos[i].x, geos[i].y, geos[i].scalex, geos[i].scaley, coltypes[geos[i].coltype]);
				
				fwrite(exportbuf, sizeof(char), strlen(exportbuf), export);
			}		

			snprintf(exportbuf, 100, "\t}\n};\n");			
			fwrite(exportbuf, sizeof(char), strlen(exportbuf), export);
			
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
			
			fclose(export);
}

// Were left or right pressed last frame? (used to check if they have been pressed)
u8 leftpressed;
u8 rightpressed;
u8 downpressed;
u8 uppressed;
// So we don't switch modes every darn frame
u8 modepressed;

void EditMode() {	
	u8 movespeed;
	// Edit mode functionality (SDL only!!!)
	if (editmode) {
		// Export current scene as C array
		if (input.buttons & BT_PAUSE) {
			ExportScene();
		}
		
		// Switch modes
		if (input.buttons & BT_SKIPCUTSCENE && !modepressed) {
			if (currentmode == OBJECT_MODE) {
				currentmode = GEO_MODE;
				LogMessage("Changing to geo mode\n");
			} else {
				currentmode = OBJECT_MODE;
				LogMessage("Changing to object mode\n");
			}
		}
		
		// Change object/geo selected
		if (input.buttons & BT_TOGGLEMUSIC) {
			if (input.axis_x < 0 && !leftpressed)
				selection--;
			
			if (input.axis_x > 0 && !rightpressed)
				selection++;				
			// Blink only if changing objects
			enableblinking = true;
		// Change geo size
		} else if (input.buttons & BT_TOGGLESFX && currentmode == GEO_MODE) {
			if (input.axis_x < 0 && !leftpressed)
				geos[selection].scalex--;
			
			if (input.axis_x > 0 && !rightpressed)
				geos[selection].scalex++;		

			if (input.axis_y < 0 && !downpressed) 
				geos[selection].scaley++;	
			if (input.axis_y > 0 && !uppressed) 
				geos[selection].scaley--;			
		// Change geo collision type
		} else if (input.buttons & BT_CONTROLS && currentmode == GEO_MODE) {
			if (input.axis_x < 0 && !leftpressed && geos[selection].coltype > (COL_SOLID + 1))
				geos[selection].coltype--;
			
			if (input.axis_x > 0 && !rightpressed && geos[selection].coltype < (NUM_COLLISIONTYPES - 1))
				geos[selection].coltype++;			
		}
		else {
			enableblinking = false;
			
			// Objects go faster
			if (currentmode == OBJECT_MODE) {
				// Move objects around
				movespeed = 8;
				
				// Speed up
				if (input.buttons & BT_BUTTON1)
					movespeed = 16;
				
				// Precise
				if (input.buttons & BT_BUTTON2)
					movespeed = 1;
			}
			
			
			// Move based on axis inputs
			if (currentmode == OBJECT_MODE) {
				if (input.axis_x < 0)
					objects[selection].x -= movespeed;
				
				if (input.axis_x > 0)
					objects[selection].x += movespeed;		
				
				if (input.axis_y < 0) 
					objects[selection].y += movespeed;	
				if (input.axis_y > 0) 
					objects[selection].y -= movespeed;	
			} else {
				// Halve the move speed
				if (framecounter & 2) {
					if (input.axis_x < 0)
						geos[selection].x--;
					
					if (input.axis_x > 0)
						geos[selection].x++;		
					
					if (input.axis_y < 0) 
						geos[selection].y++;	
					if (input.axis_y > 0) 
						geos[selection].y--;	
				}				
			}
		}

 		if ((input.axis_x > 0 && !rightpressed) || (input.axis_x < 0 && !leftpressed)) {
			if (currentmode == OBJECT_MODE) {
				LogMessage("Object %d: type %d, X %d, Y %d\n", selection, objects[selection].type, objects[selection].x, objects[selection].y);	
			} else {
				LogMessage("Geo %d: type %d, X %d, Y %d, scalex %d, scaley %d, coltype %s\n", selection, geos[selection].type, geos[selection].x, geos[selection].y, geos[selection].scalex, geos[selection].scaley, coltypes[geos[selection].coltype]);	
			}
		}
			
		// Oh, boy...
		if (input.axis_x < 0)
			leftpressed = true;
		else
			leftpressed = false;
		
		if (input.axis_x > 0)
			rightpressed = true;
		else
			rightpressed = false;
		
		if (input.axis_y < 0)
			downpressed = true;
		else
			downpressed = false;
		
		if (input.axis_y > 0)
			uppressed = true;
		else
			uppressed = false;
		
		if (input.buttons & BT_SKIPCUTSCENE)
			modepressed = true;
		else
			modepressed = false;
		
	}
}
#else
void EditMode() {}	
#endif
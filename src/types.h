#ifndef TYPES_H
#define TYPES_H

	#include <stdbool.h>
	
	// Basic aliases for now
	typedef unsigned char u8;
	typedef signed char s8;
	typedef unsigned short u16;
	typedef signed short s16;
	typedef unsigned int u32;
	typedef signed int s32;
		
	// Generic color struct
	typedef struct color_s {
		u8 red;
		u8 green;
		u8 blue;
	} color_t;
	
	typedef struct point_s {
		s32 x;
		s32 y;
	} point_t;
	
#endif
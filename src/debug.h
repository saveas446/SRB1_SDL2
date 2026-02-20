#ifndef DEBUG_H
#define DEBUG_H
	#include "types.h"

	enum {
		OBJECT_MODE = 0,
		GEO_MODE
	};
	
	extern u8 currentmode;
	extern u8 selection;
	extern u8 enableblinking;
	
	extern void EditMode();
	
#endif
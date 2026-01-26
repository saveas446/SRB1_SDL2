#include "../src/backend.h"
#include "../src/main.h"

#include <stdbool.h>
	
void Backend_InitGraphics(u16 width, u16 height) {}

void Backend_SetTitle(char* title) {}

void Backend_LogString(char* str) {}

void Backend_RenderBackground(bgtype_t bgtype, color_t color1, color_t color2) {}

void* Backend_LoadObjTexture(char* texname, u8 animation, u8 frame) {}

void* Backend_LoadTexture(char* texname) {}

void Backend_DrawTexture(void* texture, u16 x, u16 y) {}

void Backend_GetTextureDimensions(void* texture, u32* width, u32* height) {}

void Backend_Update() {}

void Backend_Quit() {}
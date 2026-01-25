#ifndef BACKEND_H
#define BACKEND_H

#include "geo.h"
#include "main.h"
#include "types.h"

void Backend_InitGraphics(u16 width, u16 height);
void Backend_SetTitle(char* title);
void Backend_LogString(char* str);

// Load texture from file
void* Backend_LoadTexture(char* texname);
void* Backend_LoadObjTexture(char* texname, u8 animation, u8 frame);

// Rendering functions
void Backend_RenderBackground(bgtype_t bgtype, color_t color1, color_t color2);
void Backend_GetTextureDimensions(void* texture, u32* x, u32* y);
void Backend_DrawTexture(void* texture, u16 x, u16 y);
// Finish drawing
void Backend_Update();

void Backend_Quit();

#endif
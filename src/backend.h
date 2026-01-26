#ifndef BACKEND_H
#define BACKEND_H

#include "geo.h"
#include "main.h"
#include "types.h"

#ifdef __cplusplus
#define EXTERNC extern "C"
#else
#define EXTERNC
#endif

EXTERNC void Backend_InitGraphics(u16 width, u16 height);
EXTERNC void Backend_SetTitle(char* title);
EXTERNC void Backend_LogString(char* str);

// Load texture from file
EXTERNC void* Backend_LoadTexture(char* texname);
EXTERNC void* Backend_LoadObjTexture(char* texname, u8 animation, u8 frame);

// Rendering functions
EXTERNC void Backend_RenderBackground(bgtype_t bgtype, color_t color1, color_t color2);
EXTERNC void Backend_GetTextureDimensions(void* texture, u32* x, u32* y);
EXTERNC void Backend_DrawObjTexture(void* texture, u16 x, u16 y);
EXTERNC void Backend_DrawGeoTexture(void* texture, u16 x, u16 y);
// Finish drawing
EXTERNC void Backend_Update();

EXTERNC void Backend_Quit();

#endif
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

EXTERNC u16 Backend_Min(u16 num1, u16 num2);
EXTERNC u16 Backend_Max(u16 num1, u16 num2);
EXTERNC void* Backend_Malloc(u16 size);
EXTERNC void Backend_Free(void* mem);

// Load texture from file
EXTERNC void* Backend_LoadTexture(char* texname);
EXTERNC void* Backend_LoadObjTexture(char* texname, u8 animation, u8 frame);

// Rendering functions
EXTERNC void Backend_RenderBackground(bgtype_t bgtype, color_t color1, color_t color2);
EXTERNC point_t Backend_GetTextureDimensions(void* texture);
EXTERNC void Backend_DrawObjTexture(void* texture, u16 x, u16 y);
EXTERNC void Backend_DrawGeoTexture(void* texture, u16 x, u16 y);
EXTERNC void Backend_DrawTexture(void* texture, u16 x, u16 y);
// Finish drawing
EXTERNC void Backend_Update();

EXTERNC void Backend_Quit();

#endif
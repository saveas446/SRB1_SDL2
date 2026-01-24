#ifndef BACKEND_H
#define BACKEND_H

#include "types.h"

void Backend_InitGraphics(u16 width, u16 height);
void Backend_SetTitle(char* title);
void Backend_LogString(char* str);

// Load texture from file
void* Backend_LoadTexture(char* texname);

// Rendering functions
void Backend_BeginRender();
void Backend_DrawTexture(void* texture, u16 x, u16 y);
// Finish drawing
void Backend_Update();

void Backend_Quit();

#endif
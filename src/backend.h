#ifndef BACKEND_H
#define BACKEND_H

#include "types.h"

void Backend_InitGraphics(u16 width, u16 height);

void Backend_SetTitle(char* title);

void Backend_LogString(char* str);

// Rendering functions
void Backend_BeginRender();
void Backend_DrawImage(char* texname, u16 x, u16 y);
void Backend_Update();

void Backend_Quit();

#endif
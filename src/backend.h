#ifndef BACKEND_H
#define BACKEND_H

void Backend_InitGraphics(int width, int height);

void Backend_SetTitle(char* title);

// Rendering functions
void Backend_BeginRender();
void Backend_DrawImage(char* texname, int x, int y);
void Backend_Update();

void Backend_Quit();

#endif
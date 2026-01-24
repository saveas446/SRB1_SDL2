#ifndef BACKEND_H
#define BACKEND_H

void Backend_InitGraphics(int width, int height);

void Backend_SetTitle(char* title);

// Update every frame
void Backend_Update();

void Backend_Quit();

#endif
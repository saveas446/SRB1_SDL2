#include "../backend.h"
#include "../main.h"
#include "../types.h"

#include <stdbool.h>

#include <SDL2/SDL.h>

SDL_Window *window;
SDL_Renderer *renderer;
SDL_Surface *surface;
	
void Backend_InitGraphics(u16 width, u16 height) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't initialize SDL: %s", SDL_GetError());
        return;
    }

    if (SDL_CreateWindowAndRenderer(width, height, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't create window and renderer: %s", SDL_GetError());
        return;
    }	
}

void Backend_SetTitle(char* title) {
	SDL_SetWindowTitle(window, title);
}

void Backend_LogString(char* str) {
	SDL_Log(str);
}

void Backend_BeginRender() {
    SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0x00);
    SDL_RenderClear(renderer);
}

void* Backend_LoadTexture(char* texname) {
	SDL_Surface* srf;
	SDL_Texture* tex;
	char realname[20] = ""; // "Real" path of texture to load
	
	sprintf(realname, "img/%s.bmp", texname);
	srf = SDL_LoadBMP(realname);
	tex = SDL_CreateTextureFromSurface(renderer, srf);
	SDL_FreeSurface(srf); // We don't need the surface anymore, it's been converted to a texture
	return (void*)tex;
}

void Backend_DrawTexture(void* texture, u16 x, u16 y) {
	SDL_Texture* tex;
	SDL_Rect texrect = {}; // Rect used for rendering	
	
	// Convert to SDL_Texture
	tex = (SDL_Texture*)texture;
	
	// Init the rectangle's position
	texrect.x = x;
	texrect.y = y;
	
	// Init the rectangle's size
	SDL_QueryTexture(tex, NULL, NULL, &texrect.w, &texrect.h);
	SDL_RenderCopy(renderer, tex, NULL, &texrect);
}

void Backend_Update() {
    SDL_Event event;
	
    SDL_PollEvent(&event);
    if (event.type == SDL_QUIT) {
        Backend_Quit();
		return;
	}

    SDL_RenderPresent(renderer);
}

void Backend_Quit() {
	quitting = true;
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();			
}
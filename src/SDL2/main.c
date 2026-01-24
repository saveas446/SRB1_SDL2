#include "../backend.h"
#include "../main.h"
#include "../types.h"

#include <stdbool.h>

#include <SDL2/SDL.h>
#include <SDL_image.h>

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

void Backend_DrawImage(char* texname, u16 x, u16 y) {
	SDL_Texture* tex;
	char realname[20] = ""; // "Real" path of texture to load
	SDL_Rect texrect = {}; // Rect used for rendering
	
	sprintf(realname, "img/%s.png", texname);
	tex = IMG_LoadTexture(renderer, realname);
	
	if (!tex) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't load texture: %s, texture path: ", SDL_GetError(), realname);
		Backend_Quit();
        return;	
	}
	
	// Init the rectangle's position
	texrect.x = x;
	texrect.x = y;
	
	// Init the rectangle's size
	SDL_QueryTexture(tex, NULL, NULL, &texrect.w, &texrect.h);
	
	SDL_RenderCopy(renderer, tex, NULL, &texrect);
	SDL_DestroyTexture(tex);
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
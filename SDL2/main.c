#include "../src/backend.h"
#include "../src/main.h"

#include <stdbool.h>

#include <SDL2/SDL.h>

SDL_Window *window;
SDL_Renderer *renderer;
SDL_Surface *surface;

void Backend_DrawTexture(void* texture, u16 x, u16 y);
	
void Backend_InitGraphics(u16 width, u16 height) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't initialize SDL: %s", SDL_GetError());
        return;
    }

	window = SDL_CreateWindow("", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, 0);
	
    if (!window) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't create window: %s", SDL_GetError());
        return;
    }	
	
	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC);
	
    if (!renderer) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't create renderer: %s", SDL_GetError());
        return;
    }	
	
    /*if (SDL_CreateWindowAndRenderer(width, height, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't create window and renderer: %s", SDL_GetError());
        return;
    }*/	
}

void Backend_SetTitle(char* title) {
	SDL_SetWindowTitle(window, title);
}

void Backend_LogString(char* str) {
	SDL_Log(str);
}

u16 Backend_Min(u16 num1, u16 num2) {
	if (num1 < num2)
		return num1;
	else 
		return num2;
}

u16 Backend_Max(u16 num1, u16 num2) {
	if (num1 > num2)
		return num1;
	else 
		return num2;
}

void Backend_RenderBackground(bgtype_t bgtype, color_t color1, color_t color2) {
	if (bgtype == BG_SOLIDCOLOR) {
		SDL_SetRenderDrawColor(renderer, color1.red, color1.green, color1.blue, 0x00);
	} else {
		LogMessage("Unimplemented background type\n");
		SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0x00);
	}
    SDL_RenderClear(renderer);
}

void* Backend_LoadObjTexture(char* texname, u8 anim, u8 frame) {
	SDL_Surface* srf;
	SDL_Texture* tex;
	char realname[20] = ""; // "Real" path of texture to load
	
	
	if (anim == ANIM_NULL)
		sprintf(realname, "img/%s.bmp", texname);
	
	// This is not the best idea...
	if (anim == ANIM_0)
		sprintf(realname, "img/%s_0%dR.bmp", texname, frame);
	
	if (anim == ANIM_1)
		sprintf(realname, "img/%s_1%dR.bmp", texname, frame);
	
	if (anim == ANIM_2)
		sprintf(realname, "img/%s_2%dR.bmp", texname, frame);
	
	if (anim == ANIM_3)
		sprintf(realname, "img/%s_3%dR.bmp", texname, frame);
	
	if (anim == ANIM_4)
		sprintf(realname, "img/%s_4%dR.bmp", texname, frame);
	
	LogMessage("Loading object texture %s!\n", realname);
	
	srf = SDL_LoadBMP(realname);
	tex = SDL_CreateTextureFromSurface(renderer, srf);
	SDL_FreeSurface(srf); // We don't need the surface anymore, it's been converted to a texture
	return (void*)tex;
}

void* Backend_LoadTexture(char* texname) {
	SDL_Surface* srf;
	SDL_Texture* tex;
	char realname[20] = ""; // "Real" path of texture to load
	
	sprintf(realname, "img/%s.bmp", texname);
	
	LogMessage("Loading texture %s!\n", realname);
	
	srf = SDL_LoadBMP(realname);
	tex = SDL_CreateTextureFromSurface(renderer, srf);
	SDL_FreeSurface(srf); // We don't need the surface anymore, it's been converted to a texture
	return (void*)tex;
}

// It doesn't matter on SDL2
void Backend_DrawObjTexture(void* texture, u16 x, u16 y) {
	Backend_DrawTexture(texture, x, y);
}

void Backend_DrawGeoTexture(void* texture, u16 x, u16 y) {
	Backend_DrawTexture(texture, x, y);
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

point_t Backend_GetTextureDimensions(void* texture) {
	SDL_Texture* tex;
	point_t dimensions;
	
	// Convert to SDL_Texture
	tex = (SDL_Texture*)texture;
	
	// Get texture width and height
	SDL_QueryTexture(tex, NULL, NULL, &dimensions.x, &dimensions.y);	
	return dimensions;
}

void* Backend_Malloc(u16 size) {
	return malloc(size);
}

void Backend_Free(void* mem) {
	free(mem);
}

void Backend_Update() {
    SDL_Event event;
	const u8* key_states;
	
	input.buttons = 0;
	
	key_states = SDL_GetKeyboardState(NULL);
	
    SDL_PollEvent(&event);
	switch (event.type) {
		case SDL_QUIT:
        Backend_Quit();
		case SDL_KEYDOWN:
		break;
		case SDL_KEYUP:
		break;
	}

	// If no keys are pressed that affect these values, they should remain at 0
	input.axis_x = 0;
	input.axis_y = 0;
	
    if (key_states[SDL_SCANCODE_LEFT]) {
        input.axis_x = -32767;
    } 
	
    if (key_states[SDL_SCANCODE_RIGHT]) {
        input.axis_x = 32767;
    } 
	

    if (key_states[SDL_SCANCODE_UP]) {
        input.axis_y = 32767;
    }
	
    if (key_states[SDL_SCANCODE_DOWN]) {
        input.axis_y = -32767;
    }
	
	// TODO: Implement redefinable Button 1 and Button 2 like in TGF
	
	// Button 1
    if (key_states[SDL_SCANCODE_RETURN]) {
        input.buttons |= BT_BUTTON1;
    }
	
	// Button 2
    if (key_states[SDL_SCANCODE_LCTRL] || key_states[SDL_SCANCODE_RCTRL]) {
        input.buttons |= BT_BUTTON2;
    }
	
	// Skip cutscene / menu select
    if (key_states[SDL_SCANCODE_SPACE] || key_states[SDL_SCANCODE_RETURN]) {
        input.buttons |= BT_SKIPCUTSCENE;
    }
	
	// Pause
    if ((key_states[SDL_SCANCODE_LCTRL] || key_states[SDL_SCANCODE_RCTRL]) && key_states[SDL_SCANCODE_P]) {
        input.buttons |= BT_PAUSE;
    }


	// Controls
    if ((key_states[SDL_SCANCODE_LCTRL] || key_states[SDL_SCANCODE_RCTRL]) && key_states[SDL_SCANCODE_Y]) {
        input.buttons |= BT_CONTROLS;
    }
	
	// Toggle music
    if ((key_states[SDL_SCANCODE_LCTRL] || key_states[SDL_SCANCODE_RCTRL]) && key_states[SDL_SCANCODE_M]) {
        input.buttons |= BT_TOGGLEMUSIC;
    }

	// Toggle SFX
    if ((key_states[SDL_SCANCODE_LCTRL] || key_states[SDL_SCANCODE_RCTRL]) && key_states[SDL_SCANCODE_S]) {
        input.buttons |= BT_TOGGLESFX;
    }
	
	// Debug
    if (key_states[SDL_SCANCODE_TAB]) {
        input.buttons |= BT_DEBUG;
    }	

    SDL_RenderPresent(renderer);
}

void Backend_Quit() {
	quitting = true;
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();			
}
#include "../src/backend.h"
#include "../src/main.h"

#include <stdbool.h>

#include <srl.hpp>

using namespace SRL::Types;
using namespace SRL::Math::Types;
using namespace SRL::Input;

// Initialize gamepad on port 0
Digital port0(0);

void Backend_InitGraphics(u16 width, u16 height) {
    SRL::Core::Initialize(HighColor::Colors::Black);
    return;
}

void Backend_SetTitle(char* title) {
    return;
}

void Backend_LogString(char* str) {
    return;
}

void Backend_RenderBackground(bgtype_t bgtype, color_t color1, color_t color2) {
    if (bgtype == BG_SOLIDCOLOR) {
        SRL::VDP2::SetBackColor(HighColor(color1.red, color1.green, color1.blue)); 	
    } else {
        // unimplemented
        return;
    }
}

void* Backend_LoadObjTexture(char* texname, u8 animation, u8 frame) {
    // In SRL civilization, the void pointers point to texture indices
    s32* texindex; 
	char realname[20]; // "Real" path of texture to load
    SRL::Bitmap::TGA *tex;
	
	if (animation == ANIM_NULL) {
		snprintf(realname, 20, "%s.TGA", texname);
	} else {
		snprintf(realname, 20, "%s_I%dR.TGA", texname, frame);
	}

    // Load TGA from path
    tex = new SRL::Bitmap::TGA(realname);

    texindex = static_cast<s32*>(SRL::Memory::HighWorkRam::Malloc(sizeof(s32)));
    *texindex = SRL::VDP1::TryLoadTexture(tex);
    
    delete tex;

    return (void*)texindex;
}

void* Backend_LoadTexture(char* texname) {
    // In SRL civilization, the void pointers point to texture indices
    s32* texindex; 
	char realname[20]; // "Real" path of texture to load
    SRL::Bitmap::TGA *tex;
	
	snprintf(realname, 20, "%s.TGA", texname);

    // Load TGA from path
    tex = new SRL::Bitmap::TGA(realname);

    texindex = static_cast<s32*>(SRL::Memory::HighWorkRam::Malloc(sizeof(s32)));
    *texindex = SRL::VDP1::TryLoadTexture(tex);
    
    delete tex;

    return (void*)texindex;
}
 
// Just make it the same for now
void Backend_DrawObjTexture(void* texture, u16 x, u16 y) {
	Backend_DrawTexture(texture, x, y);
}

void Backend_DrawGeoTexture(void* texture, u16 x, u16 y) {
	Backend_DrawTexture(texture, x, y);
}

void Backend_DrawTexture(void* texture, u16 x, u16 y) {
    u32 xpos = (u32)x - (SRL::TV::Width);
    u32 ypos = (u32)y - (SRL::TV::Height);
    s32* tex = (s32*)texture;
    // Make sure it's not NULL
    if (tex) {
        Vector3D pos = Vector3D(Fxp::Convert(xpos >> 1), Fxp::Convert(ypos >> 1), 5000);
        SRL::Scene2D::DrawSprite(*tex, pos);
    }
    return;
}

// Maybe we should do something like this, upon examining SRL a bit further
// SRL::VDP1::Texture current = SRL::VDP1::Textures[*tex];
// *width = current::Width;
// *height = current::Height;
 
void Backend_GetTextureDimensions(void* texture, u32* width, u32* height) {
	s32* tex = (s32*)texture;
	
	width = static_cast<u32*>(SRL::Memory::HighWorkRam::Malloc(sizeof(u32)));
	height = static_cast<u32*>(SRL::Memory::HighWorkRam::Malloc(sizeof(u32)));
	
	*width = SRL::VDP1::Textures[*tex].Width;
	*height = SRL::VDP1::Textures[*tex].Height;
    return;
}

void Backend_Update() {
	
	input.axis_x = 0;
	input.axis_y = 0;
	
	// Check whether gamepad is connected to port 0
    if (port0.IsConnected())
    {
		if (port0.IsHeld(Digital::Button::Up))
		{
			input.axis_y = 32767;			
		}
		if (port0.IsHeld(Digital::Button::Down))
		{
			input.axis_y = -32767;			
		}
		if (port0.IsHeld(Digital::Button::Left))
		{
			input.axis_x = -32767;			
		}
		if (port0.IsHeld(Digital::Button::Right))
		{
			input.axis_x = 32767;			
		}
	}
			
    SRL::Core::Synchronize();
    return;
}

void Backend_Quit() {
    return;
}
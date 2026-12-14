#include "../src/backend.h"
#include "../src/main.h"
#include "../src/types.h"

#include <stdbool.h>

#include <srl.hpp>
#include <srl_log.hpp>

void Backend_DrawTexture(void* texture, u16 x, u16 y);

using namespace SRL::Types;
using namespace SRL::Math::Types;
using namespace SRL::Input;
using namespace SRL::Logger;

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
	SRL::Debug::Print(1, 1, str);
    return;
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
        SRL::VDP2::SetBackColor(HighColor(color1.red, color1.green, color1.blue)); 	
    } else {
        // unimplemented
        return;
    }
}

void* Backend_LoadObjTexture(char* texname, u8 anim, u8 frame) {
    // In SRL civilization, the void pointers point to texture indices
    s32* texindex; 
	char realname[20]; // "Real" path of texture to load
    SRL::Bitmap::TGA *tex;
	
	if (anim == ANIM_NULL)
		snprintf(realname, 20, "%s.TGA", texname);
		
	// This is not the best idea...
	if (anim == ANIM_0)
		snprintf(realname, 20, "%s_0%dR.TGA", texname, frame);
	
	if (anim == ANIM_1)
		snprintf(realname, 20, "%s_1%dR.TGA", texname, frame);
	
	if (anim == ANIM_2)
		snprintf(realname, 20, "%s_2%dR.TGA", texname, frame);
	
	if (anim == ANIM_3)
		snprintf(realname, 20, "%s_3%dR.TGA", texname, frame);
	
	if (anim == ANIM_4)
		snprintf(realname, 20, "%s_4%dR.TGA", texname, frame);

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

    texindex = static_cast<s32*>(SRL::Memory::Malloc(sizeof(s32)), SRL::Memory::HighWorkRam);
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
	point_t dimensions;
    s32* tex = (s32*)texture;
    // Make sure it's not NULL
    if (tex) {
        Vector3D pos = Vector3D(Fxp::Convert(xpos >> 1), Fxp::Convert(ypos >> 1), 5000);
		dimensions = Backend_GetTextureDimensions(texture);
		pos.X = pos.X + Fxp::Convert(dimensions.x >> 2);
		pos.Y = pos.Y + Fxp::Convert(dimensions.y >> 2);
		
        SRL::Scene2D::DrawSprite(*tex, pos);
    }
    return;
}
 
point_t Backend_GetTextureDimensions(void* texture) {
	s32* tex = (s32*)texture;
	point_t dimensions;
	SRL::VDP1::Texture current;
	char dimensionstr[20];
	
	current = SRL::VDP1::Textures[*tex];
	dimensions.x = current.Width << 1;
	dimensions.y = current.Height << 1;
	
	//snprintf(dimensionstr, 20, "x: %d, y: %d", dimensions.x, dimensions.y);
	//SRL::Debug::Print(1,1, dimensionstr);
	
    return dimensions;
}

void* Backend_Malloc(u16 size) {
	return SRL::Memory::Malloc(size, SRL::Memory::HighWorkRam);
}

void Backend_Free(void* mem) {
	SRL::Memory::Free(mem);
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
#include "backend.h"

#include <stdbool.h>

void SRB1_Main();
void SRB1_Loop();

bool quitting = false;

int SDL_main(int argc, char *argv[])
{
	SRB1_Main();
	SRB1_Loop();
    return 0;
}

void SRB1_Main() {
	Backend_InitGraphics(640, 480);
	Backend_SetTitle("SONIC THE HEDGEHOG ROBO-BLAST!");
}

void SRB1_Loop() {
	while (!quitting) {
		Backend_BeginRender();
		Backend_DrawImage("earless_idle0_r", 0, 0);
		Backend_Update();
	}
}
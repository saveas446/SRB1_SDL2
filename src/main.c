#include "backend.h"

#include "SDL.h"

void SRB1_Main();
void SRB1_Loop();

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
	while (1) {
		Backend_Update();
	}
}
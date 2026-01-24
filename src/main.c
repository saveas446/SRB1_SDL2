#include "backend.h"
#include "object.h"
#include "types.h"

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

void SRB1_Main();
void SRB1_Loop();

bool quitting = false;

scene_t testscene = {
	3,
	{
	{OBJ_EARLESS, 64, 64, 0, 0},
	{OBJ_CRAWLA, 256, 64, 0, 0},
	{OBJ_CRAWLA, 384, 384, 0, 0}
	}
};

int SDL_main(int argc, char *argv[])
{
	SRB1_Main();
	SRB1_Loop();
    return 0;
}

void SRB1_Main() {
	Backend_InitGraphics(640, 480);
	Backend_SetTitle("SONIC THE HEDGEHOG ROBO-BLAST!");
	LoadObjects(&testscene);
}

void SRB1_Loop() {
	while (!quitting) {
		Backend_BeginRender();
		Backend_DrawImage("earless_idle0_r", 0, 0);
		Backend_Update();
	}
}

void LogMessage(char *msg, ...)
{
	va_list args;
	va_start(args, msg);

	int len = vsnprintf(NULL, 0, msg, args);
	va_end(args);

	char* buffer = (char*)malloc(len + 1);

	va_start(args, msg);
	vsnprintf(buffer, len + 1, msg, args);
	va_end(args);

	Backend_LogString(buffer);
}
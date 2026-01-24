#ifndef MAIN_H
#define MAIN_H

#include "object.h"

#include <stdbool.h>

extern bool quitting;

extern void LogMessage(char *msg, ...);

extern void* textures[MAX_OBJECTS];
extern bool textureloaded[MAX_OBJECTS];

#endif
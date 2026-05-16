#ifndef FILE_IO_H
#define FILE_IO_H

#include "engine_types.h"

// Saves the state of all active balls to a specified text file
void save_balls(const char *filename, Ball *balls, int count);

// Loads ball data from a text file and returns the count of loaded balls
int load_balls(const char *filename, Ball *balls, int max_count);

#endif

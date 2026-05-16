#ifndef PHYSICS_H
#define PHYSICS_H

#include "engine_types.h"

// Updates ball position based on velocity, delta time, and table friction
void update_ball_physics(Ball *b, float dt);

// Detects and resolves collisions between a ball and the table walls
void check_wall_collision(Ball *b);

// Detects and resolves elastic collisions between two moving balls
void check_ball_collision(Ball *b1, Ball *b2);

#endif

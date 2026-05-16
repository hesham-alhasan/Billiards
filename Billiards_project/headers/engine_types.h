#ifndef ENGINE_TYPES_H
#define ENGINE_TYPES_H

// Structure representing a single billiard ball
typedef struct {
    int id;
    float x;
    float y;
    float vx;
    float vy;
    int is_active;
} Ball;

// Structure representing the billiard table environment
typedef struct {
    float width;
    float height;
    float friction;
} Table;

#endif

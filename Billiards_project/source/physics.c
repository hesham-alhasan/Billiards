#include <math.h>
#include "../headers/physics.h"

#define BALL_RADIUS 15.0f

extern Table pool_table;

// Update ball position and apply friction
void update_ball_physics(Ball *b, float dt) {
    b->x += b->vx * dt;
    b->y += b->vy * dt;

    // Calculate current speed
    float speed = sqrtf(b->vx * b->vx + b->vy * b->vy);
    
    if (speed > 0.0f) {
        // Slow down the ball over time based on table friction
        float drop = pool_table.friction * 40.0f * dt; 
        float new_speed = speed - drop;
        
        // Stop completely if speed is too low
        if (new_speed < 0.0f) new_speed = 0.0f;
        
        // Apply new speed to velocity vectors
        b->vx = (b->vx / speed) * new_speed;
        b->vy = (b->vy / speed) * new_speed;
    }

    // Check if the ball hit the table edges
    check_wall_collision(b);
}

// Bounce off the table walls
void check_wall_collision(Ball *b) {
    float left = BALL_RADIUS;
    float right = pool_table.width - BALL_RADIUS;
    float top = BALL_RADIUS;
    float bottom = pool_table.height - BALL_RADIUS;

    // Reverse velocity and reduce it slightly (0.9) to simulate energy loss
    if (b->x < left)   { b->x = left;   b->vx = -b->vx * 0.9f; }
    if (b->x > right)  { b->x = right;  b->vx = -b->vx * 0.9f; }
    if (b->y < top)    { b->y = top;    b->vy = -b->vy * 0.9f; }
    if (b->y > bottom) { b->y = bottom; b->vy = -b->vy * 0.9f; }
}

// Handle collisions between two balls
void check_ball_collision(Ball *b1, Ball *b2) {
    float dx = b2->x - b1->x;
    float dy = b2->y - b1->y;
    float distance = sqrtf(dx * dx + dy * dy);
    float min_dist = BALL_RADIUS * 2.0f;

    // Check if balls are overlapping
    if (distance < min_dist && distance > 0.0001f) {
        
        // 1. Push them apart so they don't stick together
        float overlap = min_dist - distance;
        float nx = dx / distance;
        float ny = dy / distance;

        b1->x -= (overlap * 0.5f) * nx;
        b1->y -= (overlap * 0.5f) * ny;
        b2->x += (overlap * 0.5f) * nx;
        b2->y += (overlap * 0.5f) * ny;

        // 2. Calculate bounce momentum
        float dvx = b1->vx - b2->vx;
        float dvy = b1->vy - b2->vy;
        float vel_along_normal = dvx * nx + dvy * ny;

        // Only bounce if they are actively moving towards each other
        if (vel_along_normal > 0) {
            float restitution = 0.98f; // High bounciness for billiard balls
            float p = vel_along_normal * (1.0f + restitution) / 2.0f;

            // Apply new velocities
            b1->vx -= p * nx;
            b1->vy -= p * ny;
            b2->vx += p * nx;
            b2->vy += p * ny;
        }
    }
}

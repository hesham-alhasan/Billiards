#include <stdio.h>
#include <math.h> 
#include "raylib.h"
#include "headers/engine_types.h"
#include "headers/physics.h"
#include "headers/file_io.h"

#define MAX_BALLS 16
#define DELTA_TIME 0.016f
#define POCKET_RADIUS 30.0f 
#define BALL_RADIUS 15.0f   

// Setup the main table (1200x675)
Table pool_table = {1200.0f, 675.0f, 0.98f}; 

// Define the 6 pocket locations
Vector2 pockets[6] = {
    {0.0f, 0.0f}, {600.0f, 0.0f}, {1200.0f, 0.0f},
    {0.0f, 675.0f}, {600.0f, 675.0f}, {1200.0f, 675.0f}
};

// Check if any ball is currently moving
int are_balls_moving(Ball *balls, int count) {
    for (int i = 0; i < count; i++) {
        if (balls[i].is_active == 1) {
            if (fabsf(balls[i].vx) > 0.0f || fabsf(balls[i].vy) > 0.0f) {
                return 1; 
            }
        }
    }
    return 0; 
}

// Get standard billiard colors
Color get_ball_color(int ball_id) {
    switch (ball_id) {
        case 0: return WHITE;      
        case 1: return YELLOW;     
        case 2: return BLUE;       
        case 3: return RED;        
        case 4: return PURPLE;     
        case 5: return ORANGE;     
        case 6: return GREEN;      
        case 7: return MAROON;     
        case 8: return BLACK;      
        case 9:  return YELLOW;    
        case 10: return BLUE;      
        case 11: return RED;       
        case 12: return PURPLE;    
        case 13: return ORANGE;    
        case 14: return GREEN;     
        case 15: return MAROON;    
        default: return LIGHTGRAY; 
    }
}

// Draw a single ball
void draw_single_ball(Ball *b) {
    if (b->is_active == 0) return;

    Color base_color = get_ball_color(b->id);
    DrawCircle((int)b->x, (int)b->y, BALL_RADIUS, base_color);

    if (b->id >= 9 && b->id <= 15) {
        DrawCircle((int)b->x, (int)b->y, BALL_RADIUS * 0.7f, WHITE);
        DrawCircle((int)b->x, (int)b->y, BALL_RADIUS * 0.3f, base_color);
    }
    
    if (b->id > 0) {
        Color text_color = (b->id == 8) ? WHITE : BLACK;
        char id_str[3];
        sprintf(id_str, "%d", b->id);
        
        int text_width = MeasureText(id_str, 12);
        DrawText(id_str, (int)b->x - (text_width / 2), (int)b->y - 6, 12, text_color);
    }
}

// Draw the cue stick
void draw_cue_stick(Ball *cue_ball, Vector2 mouse_pos) {
    if (cue_ball->is_active == 0) return;

    float dx = cue_ball->x - mouse_pos.x;
    float dy = cue_ball->y - mouse_pos.y;
    float angle = atan2f(dy, dx); 

    // Calculate how far the stick is pulled back for visual effect
    float pull_back_dist = sqrtf(dx * dx + dy * dy);
    if (pull_back_dist > 500.0f) pull_back_dist = 500.0f; // Limit visual pull back

    float stick_length = 400.0f; 
    float stick_offset_back = 20.0f + (pull_back_dist * 0.5f); // Stick moves back as you pull
    float stick_thickness = 8.0f;

    Vector2 stick_start = {
        cue_ball->x - (stick_offset_back * cosf(angle)),
        cue_ball->y - (stick_offset_back * sinf(angle))
    };
    
    Vector2 stick_end = {
        cue_ball->x - ((stick_offset_back + stick_length) * cosf(angle)),
        cue_ball->y - ((stick_offset_back + stick_length) * sinf(angle))
    };

    DrawLineEx(stick_start, stick_end, stick_thickness, BROWN);
}

// Check if balls fell into pockets
void check_pockets(Ball *balls, int count) {
    for (int i = 0; i < count; i++) {
        if (balls[i].is_active == 1) {
            for (int p = 0; p < 6; p++) {
                float dx = balls[i].x - pockets[p].x;
                float dy = balls[i].y - pockets[p].y;
                float distance = sqrtf(dx * dx + dy * dy);

                if (distance < POCKET_RADIUS) {
                    // Respawn cue ball
                    if (balls[i].id == 0) {
                        balls[i].x = 300.0f;
                        balls[i].y = 337.5f;
                        balls[i].vx = 0.0f;
                        balls[i].vy = 0.0f;
                    } else {
                        // Deactivate other balls
                        balls[i].is_active = 0; 
                        balls[i].vx = 0.0f;
                        balls[i].vy = 0.0f;
                        balls[i].x = -100.0f;   
                        balls[i].y = -100.0f;
                    }
                }
            }
        }
    }
}

int main() {
    Ball balls[MAX_BALLS];

    int num_balls = load_balls("initial_state.txt", balls, MAX_BALLS);
    if (num_balls == 0) {
        printf("Error: No balls loaded.\n");
        return 1; 
    }

    InitWindow((int)pool_table.width, (int)pool_table.height, "Billiards Engine");
    SetTargetFPS(60); 

    int cue_ball_index = 0;

    // Main game loop
    while (!WindowShouldClose()) {
        
        // --- INPUT LOGIC ---
        if (!are_balls_moving(balls, num_balls)) {
            
            Vector2 mouse_pos = GetMousePosition();
            float dx_cue = balls[cue_ball_index].x - mouse_pos.x;
            float dy_cue = balls[cue_ball_index].y - mouse_pos.y;

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && balls[cue_ball_index].is_active == 1) { 
                
                float angle = atan2f(dy_cue, dx_cue); 
                float pull_back_dist = sqrtf(dx_cue * dx_cue + dy_cue * dy_cue);
                
                float power = pull_back_dist * 3.0f; 
                if (power > 1500.0f) power = 1500.0f; 
                
                balls[cue_ball_index].vx = power * cosf(angle);
                balls[cue_ball_index].vy = power * sinf(angle);
            }
        } 
        else {
            // --- PHYSICS LOGIC ---
            int sub_steps = 8; 
            float sub_dt = DELTA_TIME / sub_steps;

            for (int step = 0; step < sub_steps; step++) {
                for (int i = 0; i < num_balls; i++) {
                    if (balls[i].is_active == 1) {
                        update_ball_physics(&balls[i], sub_dt);
                    }
                }

                for (int i = 0; i < num_balls; i++) {
                    for (int j = i + 1; j < num_balls; j++) {
                        if (balls[i].is_active == 1 && balls[j].is_active == 1) {
                            check_ball_collision(&balls[i], &balls[j]);
                        }
                    }
                }
            }
            check_pockets(balls, num_balls);
        }

        // --- DRAWING ---
        BeginDrawing();
        ClearBackground(DARKGREEN); 

        for (int p = 0; p < 6; p++) {
            DrawCircle((int)pockets[p].x, (int)pockets[p].y, POCKET_RADIUS, BLACK);
        }

        for (int i = 0; i < num_balls; i++) {
            if (balls[i].is_active == 1) {
                draw_single_ball(&balls[i]);
            }
        }

        if (!are_balls_moving(balls, num_balls) && balls[cue_ball_index].is_active == 1) {
            Vector2 mouse_pos = GetMousePosition();
            draw_cue_stick(&balls[cue_ball_index], mouse_pos);

            // ----------------------------------------------------
            // NEW: DYNAMIC AIM LINE & POWER PERCENTAGE UI
            // ----------------------------------------------------
            float dx = balls[cue_ball_index].x - mouse_pos.x;
            float dy = balls[cue_ball_index].y - mouse_pos.y;
            float angle = atan2f(dy, dx);
            float pull_back_dist = sqrtf(dx * dx + dy * dy);
            
            // Calculate power percentage (0% to 100%)
            float power_val = pull_back_dist * 3.0f;
            if (power_val > 1500.0f) power_val = 1500.0f;
            int power_percent = (int)((power_val / 1500.0f) * 100);

            // Change aim line color based on power
            Color aim_color = GREEN;
            if (power_percent > 40) aim_color = YELLOW;
            if (power_percent > 75) aim_color = RED;

            // The aim line grows slightly with power
            float line_length = 50.0f + (power_percent * 1.5f); 
            
            Vector2 line_end = {
                balls[cue_ball_index].x + line_length * cosf(angle),
                balls[cue_ball_index].y + line_length * sinf(angle)
            };
            
            // Draw aim line
            DrawLineEx((Vector2){balls[cue_ball_index].x, balls[cue_ball_index].y}, line_end, 3.0f, aim_color);
            
            // Draw text near the mouse showing the power %
            DrawText(TextFormat("Power: %d%%", power_percent), (int)mouse_pos.x + 15, (int)mouse_pos.y + 15, 20, aim_color);
        }

        EndDrawing();
    }

    CloseWindow();
    save_balls("final_state.txt", balls, num_balls);

    return 0;
}

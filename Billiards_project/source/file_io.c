#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include "../headers/file_io.h"

// Saves ball data to a text file
void save_balls(const char *filename, Ball *balls, int count){
    // Opens the file for writing ("w" mode overwrites existing data)
    FILE *file = fopen(filename, "w");
    
    // Checks if the file was successfully opened
    if (file == NULL) {
        printf("Error: Could not open file %s for writing!\n", filename);
        return;
    }
    
    // Writes a header row to label the data columns
    fprintf(file, "# ID\tX_Pos\tY_Pos\tVX\tVY\n");
    
    // Iterates through the array and saves the data of each ball
    for (int i = 0; i < count; i++) {
        // Formats and writes the properties separated by tabs (\t)
        fprintf(file, "%d\t%.2f\t%.2f\t%.2f\t%.2f\n",
        balls[i].id,
        balls[i].x,
        balls[i].y,
        balls[i].vx,
        balls[i].vy);
    }
    
    // Closes the file to apply changes and free resources
    fclose(file);
    printf("Success: Saved state to %s\n", filename);
}

// Loads ball data from a saved text file
int load_balls(const char *filename, Ball *balls, int max_count) {
    // Opens the file for reading ("r" mode)
    FILE *file = fopen(filename, "r"); 
    
    // Checks if the file exists and is readable
    if (file == NULL) {
        printf("Error: Could not open file %s for reading!\n", filename);
        return 0; // Returns 0 indicating no balls were loaded
    }

    char buffer[256];
    // Skips the first line (the header row)
    if (fgets(buffer, sizeof(buffer), file) == NULL) {
        fclose(file);
        return 0; // Indicates the file is empty
    }

    int count = 0;
    
    // Reads data line by line until the end of the file or max_count is reached
    while (count < max_count && fscanf(file, "%d\t%f\t%f\t%f\t%f",
           &balls[count].id,
           &balls[count].x,
           &balls[count].y,
           &balls[count].vx,
           &balls[count].vy) == 5) {
        
        // Sets the loaded ball's status to active
        balls[count].is_active = 1; 
        
        // Increments the counter for the next ball
        count++;
    }

    // Closes the file
    fclose(file);
    printf("Success: Loaded %d balls from %s\n", count, filename);
    
    // Returns the total number of successfully loaded balls
    return count; 
}

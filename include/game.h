/*
** EPITECH PROJECT, 2026
** geu_deux_là_vy
** File description:
** game
*/

#include <SFML/Graphics.h>

#ifndef INCLUDED_GAME_H
    #define INCLUDED_GAME_H

    #define GRID_WIDTH 120
    #define GRID_HEIGHT 80
    #define CELL_SIZE 12
    #define STEP_TIME 0.10f

typedef unsigned char cell_t;

typedef struct {
    cell_t current[GRID_HEIGHT][GRID_WIDTH];
    cell_t next[GRID_HEIGHT][GRID_WIDTH];
    sfBool paused;
    sfBool isDragging;
    cell_t dragValue;
} game_state_t;

static const int NEIGHBOR_OFFSETS[8][2] = {
    {-1, -1}, {-1, 0}, {-1, 1},
    { 0, -1}, { 0, 1},
    { 1, -1}, { 1, 0}, { 1, 1}
};

int hello_neighbors(cell_t grid[GRID_HEIGHT][GRID_WIDTH], int x, int y);
cell_t next_cell_state(cell_t alive, int neighbors);
void toggle_cell_pixel(game_state_t *state, int px, int py);
void setup_sfml(sfRenderWindow **window, sfRectangleShape **shape,
    sfClock **clock);
void update_grid(game_state_t *state);
void reset_grid(cell_t grid[GRID_HEIGHT][GRID_WIDTH], sfBool randomFill);

#endif

/*
** EPITECH PROJECT, 2026
** geu_deux_là_vy
** File description:
** modif
*/

#include <SFML/Graphics.h>
#include <SFML/Window.h>
#include <SFML/System.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/game.h"

void update_grid(game_state_t *state)
{
    int n = 0;

    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            n = hello_neighbors(state->current, x, y);
            state->next[y][x] = next_cell_state(state->current[y][x], n);
        }
    }
    memcpy(state->current, state->next, sizeof(state->current));
}

void reset_grid(cell_t grid[GRID_HEIGHT][GRID_WIDTH], sfBool randomFill)
{
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            grid[y][x] = randomFill ? (rand() % 5 == 0) : 0;
        }
    }
}

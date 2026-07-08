/*
** EPITECH PROJECT, 2026
** geu_deux_là_vy
** File description:
** next_map
*/

#include <SFML/Graphics.h>
#include <SFML/Window.h>
#include <SFML/System.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/game.h"

int hello_neighbors(cell_t grid[GRID_HEIGHT][GRID_WIDTH], int x, int y)
{
    int count = 0;
    int nx = 0;
    int ny = 0;

    for (int i = 0; i < 8; i++) {
        nx = (x + NEIGHBOR_OFFSETS[i][0] + GRID_WIDTH) % GRID_WIDTH;
        ny = (y + NEIGHBOR_OFFSETS[i][1] + GRID_HEIGHT) % GRID_HEIGHT;
        count += grid[ny][nx];
    }
    return count;
}

cell_t next_cell_state(cell_t alive, int neighbors)
{
    if (alive)
        return (neighbors == 2 || neighbors == 3) ? 1 : 0;
    return (neighbors == 3) ? 1 : 0;
}

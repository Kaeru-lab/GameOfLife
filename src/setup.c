/*
** EPITECH PROJECT, 2026
** geu_deux_là_vy
** File description:
** setup
*/

#include <SFML/Graphics.h>
#include <SFML/Window.h>
#include <SFML/System.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/game.h"

void toggle_cell_pixel(game_state_t *state, int px, int py)
{
    int cx = px / CELL_SIZE;
    int cy = py / CELL_SIZE;

    if (cx < 0 || cx >= GRID_WIDTH || cy < 0 || cy >= GRID_HEIGHT)
        return;
    state->dragValue = !state->current[cy][cx];
    state->current[cy][cx] = state->dragValue;
    state->isDragging = sfTrue;
}

void setup_sfml(sfRenderWindow **window, sfRectangleShape **shape,
    sfClock **clock)
{
    sfVideoMode mode = {GRID_WIDTH * CELL_SIZE, GRID_HEIGHT * CELL_SIZE, 32};

    *window = sfRenderWindow_create(mode, "Geux deux la vy",
        sfClose | sfTitlebar, NULL);
    sfRenderWindow_setFramerateLimit(*window, 60);
    *shape = sfRectangleShape_create();
    sfRectangleShape_setSize(*shape, (sfVector2f){CELL_SIZE - 1,
            CELL_SIZE - 1});
    *clock = sfClock_create();
}

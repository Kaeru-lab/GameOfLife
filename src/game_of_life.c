/*
** EPITECH PROJECT, 2026
** geu_deux_là_vy
** File description:
** game_of_life
*/

/*
 * Jeu de la Vie (Conway's Game of Life) — CSFML
 *------------------------------------------------
 * Commandes :
 *   ESPACE       : pause / reprise
 *   Clic gauche  : inverse l'état de la cellule (vivante <-> morte)
 *   C            : efface la grille
 *   R            : remplit la grille aléatoirement
 *   Échap        : quitter
 *
 * Compilation : voir Makefile
 */

#include <SFML/Graphics.h>
#include <SFML/Window.h>
#include <SFML/System.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../include/game.h"

void handle_event(game_state_t *state, sfRenderWindow *window, sfEvent event)
{
    if (event.type == sfEvtClosed)
        sfRenderWindow_close(window);
    if (event.type == sfEvtKeyPressed) {
        if (event.key.code == sfKeyEscape)
            sfRenderWindow_close(window);
        if (event.key.code == sfKeySpace)
            state->paused = !state->paused;
        if (event.key.code == sfKeyC)
            reset_grid(state->current, sfFalse);
        if (event.key.code == sfKeyR)
            reset_grid(state->current, sfTrue);
    }
    if (event.type == sfEvtMouseButtonPressed) {
        if (event.mouseButton.button == sfMouseLeft)
            toggle_cell_pixel(state, event.mouseButton.x, event.mouseButton.y);
    }
    if (event.type == sfEvtMouseButtonReleased)
        state->isDragging = sfFalse;
}

void apply_drag(game_state_t *state, sfRenderWindow *window)
{
    sfVector2i pos;

    if (!state->isDragging)
        return;
    pos = sfMouse_getPositionRenderWindow(window);
    if (pos.x < 0 || pos.x >= GRID_WIDTH * CELL_SIZE ||
        pos.y < 0 || pos.y >= GRID_HEIGHT * CELL_SIZE)
        return;
    state->current[pos.y / CELL_SIZE][pos.x / CELL_SIZE] = state->dragValue;
}

void render_game(sfRenderWindow *window, game_state_t *state,
    sfRectangleShape *shape)
{
    sfColor color;

    sfRenderWindow_clear(window, sfColor_fromRGB(15, 15, 18));
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            color = state->current[y][x]
                ? sfColor_fromRGB(80, 220, 120) : sfColor_fromRGB(30, 30, 35);
            sfRectangleShape_setPosition(shape, (sfVector2f){x * CELL_SIZE,
                    y * CELL_SIZE});
            sfRectangleShape_setFillColor(shape, color);
            sfRenderWindow_drawRectangleShape(window, shape, NULL);
        }
    }
    sfRenderWindow_display(window);
}

void if_function(game_state_t *state, sfClock *clock)
{
    if (!state->paused && sfClock_getElapsedTime(clock).microseconds >=
        (sfInt64)(STEP_TIME * 1000000)) {
        update_grid(state);
        sfClock_restart(clock);
    }
}

int main(void)
{
    game_state_t state = {0};
    sfRenderWindow *window;
    sfRectangleShape *shape;
    sfClock *clock;
    sfEvent event;

    srand((unsigned int)time(NULL));
    setup_sfml(&window, &shape, &clock);
    while (sfRenderWindow_isOpen(window)) {
        while (sfRenderWindow_pollEvent(window, &event))
            handle_event(&state, window, event);
        apply_drag(&state, window);
        if_function(&state, clock);
        render_game(window, &state, shape);
    }
    sfClock_destroy(clock);
    sfRectangleShape_destroy(shape);
    sfRenderWindow_destroy(window);
    return EXIT_SUCCESS;
}

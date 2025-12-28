#include "tinyexpr.h"

#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define WIDTH  900
#define HEIGHT 600

#define GREY_COLOR 0x303030
#define WHITE_COLOR 0xFFFFFF
#define BLACK_COLOR 0x000000

typedef struct {
    double xmin, xmax;
    double ymin, ymax;
} Viewport;

void world_to_screen(double x, double y, int *sx, int *sy, Viewport v) {
    *sx = (int)((x - v.xmin) / (v.xmax - v.xmin) * WIDTH);
    *sy = (int)(HEIGHT - (y - v.ymin) / (v.ymax - v.ymin) * HEIGHT);
}

void draw_axes(SDL_Surface *surface, Viewport v) {
    int sx, sy;

    if (v.ymin <= 0 && v.ymax >= 0) {
        world_to_screen(v.xmin, 0, &sx, &sy, v);
        SDL_Rect xaxis = {0, sy, WIDTH, 1};
        SDL_FillRect(surface, &xaxis, GREY_COLOR);
    }

    if (v.xmin <= 0 && v.xmax >= 0) {
        world_to_screen(0, v.ymin, &sx, &sy, v);
        SDL_Rect yaxis = {sx, 0, 1, HEIGHT};
        SDL_FillRect(surface, &yaxis, GREY_COLOR);
    }
}

void draw_expr(SDL_Surface *surface, char *expr, Viewport v, double step) {
    double x;

    te_variable vars[] = {
        {"x", &x, TE_VARIABLE, NULL}
    };

    int err;
    te_expr *expression = te_compile(expr, vars, 1, &err);

    if (!expression) {
        fprintf(stderr, "Expression error at %d\n", err);
        exit(1);
    }

    for (x = v.xmin; x <= v.xmax; x += step) {
        double y = te_eval(expression);

        if (y < v.ymin || y > v.ymax)
            continue;

        int sx, sy;
        world_to_screen(x, y, &sx, &sy, v);

        SDL_Rect pixel = {sx, sy, 2, 2};
        SDL_FillRect(surface, &pixel, WHITE_COLOR);
    }

    te_free(expression);
}

int main(int argc, char **argv) {
    if (argc != 7) {
        printf("Usage: %s xmin xmax ymin ymax \"expr\" step\n", argv[0]);
        return 1;
    }

    Viewport v = {
        .xmin = atof(argv[1]),
        .xmax = atof(argv[2]),
        .ymin = atof(argv[3]),
        .ymax = atof(argv[4])
    };

    char *expr = argv[5];
    double step = atof(argv[6]);

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "CFunction Plotter",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WIDTH,
        HEIGHT,
        SDL_WINDOW_SHOWN
    );

    if (!window) {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Surface *surface = SDL_GetWindowSurface(window);

    SDL_Rect background = (SDL_Rect) {0, 0, WIDTH, HEIGHT}; 
    const Uint32 bgcolor = 0x000000; 
    SDL_FillRect(surface, &background, bgcolor);

    draw_axes(surface, v);
    draw_expr(surface, expr, v, step);

    SDL_UpdateWindowSurface(window);

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = false;

            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_q)
                running = false;
        }
        SDL_Delay(10);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}


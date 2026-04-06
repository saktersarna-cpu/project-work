#include <SDL2/SDL.h>
#include <math.h>

void drawFilledCircle(SDL_Renderer *renderer, int centerX, int centerY, int radius)
{
    for (int w = 0; w < radius * 2; w++)
    {
        for (int h = 0; h < radius * 2; h++)
        {
            int dx = radius - w;
            int dy = radius - h;

            if ((dx * dx + dy * dy) <= (radius * radius))
            {
                SDL_RenderDrawPoint(renderer, centerX + dx, centerY + dy);
            }
        }
    }
}

int main(int argc, char *argv[])
{
    SDL_Init(SDL_INIT_VIDEO);

    int width = 800, height = 600;

    SDL_Window *window = SDL_CreateWindow(
        "Growing Circle",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width, height,
        SDL_WINDOW_SHOWN);

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    int centerX = width / 2;
    int centerY = height / 2;

    int radius = 10;
    int initialRadius = 10;

    int running = 1;
    SDL_Event event;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = 0;
        }

        // Background colour (Black)
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Circle colour (Blue)
        SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);

        drawFilledCircle(renderer, centerX, centerY, radius);

        SDL_RenderPresent(renderer);

        radius += 2;

        // Collision with window edge
        if (radius >= centerX || radius >= centerY)
        {
            radius = initialRadius;
        }

        SDL_Delay(30);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

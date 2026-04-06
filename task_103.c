#include <SDL2/SDL.h>
#include <math.h>

void drawCircle(SDL_Renderer *renderer, int cx, int cy, int r)
{
    for (int w = 0; w < r * 2; w++)
    {
        for (int h = 0; h < r * 2; h++)
        {
            int dx = r - w;
            int dy = r - h;

            if ((dx * dx + dy * dy) <= r * r)
            {
                SDL_RenderDrawPoint(renderer, cx + dx, cy + dy);
            }
        }
    }
}

int checkCollision(int x1, int y1, int x2, int y2, int r1, int r2)
{
    int dx = x1 - x2;
    int dy = y1 - y2;

    double distance = sqrt(dx * dx + dy * dy);

    if (distance <= (r1 + r2))
        return 1;
    else
        return 0;
}

int main(int argc, char *argv[])
{
    SDL_Init(SDL_INIT_VIDEO);

    int width = 800, height = 600;

    SDL_Window *window = SDL_CreateWindow(
        "Circle Collision",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width, height,
        SDL_WINDOW_SHOWN);

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    int r1 = 40;
    int r2 = 40;

    int x1 = 0;
    int y1 = height / 2;

    int x2 = width / 2;
    int y2 = 0;

    int running = 1;
    SDL_Event event;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = 0;

            if (event.type == SDL_KEYDOWN)
            {
                switch (event.key.keysym.sym)
                {
                case SDLK_UP:
                    y2 -= 10;
                    break;

                case SDLK_DOWN:
                    y2 += 10;
                    break;

                case SDLK_LEFT:
                    x2 -= 10;
                    break;

                case SDLK_RIGHT:
                    x2 += 10;
                    break;
                }
            }
        }

        x1 += 3;

        if (x1 > width)
            x1 = 0;

        int collision = checkCollision(x1, y1, x2, y2, r1, r2);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        if (collision)
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        else
            SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);

        drawCircle(renderer, x1, y1, r1);

        SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
        drawCircle(renderer, x2, y2, r2);

        SDL_RenderPresent(renderer);

        SDL_Delay(20);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

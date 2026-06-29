#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdio.h>

const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 540;
const int GAME_HEIGHT = 480;
const int GRID_SIZE = 20;

typedef enum { DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT } Direction;
typedef struct { int x, y; } Point;

SDL_Rect restart_button = { 220, 320, 200, 45 };


Point snake[200];
int snake_length;
Direction dir;
Point food;
Point bonus_food;
bool bonus_active;
Uint32 bonus_timer;
int score;
bool game_over = false;
int food_counter = 0;


void reset_game() {
    snake_length = 4;
    for (int i = 0; i < snake_length; i++) {
        snake[i].x = 320 - (i * GRID_SIZE);
        snake[i].y = 240;
    }
    dir = DIR_RIGHT;
    score = 0;
    food_counter = 0;
    game_over = false;
    food.x = (rand() % (SCREEN_WIDTH / GRID_SIZE)) * GRID_SIZE;
    food.y = (rand() % (GAME_HEIGHT / GRID_SIZE)) * GRID_SIZE;
    bonus_active = false;
}


unsigned char font_data[40][8] = {
    {0x3E,0x66,0x6E,0x76,0x76,0x66,0x3E,0x00}, // 0
    {0x18,0x38,0x18,0x18,0x18,0x18,0x3C,0x00}, // 1
    {0x3E,0x66,0x06,0x0C,0x18,0x30,0x7E,0x00}, // 2
    {0x3E,0x66,0x06,0x1E,0x06,0x66,0x3E,0x00}, // 3
    {0x0C,0x1C,0x3C,0x6C,0x7E,0x0C,0x0C,0x00}, // 4
    {0x7E,0x60,0x7C,0x06,0x06,0x66,0x3E,0x00}, // 5
    {0x1C,0x30,0x60,0x7C,0x66,0x66,0x3E,0x00}, // 6
    {0x7E,0x66,0x06,0x0C,0x18,0x18,0x18,0x00}, // 7
    {0x3E,0x66,0x66,0x3E,0x66,0x66,0x3E,0x00}, // 8
    {0x3E,0x66,0x66,0x3E,0x06,0x0C,0x38,0x00}, // 9
    {0x3E,0x66,0x66,0x7E,0x66,0x66,0x66,0x00}, // A
    {0x7C,0x66,0x66,0x7C,0x66,0x66,0x7C,0x00}, // B
    {0x3E,0x66,0x60,0x60,0x60,0x66,0x3E,0x00}, // C
    {0x3E,0x66,0x66,0x66,0x66,0x66,0x3E,0x00}, // O
    {0x7C,0x66,0x66,0x7C,0x60,0x60,0x60,0x00}, // P
    {0x7C,0x66,0x66,0x7C,0x6C,0x66,0x66,0x00}, // R
    {0x7E,0x18,0x18,0x18,0x18,0x18,0x18,0x00}, // T
    {0x66,0x66,0x66,0x66,0x66,0x66,0x3E,0x00}, // U
    {0x66,0x66,0x66,0x66,0x66,0x3C,0x18,0x00}, // V
    {0x7E,0x60,0x60,0x7C,0x60,0x60,0x7E,0x00}, // E
    {0x3C,0x66,0x60,0x3C,0x06,0x66,0x3C,0x00}, // S
    {0x66,0x66,0x66,0x7E,0x66,0x66,0x66,0x00}, // H
    {0x66,0x7F,0x7F,0x6B,0x63,0x63,0x63,0x00}, // M
    {0x66,0x6E,0x76,0x72,0x6A,0x66,0x66,0x00}, // N
    {0x3E,0x0C,0x0C,0x0C,0x0C,0x0C,0x3E,0x00}, // I
    {0x3C,0x66,0x60,0x6E,0x66,0x66,0x3C,0x00}, // G
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    {0x60,0x60,0x60,0x60,0x60,0x60,0x7E,0x00}  // L
};

void draw_text(SDL_Renderer* renderer, const char* text, int x, int y, int pixel_size) {
    int current_x = x;
    for (int i = 0; text[i] != '\0'; i++) {
        int idx = -1;
        char c = text[i];
        if (c >= '0' && c <= '9') idx = c - '0';
        else if (c == 'A' || c == 'a') idx = 10;
        else if (c == 'B' || c == 'b') idx = 11;
        else if (c == 'C' || c == 'c') idx = 12;
        else if (c == 'O' || c == 'o') idx = 13;
        else if (c == 'P' || c == 'p') idx = 14;
        else if (c == 'R' || c == 'r') idx = 15;
        else if (c == 'T' || c == 't') idx = 16;
        else if (c == 'U' || c == 'u') idx = 17;
        else if (c == 'V' || c == 'v') idx = 18;
        else if (c == 'E' || c == 'e') idx = 19;
        else if (c == 'S' || c == 's') idx = 20;
        else if (c == 'H' || c == 'h') idx = 21;
        else if (c == 'M' || c == 'm') idx = 22;
        else if (c == 'N' || c == 'n') idx = 23;
        else if (c == 'I' || c == 'i') idx = 24;
        else if (c == 'G' || c == 'g') idx = 25;
        else if (c == 'L' || c == 'l') idx = 27;
        else if (c == ' ' || c == ':') {
            current_x += 6 * pixel_size;
            continue;
        }

        if (idx != -1) {
            for (int row = 0; row < 8; row++) {
                for (int col = 0; col < 8; col++) {
                    if ((font_data[idx][row] >> (7 - col)) & 1) {
                        SDL_Rect pixel = { current_x + (col * pixel_size), y + (row * pixel_size), pixel_size, pixel_size };
                        SDL_RenderFillRect(renderer, &pixel);
                    }
                }
            }
        }
        current_x += 8 * pixel_size + 4;
    }
}

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) return 1;

    SDL_Window* window = SDL_CreateWindow("Pixel Text Snake Game",
                         SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                         SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    srand(time(NULL));
    reset_game();

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            else if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_UP:    if (dir != DIR_DOWN) dir = DIR_UP; break;
                    case SDLK_DOWN:  if (dir != DIR_UP)   dir = DIR_DOWN; break;
                    case SDLK_LEFT:  if (dir != DIR_RIGHT) dir = DIR_LEFT; break;
                    case SDLK_RIGHT: if (dir != DIR_LEFT)  dir = DIR_RIGHT; break;
                    case SDLK_ESCAPE: running = false; break;
                    case SDLK_SPACE: if (game_over) reset_game(); break;
                }
            }
            else if (event.type == SDL_MOUSEBUTTONDOWN && game_over) {
                int mx = event.button.x;
                int my = event.button.y;
                if (mx >= restart_button.x && mx <= restart_button.x + restart_button.w &&
                    my >= restart_button.y && my <= restart_button.y + restart_button.h) {
                    reset_game();
                }
            }
        }

        if (!game_over) {
            for (int i = snake_length - 1; i > 0; i--) snake[i] = snake[i - 1];

            switch (dir) {
                case DIR_UP:    snake[0].y -= GRID_SIZE; break;
                case DIR_DOWN:  snake[0].y += GRID_SIZE; break;
                case DIR_LEFT:  snake[0].x -= GRID_SIZE; break;
                case DIR_RIGHT: snake[0].x += GRID_SIZE; break;
            }

            if (snake[0].x < 0) snake[0].x = SCREEN_WIDTH - GRID_SIZE;
            else if (snake[0].x >= SCREEN_WIDTH) snake[0].x = 0;
            if (snake[0].y < 0) snake[0].y = GAME_HEIGHT - GRID_SIZE;
            else if (snake[0].y >= GAME_HEIGHT) snake[0].y = 0;

            for (int i = 1; i < snake_length; i++) {
                if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) game_over = true;
            }

            if (snake[0].x == food.x && snake[0].y == food.y) {
                snake_length++;
                score += 10;
                food_counter++;

                food.x = (rand() % (SCREEN_WIDTH / GRID_SIZE)) * GRID_SIZE;
                food.y = (rand() % (GAME_HEIGHT / GRID_SIZE)) * GRID_SIZE;

                if (food_counter >= 3 && !bonus_active) {
                    bonus_active = true;
                    bonus_food.x = (rand() % (SCREEN_WIDTH / GRID_SIZE)) * GRID_SIZE;
                    bonus_food.y = (rand() % (GAME_HEIGHT / GRID_SIZE)) * GRID_SIZE;
                    bonus_timer = SDL_GetTicks();
                    food_counter = 0;
                }
            }

            if (bonus_active && (SDL_GetTicks() - bonus_timer > 5000)) bonus_active = false;

            if (bonus_active && snake[0].x == bonus_food.x && snake[0].y == bonus_food.y) {
                score += 30;
                bonus_active = false;
                snake_length++;
            }
        }

        SDL_SetRenderDrawColor(renderer, 10, 10, 10, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
        SDL_RenderDrawLine(renderer, 0, GAME_HEIGHT, SCREEN_WIDTH, GAME_HEIGHT);

        if (!game_over) {
            SDL_SetRenderDrawColor(renderer, 255, 50, 50, 255);
            SDL_Rect food_rect = { food.x + 2, food.y + 2, GRID_SIZE - 4, GRID_SIZE - 4 };
            SDL_RenderFillRect(renderer, &food_rect);

            if (bonus_active && ((SDL_GetTicks() / 200) % 2 == 0)) {
                SDL_SetRenderDrawColor(renderer, 255, 215, 0, 255);
                SDL_Rect bonus_rect = { bonus_food.x + 1, bonus_food.y + 1, GRID_SIZE - 2, GRID_SIZE - 2 };
                SDL_RenderFillRect(renderer, &bonus_rect);
            }

            for (int i = 0; i < snake_length; i++) {
                if (i == 0) SDL_SetRenderDrawColor(renderer, 0, 255, 120, 255);
                else if (i == snake_length - 1) SDL_SetRenderDrawColor(renderer, 0, 120, 255, 255);
                else SDL_SetRenderDrawColor(renderer, 0, 180, 70, 255);

                SDL_Rect body_rect = { snake[i].x + 1, snake[i].y + 1, GRID_SIZE - 2, GRID_SIZE - 2 };
                SDL_RenderFillRect(renderer, &body_rect);
            }
        }
        else {
            SDL_SetRenderDrawColor(renderer, 60, 10, 10, 255);
            SDL_RenderClear(renderer);

            SDL_SetRenderDrawColor(renderer, 255, 50, 50, 255);
            draw_text(renderer, "GAME OVER", 160, 180, 4);

            char final_score_str[30];
            sprintf(final_score_str, "FINAL SCORE  %d", score);
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            draw_text(renderer, final_score_str, 190, 250, 2);

            SDL_SetRenderDrawColor(renderer, 0, 180, 60, 255);
            SDL_RenderFillRect(renderer, &restart_button);

            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            draw_text(renderer, "PLAY AGAIN", 245, 334, 2);
        }

        char score_str[20];
        sprintf(score_str, "SCORE  %d", score);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        draw_text(renderer, score_str, 20, GAME_HEIGHT + 20, 2);

        if (bonus_active && !game_over) {
            SDL_SetRenderDrawColor(renderer, 255, 215, 0, 255);
            draw_text(renderer, "BONUS ACTIVE!", 400, GAME_HEIGHT + 20, 2);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(110);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

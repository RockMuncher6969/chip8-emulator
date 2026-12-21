#include "SDL3/SDL_render.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_timer.h"

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

int main(void) {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow("Chip-8 Emulator", 640, 320, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);

    //Chip8 Specifications
    uint16_t* pc = NULL;
    uint16_t* i_reg = NULL;
    uint16_t stack[16] = {0};
    uint16_t* stack_ptr = &stack[0];
    uint8_t memory[4096] = {0};
    uint8_t timer = 0;
    uint8_t sound_timer = 0;
    uint8_t v_reg[16] = {0};

    uint64_t prev_time = SDL_GetPerformanceCounter();
    double freq = SDL_GetPerformanceFrequency();

    double timer_tick = 0.0f;

    SDL_Event event;
    while (true) {
        uint64_t curr_time = SDL_GetPerformanceCounter();
        double delta_time = (curr_time - prev_time) / freq;
        prev_time = curr_time;

        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    goto finish;
            }
        }

        //Chip8 Timer countdown
        timer_tick += delta_time;
        if (timer_tick >= 1.0f/60.0f) {
            timer_tick = 0.0f;

            if (timer > 0) {
                timer -= 1;
            }
            if (sound_timer > 0) {
                sound_timer -= 1;
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_RenderPresent(renderer);
    }

    finish:
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
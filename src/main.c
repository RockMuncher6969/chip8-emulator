/*
* Author: RockMuncher
*/

#include "SDL3/SDL_render.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_timer.h"
#include "SDL3/SDL_keyboard.h"

#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

uint8_t font[] = {
0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
0x20, 0x60, 0x20, 0x20, 0x70, // 1
0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
0x90, 0x90, 0xF0, 0x10, 0x10, // 4
0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
0xF0, 0x10, 0x20, 0x40, 0x40, // 7
0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
0xF0, 0x90, 0xF0, 0x90, 0x90, // A
0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
0xF0, 0x80, 0x80, 0x80, 0xF0, // C
0xE0, 0x90, 0x90, 0x90, 0xE0, // D
0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

#define KEY_1 0x1
#define KEY_2 (0x1 << 0x1)
#define KEY_3 (0x1 << 0x2)
#define KEY_4 (0x1 << 0x3)
#define KEY_Q (0x1 << 0x4)
#define KEY_W (0x1 << 0x5)
#define KEY_E (0x1 << 0x6)
#define KEY_R (0x1 << 0x7)
#define KEY_A (0x1 << 0x8)
#define KEY_S (0x1 << 0x9)
#define KEY_D (0x1 << 0xA)
#define KEY_F (0x1 << 0xB)
#define KEY_Z (0x1 << 0xC)
#define KEY_X (0x1 << 0xD)
#define KEY_C (0x1 << 0xE)
#define KEY_V (0x1 << 0xF)

/**
* @brief Detects keyboard input and stores it as bits in a keymap
* @param keymap The keymap to store to
* @return void
*/
void input_detection(uint16_t* keymap) {
    const bool* key_states = SDL_GetKeyboardState(NULL);
    *keymap = 0;

    if (key_states[SDL_SCANCODE_1]) { *keymap |= KEY_1; }
    if (key_states[SDL_SCANCODE_2]) { *keymap |= KEY_2; }
    if (key_states[SDL_SCANCODE_3]) { *keymap |= KEY_3; }
    if (key_states[SDL_SCANCODE_4]) { *keymap |= KEY_4; }
    if (key_states[SDL_SCANCODE_Q]) { *keymap |= KEY_Q; }
    if (key_states[SDL_SCANCODE_W]) { *keymap |= KEY_W; }
    if (key_states[SDL_SCANCODE_E]) { *keymap |= KEY_E; }
    if (key_states[SDL_SCANCODE_R]) { *keymap |= KEY_R; }
    if (key_states[SDL_SCANCODE_A]) { *keymap |= KEY_A; }
    if (key_states[SDL_SCANCODE_S]) { *keymap |= KEY_S; }
    if (key_states[SDL_SCANCODE_D]) { *keymap |= KEY_D; }
    if (key_states[SDL_SCANCODE_F]) { *keymap |= KEY_F; }
    if (key_states[SDL_SCANCODE_Z]) { *keymap |= KEY_Z; }
    if (key_states[SDL_SCANCODE_X]) { *keymap |= KEY_X; }
    if (key_states[SDL_SCANCODE_C]) { *keymap |= KEY_C; }
    if (key_states[SDL_SCANCODE_V]) { *keymap |= KEY_V; }
}

/**
* @brief Draws a pixel to the screen
* @param renderer The renderer to draw to
* @param x The x coordinate of the pixel
* @param y The y coordinate of the pixel
* @return void
*/
void draw_pixel(SDL_Renderer* renderer, const uint16_t x, const uint16_t y) {
    SDL_FRect rect = {x * 10,y * 10,10,10};
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &rect);
}

/**
* @brief Clears an entire pixel grid
* @param renderer The renderer to draw to
* @param pixel_grid The pixel grid to clear
* @return void
*/
void clear_pixel_grid(SDL_Renderer* renderer, uint8_t* pixel_grid) {
    for (int i = 0; i < 64*32; i++) {
        pixel_grid[i] = 0;
    }
}

/**
* @brief Renders all pixels in pixel grid
* @param renderer The renderer to draw to
* @param pixel_grid The pixel grid to use
* @return void
*/
void display_screen(SDL_Renderer* renderer, const uint8_t* pixel_grid) {
    for (int i = 0; i < 64*32; i++) {
        if (pixel_grid[i] == 1) {
            draw_pixel(renderer, i % 64, i / 64);
        }
    }
}

/**
* @brief Loads a rom file into the CHIP-8's memory
* @param pc The location to load the rom into
* @param rom_name The name of the rom
* @return 0 on success, 1 on failure
*/
int load_rom(uint8_t* pc, const char* rom_name) {
    FILE* file = fopen(rom_name, "rb");
    if (file == NULL) {
        perror("ROM could not be found or loaded");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    size_t file_size = ftell(file);

    if (file_size > 4096 - 0x200) {
        perror("ROM file is larger than available memory");
        return 1;
    }

    rewind(file);
    fread(pc, sizeof(uint8_t), file_size, file);
    fclose(file);

    return 0;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Please specify a ROM to load!\n");
        return 0;
    }

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        perror("SDL failed to initialize video");
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("Chip-8 Emulator", 640, 320, 0);
    if (window == NULL) {
        perror("SDL Window failed to create");
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
    if (renderer == NULL) {
        perror("SDL renderer failed to create");
        SDL_Quit();
        return 1;
    }

    SDL_srand(time(NULL));

    //Chip8 Specifications
    uint8_t memory[4096] = {0};
    uint8_t timer = 0;
    uint8_t sound_timer = 0;
    uint8_t V[16] = {0};
    uint8_t* pc = &memory[0x200];
    uint16_t I = 0x0;
    uint16_t stack[16] = {0};
    uint8_t stack_ptr = 0;
    uint16_t kilohertz = 1000;

    bool cosmac_version = false;

    memcpy(memory, font, sizeof(font));
    if (load_rom(pc, argv[argc-1]) == 1) {
        return 1;
    }

    uint64_t prev_time = SDL_GetPerformanceCounter();
    double freq = SDL_GetPerformanceFrequency();

    double timer_tick = 0.0f;
    double cycle_tick = 0.0f;

    uint16_t keymap;

    uint8_t pixel_grid[64*32] = {0};

    bool jump_opcode = false;

    SDL_Event event;
    while (true) {
        uint64_t curr_time = SDL_GetPerformanceCounter();
        double delta_time = (curr_time - prev_time) / freq;
        prev_time = curr_time;

        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    goto finish;
                    break;
            }
        }

        input_detection(&keymap);

        //Run 60 times per second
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
        
        cycle_tick += delta_time;
        if (cycle_tick >= 1.0f/kilohertz) {
            cycle_tick = 0.0f;
            jump_opcode = false;

            uint16_t opcode = (pc[0] << 8) | pc[1];
            uint16_t x = (opcode & 0x0F00) >> 8;
            uint16_t y = (opcode & 0x00F0) >> 4;
            switch (opcode & 0xF000) {
                case 0x0000:
                    switch (opcode & 0x00FF) {
                        case 0xE0:
                            clear_pixel_grid(renderer, pixel_grid);
                            break;
                        case 0xEE:
                            pc = memory + stack[--stack_ptr];
                            break;
                    }
                    break;
                
                case 0x1000:
                    pc = memory + (opcode & 0x0FFF);
                    jump_opcode = true;
                    break;
                
                case 0x2000:
                    stack[stack_ptr++] = pc - memory;
                    pc = memory + (opcode & 0x0FFF);
                    jump_opcode = true;
                    break;
                
                case 0x3000:
                    if (V[x] == (opcode & 0x00FF)) {
                        pc += 2;
                    }
                    break;
                
                case 0x4000:
                    if (V[x] != (opcode & 0x00FF)) {
                        pc += 2;
                    }
                    break;
                
                case 0x5000:
                    if (V[x] == V[y]) {
                        pc += 2;
                    } 
                    break;

                case 0x6000:
                    V[x] = (opcode & 0x00FF);
                    break;
                
                case 0x7000:
                    V[x] += (opcode & 0x00FF);
                    break;

                case 0x8000:
                    switch (opcode & 0x000F) {
                        case 0x0:
                            V[x] = V[y];
                            break;
                        
                        case 0x1:
                            V[x] |= V[y];
                            break;

                        case 0x2:
                            V[x] &= V[y];
                            break;

                        case 0x3:
                            V[x] ^= V[y];
                            break;

                        case 0x4:
                            uint16_t sum = V[x] + V[y];
                            V[x] = sum;
                            V[0xF] = sum > 255;
                            break;
                        
                        case 0x5:
                            uint16_t sub = V[x] - V[y];
                            V[x] = sub;
                            V[0xF] = V[x] >= V[y];
                            break;
                        
                        case 0x6:
                            if (cosmac_version) { V[x] = V[y]; }
                            uint8_t bit = V[x] & 0x1;
                            V[x] >>= 1;
                            V[0xF] = bit;
                            break;

                        case 0x7:
                            sub = V[y] - V[x];
                            V[x] = sub;
                            V[0xF] = V[y] >= V[x];
                            break;
                        
                        case 0xE:
                            if (cosmac_version) { V[x] = V[y]; }
                            bit = V[x] >> 7;
                            V[x] <<= 1;
                            V[0xF] = bit;
                            break;

                    }
                    break;

                case 0x9000:
                    if (V[x] != V[y]) {
                        pc += 2;
                    } 
                    break;
                
                case 0xA000:
                    I = (opcode & 0x0FFF);
                    break;
                
                case 0xB000:
                    if (cosmac_version) {
                        pc = memory + (opcode & 0x0FFF) + V[0];
                    } else {
                        pc = memory + (opcode & 0x0FFF) + V[x];
                    }
                    jump_opcode = true;
                    break;

                case 0xC000:
                    V[x] = SDL_rand(256) & (opcode & 0x00FF);
                    break;
                
                case 0xD000:
                    V[0xF] = 0;
                    uint8_t n = opcode & 0x000F;

                    for (int row = 0; row < n; row++) {
                        uint8_t sprite = memory[I + row];

                        for (int col = 0; col < 8; col++) {
                            if (sprite & (0x80 >> col)) {
                                int i = ((V[y] + row) % 32) * 64 + ((V[x] + col) % 64);

                                if (pixel_grid[i] == 1) {
                                    V[0xF] = 1;
                                }
                                pixel_grid[i] ^= 1;
                            }
                        }
                    }

                    break;

                case 0xE000:
                    switch (opcode & 0x00FF) {
                        case 0x9E:
                            if ((keymap >> (V[x] & 0xF)) & 1) { pc += 2; }
                            break;

                        case 0xA1:
                            if (!((keymap >> (V[x] & 0xF)) & 1)) { pc += 2; }
                            break;
                    }
                    break;
                }


                if (!jump_opcode) {
                    pc += 2;
                }

            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);

            display_screen(renderer, pixel_grid);
            SDL_RenderPresent(renderer);
        }
    }

    finish:
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "SDL.h"
#include "SDL_error.h"
#include "SDL_events.h"
#include "SDL_pixels.h"
#include "SDL_render.h"
#include "SDL_video.h"

#define ASSERT(_f, ...) if (!(_f)) { fprintf(stderr, __VA_ARGS__); exit(1); }

constexpr int SCREEN_WIDTH = 320;
constexpr int SCREEN_HEIGHT = 180;

struct {
  SDL_Window *window;
  SDL_Renderer *renderer;
  SDL_Texture *texture;
  uint32_t pixels[SCREEN_WIDTH * SCREEN_HEIGHT];
  bool quit;
} state;

static void hline(int x0, int x1, int y, uint32_t color) {
  for (int x = x0; x <= x1; x++) {
    state.pixels[(y*SCREEN_WIDTH) + x] = color;
  }
}

static void render() {
    hline(144, 176, 90, 0x0000FFFF);
}

int main(void){

  ASSERT(!SDL_Init(SDL_INIT_VIDEO), "SDL_Init Failed:\n%s\n", SDL_GetError());

  
  state.window = SDL_CreateWindow("jdh made me do this", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720, SDL_WINDOW_SHOWN);
  ASSERT(state.window, "SDL_CreateWindow Failed:\n%s\n", SDL_GetError());
  
  state.renderer = SDL_CreateRenderer(state.window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  ASSERT(state.renderer, "SDL_CreateRenderer Failed:\n%s\n", SDL_GetError());

  state.texture = SDL_CreateTexture(state.renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, SCREEN_WIDTH, SCREEN_HEIGHT);

  while (!state.quit) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        state.quit = true;
      }
    }

    memset(state.pixels, 0, sizeof(state.pixels));
    render();
    SDL_UpdateTexture(state.texture, NULL, state.pixels, SCREEN_WIDTH*4);
    SDL_RenderCopyEx(
      state.renderer,
      state.texture,
      NULL,
      NULL,
      0.0,
      NULL,
      SDL_FLIP_VERTICAL
    );
    SDL_RenderPresent(state.renderer);
  }

  SDL_DestroyTexture(state.texture);
  SDL_DestroyRenderer(state.renderer);
  SDL_DestroyWindow(state.window);
  SDL_Quit();
  
  return 0;
}

#include <SDL3/SDL.h>
#include <cglm/types.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>


#define WIDTH 800
#define HEIGHT 600

int edge_test(int x, int y, int dx, int dy, SDL_FPoint P) {
  int a = (y - P.y) * dx - (x - P.x) * dy;
  return a;
}

void update_edges(int *e0, int *e1, int *e2, int d0, int d1, int d2) {
  *e0 = *e0 + d0;
  *e1 = *e1 + d1;
  *e2 = *e2 + d2;
}

bool test_pixel(int e1, int e2, int e3) {

  int r = !((e1 | e2 | e3) & 0x80000000U);
  return r;
}

void fill_cpu_buffer(uint32_t *cpu_buffer, SDL_FPoint *triangle,
                     SDL_FPoint *box, int pitch) {

  // finding dx,dy
  int dxA = triangle[1].x - triangle[0].x;
  int dyA = triangle[1].y - triangle[0].y;

  int dxB = triangle[2].x - triangle[1].x;
  int dyB = triangle[2].y - triangle[1].y;

  int dxC = triangle[0].x - triangle[2].x;
  int dyC = triangle[0].y - triangle[2].y;

  int e1 = edge_test(box[0].x, box[0].y, dxA, dyA, triangle[0]);
  int e2 = edge_test(box[0].x, box[0].y, dxB, dyB, triangle[1]);
  int e3 = edge_test(box[0].x, box[0].y, dxC, dyC, triangle[2]);

  // printf("e1:%d,e2:%d,e3:%d  ", e1, e2, e3);
  int num = box[0].y;
  int s = 1;

  printf("a:%d,b:%d,c:%d\n", dxA, dxB, dxC);
  for (size_t i = box[0].x; i < box[1].x; i++) {
    if (test_pixel(e1, e2, e3)) {
      int stride = pitch / sizeof(uint32_t);
      cpu_buffer[num * stride + i] = 0x0000FFFF;
    }

    for (size_t j = box[0].y + 1; j < box[3].y; j++) {
      update_edges(&e1, &e2, &e3, s * dxA, s * dxB, s * dxC);
      num += s;

      printf("e1:%d,e2:%d,e3:%d  ", e1, e2, e3);
      printf("x:%d,y:%d\n", i, num);

      if (test_pixel(e1, e2, e3)) {

        int stride = pitch / sizeof(uint32_t);
        cpu_buffer[num * stride + i] = 0x0000FFFF;
      }
    }

    s *= -1;
    // num += s;
    update_edges(&e1, &e2, &e3, -dyA, -dyB, -dyC);
    printf("\n------------\n");
  }
}


int main() {

  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL init error: %s", SDL_GetError());
    return -1;
  }

  SDL_Window *window = SDL_CreateWindow("triangle", WIDTH, HEIGHT, 0);
  SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);

  bool running = true;
  SDL_Event event;

  SDL_FPoint triangle[4] = {
      {400.0f, 150.0f}, // Top vertex                    //A
      {550.0f, 450.0f}, // Bottom-right vertex           //B
      {250.0f, 450.0f}, // Bottom-left vertex            //C
      {400.0f, 150.0f}  // Closes the loop back to top
  };

  SDL_FPoint box[5] = {
      {250.0f, 150.0f}, // A top_left
      {550.0f, 150.0f}, // B top_right
      {550.0f, 450.0f}, // C bottom_right
      {250.0f, 450.0f}, // D bottom_left
      {250.0f, 150.0f}, // A top_left
  };

  SDL_Texture *texture =
      SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
                        SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);

  while (running) {

    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        running = false;
      }
    }

    void *pixels = NULL;
    int pitch = 0;
    if (SDL_LockTexture(texture, NULL, &pixels, &pitch)) {
      memset(pixels, 0, pitch * HEIGHT);
      fill_cpu_buffer((uint32_t *)pixels, triangle, box, pitch);
      SDL_UnlockTexture(texture);
    }


    SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
    SDL_RenderClear(renderer);

    SDL_RenderTexture(renderer, texture, NULL, NULL);

    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_RenderLines(renderer, triangle, 4);

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderLines(renderer, box, 5);

    SDL_RenderPresent(renderer);
  }

  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();

  return 0;
}

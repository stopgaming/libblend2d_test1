
#define BL_STATIC
#include <blend2d.h>
#include <blend2d-impl.h>
#include <SDL.h>

int main(int argc, char *argv[]) {
  // Инициализация SDL
  SDL_Init(SDL_INIT_VIDEO);
  SDL_Window* window = SDL_CreateWindow("Blend2D + SDL2", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 800, 600, 0);
  SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
  SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 800, 600);

  // 1. Создаем Blend2D изображение с указанным форматом пикселей
  BLImage img(800, 600, BL_FORMAT_PRGB32);

  bool running = true;
  SDL_Event event;

  while (running) {
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) running = false;
    }

    // 2. Рендерим что-то с помощью Blend2D
    BLContext ctx(img);
    ctx.clearAll(); // Очищаем кадр

    // Рисуем движущийся прямоугольник для демонстрации
    static int x = 0;
    x = (x + 1) % 600;
    ctx.setFillStyle(BLRgba32(0x20, 0x70, 0xD0));
    ctx.fillRect(x, 50, 200, 150);

    ctx.end();

    // 3. Получаем пиксельный буфер из BLImage
    BLImageData data;
    img.getData(&data); // Теперь data.pixelData указывает на наши пиксели

    // 4. Обновляем SDL текстуру этими пикселями
    SDL_UpdateTexture(texture, NULL, data.pixelData, data.stride);

    // 5. Копируем текстуру на рендерер и показываем
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);

    SDL_Delay(10);
  }

  // Очистка
  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}


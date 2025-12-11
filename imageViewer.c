/*
 * Binary - PPM Image viewer in pure C
 * inspired by Daniel Hirsch - YT
 * */

#include <stdio.h>
#include <stdlib.h>
#include <SDL2/SDL.h>
int main() {

        FILE *in = stdin;
        char *pthrowaway = calloc(1000, sizeof(char));


        fgets(pthrowaway, 1000, in); //read first line: specifier P3 or P6
        fgets(pthrowaway, 1000, in); //read second line: comment

        char *pdimensions = calloc(1000, sizeof(char));
        fgets(pdimensions, 1000, in); //read third line: dimensions(width / height)

        fgets(pthrowaway, 1000, in); //read actual content
        free(pthrowaway);

        int width = -1;
        int height = -1;

        printf("PPM Image Viewer v0.0.1 by @Suryakiran164\n");

        sscanf(pdimensions, "%d %d\n", &width, &height);
        free(pdimensions);
        printf("Width = %d Height = %d\n", width, height);

        SDL_Window *pwindow = SDL_CreateWindow("Bitmap Image Viewer", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, 0);
        SDL_Surface *psurface = SDL_GetWindowSurface(pwindow);

        Uint8 r, g, b;
        SDL_Rect pixel = (SDL_Rect) {0, 0, 1, 1};
        Uint32 color = 0;
        for(int y=0; y<height; y++)
        {
                for(int x=0; x<width; x++)
                {
                        r = (char) getchar();
                        g = (char) getchar();
                        b = (char) getchar();
                        color = SDL_MapRGB(psurface->format, r, g, b);
                        pixel.x = x;
                        pixel.y = y;
                        SDL_FillRect(psurface, &pixel, color);
                }
        }


        SDL_UpdateWindowSurface(pwindow);

        int app_running = 1;
        while (app_running)
        {
                SDL_Event event;
                while (SDL_PollEvent(&event))
                {
                        if(event.type == SDL_QUIT)
                        {
                                app_running = 0;
                        }
                }
                SDL_Delay(100);
        }

}

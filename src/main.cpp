#include "raylib.h"
#include <cmath>
#include <iostream>


#define WIDTH 500
#define HEIGHT 500
#define TOTALPIXEL double(WIDTH * HEIGHT)

#define WIDTH_WINDOW WIDTH
#define HEIGHT_WINDOW HEIGHT

int square(int i);
int f_errorBetweenPixel(Color c1, Color c2);

int main(void) {
    //init
    InitWindow(WIDTH_WINDOW, HEIGHT_WINDOW, "img2another");
    SetTraceLogLevel(LOG_ERROR); 

    Image o_original = LoadImage("res/o.png");
    ImageResize(&o_original, WIDTH, HEIGHT);
    Image o_target = LoadImage("res/t.png");
    ImageResize(&o_target, WIDTH, HEIGHT);

    Image o_current = GenImageColor(WIDTH, HEIGHT, BLACK);
    int v_xProgress = 0;
    int v_yProgress = 0;
    bool fill[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++){
        for (int j = 0; j < HEIGHT; j++){
            fill[i][j] = true;
        }
    }
    Image o_correctSizeWindowImage;

    while (!WindowShouldClose()) {
        //change current pixel
        v_yProgress = v_yProgress + 1;
        if (v_yProgress == HEIGHT){
            v_yProgress = 0;
            v_xProgress = v_xProgress + 1;
            std::cout << v_xProgress * 100 / WIDTH <<"%\n";
        }
        /*if (v_xProgress == WIDTH){
            v_xProgress = 0;
            v_yProgress = 0;
            for (int i = 0; i < WIDTH; i++){
                for (int j = 0; j < HEIGHT; j++){
                    fill[i][j] = false;
                }
            }
        }*/

        //search a place for the current pixel
        int v_xBestPlace = 0;
        int v_yBestPlace = 0;
        int v_bestError = 1000;
        int v_actualError;
        Color o_currentPixelOriginal = GetImageColor(o_original, v_xProgress, v_yProgress);
        for(int x = 0; x < WIDTH; x++){
            for(int y = 0; y < HEIGHT; y++){
                Color o_currentPixelTarget = GetImageColor(o_target, x, y);
                v_actualError = f_errorBetweenPixel(o_currentPixelOriginal, o_currentPixelTarget);
                if(v_actualError < v_bestError && fill[x][y]){
                    v_xBestPlace = x;
                    v_yBestPlace = y;
                    v_bestError = v_actualError;
                }

            }
        }
        //place the pixel
        ImageDrawPixel(&o_current, v_xBestPlace, v_yBestPlace, GetImageColor(o_original, v_xProgress, v_yProgress));
        fill[v_xBestPlace][v_yBestPlace] = false;

        //std::cout << "Percentage achieve : " << double(((v_xProgress * HEIGHT) + v_yProgress) / TOTALPIXEL) * 100 << "% " << v_xProgress << " " << v_yProgress << "\n";

        //Resize for the window
        o_correctSizeWindowImage = ImageCopy(o_current);
        ImageResize(&o_correctSizeWindowImage, WIDTH_WINDOW, HEIGHT_WINDOW);
        Texture2D o_texture = LoadTextureFromImage(o_correctSizeWindowImage);

        //Draw
        BeginDrawing();
        ClearBackground(BLACK);
        DrawTexture(o_texture, 0, 0, Color(WHITE));
        
        EndDrawing();

        //Unload
        UnloadTexture(o_texture);
        UnloadImage(o_correctSizeWindowImage);
        
    }

    CloseWindow();

    return 0;
}

int square(int i){
    return i * i;
}


int f_errorBetweenPixel(Color c1, Color c2){
    int v_RedError = sqrt(square(c1.r - c2.r));
    int v_GreenError = sqrt(square(c1.g - c2.g));
    int v_BlueError = sqrt(square(c1.b - c2.b));
    //std::cout << v_RedError * 0.3 + v_GreenError * 0.59 + v_BlueError * 0.11 << "dd\n";
    return v_RedError * 0.3 + v_GreenError * 0.59 + v_BlueError * 0.11;
}
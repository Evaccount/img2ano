#include "raylib.h"
#include <cmath>
#include <iostream>
#include <ostream>


#define WIDTH 100
#define HEIGHT 100
#define TOTALPIXEL WIDTH * HEIGHT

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
    bool notfill[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++){
        for (int j = 0; j < HEIGHT; j++){
            notfill[i][j] = true;
        }
    }
    Color a_o_pixelToReplace[TOTALPIXEL];
    int v_indexPixelToReplace = -1;
    Color a_o_pixelToReplace2[TOTALPIXEL];
    int v_indexPixelToReplace2 = -1;

    Image o_correctSizeWindowImage;
    bool v_isFinishedFirst = false;

    while (!WindowShouldClose()) {
        //change current pixel
        v_yProgress = v_yProgress + 1;
        if (v_yProgress == HEIGHT){
            v_yProgress = 0;
            v_xProgress = v_xProgress + 1;
            //std::cout << (v_xProgress + v_indexPixelToReplace + v_indexPixelToReplace2) * 100 / WIDTH <<"%\n";
        }
        if (v_xProgress == WIDTH){
            v_isFinishedFirst = true;
        }

        if(!v_isFinishedFirst){
            //search a place for the current pixel
            int v_xBestPlace = 0;
            int v_yBestPlace = 0;
            int v_bestError = 1000;
            int v_actualError;
            bool v_isIndexWasIncrement = false;
            Color o_currentPixelOriginal = GetImageColor(o_original, v_xProgress, v_yProgress);
            for(int x = 0; x < WIDTH; x++){
                for(int y = 0; y < HEIGHT; y++){
                    Color o_currentPixelTarget = GetImageColor(o_target, x, y);
                    v_actualError = f_errorBetweenPixel(o_currentPixelOriginal, o_currentPixelTarget);
                    if(v_actualError < v_bestError){
                        if(!notfill[x][y]){
                            if(v_actualError < f_errorBetweenPixel(GetImageColor(o_current, x, y), o_currentPixelTarget)){
                                if(!v_isIndexWasIncrement){
                                    v_indexPixelToReplace = v_indexPixelToReplace + 1;
                                    v_isIndexWasIncrement = true;
                                }
                                //std::cout << v_indexPixelToReplace << " " << TOTALPIXEL << std::endl;
                                a_o_pixelToReplace[v_indexPixelToReplace] = GetImageColor(o_current, x, y);
                                v_xBestPlace = x;
                                v_yBestPlace = y;
                                v_bestError = v_actualError;
                            }
                        }
                        else{
                            v_xBestPlace = x;
                            v_yBestPlace = y;
                            v_bestError = v_actualError;
                        }
                        
                    }

                }
            }
            //place the pixel
            ImageDrawPixel(&o_current, v_xBestPlace, v_yBestPlace, GetImageColor(o_original, v_xProgress, v_yProgress));
            notfill[v_xBestPlace][v_yBestPlace] = false;

        }
        //std::cout << v_indexPixelToReplace << std::endl;

        //Re - replace the poor pixel :(
        if(v_indexPixelToReplace == -1 && v_isFinishedFirst && v_indexPixelToReplace2 > -1){
            for(int i = 0; i < TOTALPIXEL; i++){
                a_o_pixelToReplace[i] = a_o_pixelToReplace2[i];
            }
            v_indexPixelToReplace = v_indexPixelToReplace2;
            v_indexPixelToReplace2 = -1;

        }

        //do an another brows so it can be the more accurate as possible
        if(v_indexPixelToReplace > -1 && v_isFinishedFirst){
            int v_xBestPlace = 0;
            int v_yBestPlace = 0;
            int v_bestError = 1000;
            int v_actualError;
            bool v_isIndexWasIncrement = false;
            bool v_isNeedReplace = false;
            Color o_currentPixelReplace = a_o_pixelToReplace[v_isFinishedFirst];
            for(int x = 0; x < WIDTH; x++){
                for(int y = 0; y < HEIGHT; y++){
                    Color o_currentPixelTarget = GetImageColor(o_target, x, y);
                    v_actualError = f_errorBetweenPixel(o_currentPixelReplace, o_currentPixelTarget);
                    if(v_actualError < v_bestError){
                        if(!notfill[x][y]){
                            if(v_actualError < f_errorBetweenPixel(GetImageColor(o_current, x, y), o_currentPixelTarget)){
                                v_isNeedReplace = true;
                                v_xBestPlace = x;
                                v_yBestPlace = y;
                                v_bestError = v_actualError;
                                //std::cout << v_actualError << " " << f_errorBetweenPixel(GetImageColor(o_current, x, y), o_currentPixelTarget) << std::endl;
                            }
                        }
                        else{
                            v_xBestPlace = x;
                            v_yBestPlace = y;
                            v_bestError = v_actualError;
                        }
                        
                    }

                }
            }
            Color o_pixelToReplace = GetImageColor(o_current, v_xBestPlace, v_yBestPlace);
            ImageDrawPixel(&o_current, v_xBestPlace, v_yBestPlace, a_o_pixelToReplace[v_indexPixelToReplace]);
            notfill[v_xBestPlace][v_yBestPlace] = false;
            v_indexPixelToReplace = v_indexPixelToReplace - 1;
            std::cout << v_xBestPlace << " " << v_yBestPlace << " " << v_indexPixelToReplace + v_indexPixelToReplace2 << std::endl;
            
            if(v_isNeedReplace){
                v_indexPixelToReplace2 = v_indexPixelToReplace2 + 1;
                a_o_pixelToReplace2[v_indexPixelToReplace2] = o_pixelToReplace;
            }
        }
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
        //std::cout << std::endl;
        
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
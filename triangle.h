#ifndef TRIANGLE_H
#define TRIANGLE_H

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} Color;

typedef struct {
    int width;
    int height;
    Color* pixels;
} Picture;

Picture new_picture(int width, int height); //dimensions exprimée en pixels
void save_picture(Picture *picture, const char* filename);
void set_pixel(Picture *picture, int x, int y, Color color); //0;0 en haut à gauche

void draw_line(Picture *picture, int x1, int y1, int x2, int y2, Color color);
void sierpinski(Picture *picture, double x, double y, double size, Color color);
void sierpinski_div(Picture *picture, double x, double y, double size, Color color);
void sierpinski_custom(Picture *picture, double x, double y, double size, double max_size, Color color);

#endif
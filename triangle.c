#include "triangle.h"

Picture new_picture(int width, int height) {
    Picture picture;
    picture.width = width;
    picture.height = height;
    picture.pixels = (Color*)malloc(width * height * sizeof(Color));
    return picture;
}


void save_picture(Picture *picture, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        perror("error opening file");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "P6\n%d %d\n255\n", picture->width, picture->height);

    for (int y = 0; y < picture->height; y++) {
        for (int x = 0; x < picture->width; x++) {
            Color pixel = picture->pixels[y * picture->width + x];
            fwrite(&pixel, sizeof(Color), 1, file);
        }
    }

    fclose(file);
}


void set_pixel(Picture *picture, int x, int y, Color color) {
    if (x < 0 || x >= picture->width || y < 0 || y >= picture->height) {
        return; //vérif si hors limites
    }
    picture->pixels[y * picture->width + x] = color;
}


void draw_line(Picture *picture, int x1, int y1, int x2, int y2, Color color) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int n = (abs(dx) > abs(dy) ? abs(dx) : abs(dy)) +1; //n = max(|x1-x2|, |y1-y2|) + 1

    for (int i = 0; i < n; i++) {
        int x = x1 + dx * i / (n - 1);
        int y = y1 + dy * i / (n - 1);
        set_pixel(picture, x, y, color);
        
    }
}


void sierpinski(Picture *picture, double x, double y, double size, Color color) {
    if (size < 10) {
        int x1 = (int)x;
        int y1 = (int)y;

        int x2 = (int)(x + size - 1);
        int y2 = (int)(y);

        int x3 = (int)(x + size / 2);
        int y3 = (int)(y - (size * sqrt(3)) / 2);

        draw_line(picture, x1, y1, x2, y2, color);
        draw_line(picture, x2, y2, x3, y3, color);
        draw_line(picture, x3, y3, x1, y1, color);
    } else {
        double half_size = size / 2;

        sierpinski(picture, x, y, half_size, color);
        sierpinski(picture, x + half_size, y, half_size, color);
        sierpinski(picture, x + half_size / 2, y - (half_size * sqrt(3)) / 2, half_size, color);
    }
    
}

void sierpinski_div(Picture *picture, double x, double y, double size, Color color) {
     if (size < 300) {
        sierpinski(picture, x, y, size, color);
    } else {
        // bas gauche
        sierpinski(picture, x, y, size / 2, color);
        
        // bas droite
        sierpinski(picture, x + size / 2, y, size / 2, color);
        
        // haut
        sierpinski(picture, x + size / 4, y - size * sqrt(3) / 4, size / 2, color);
    }
}


void sierpinski_custom(Picture *picture, double x, double y, double size, double max_size, Color color) {
    
    if (size < 5) { 
        
        double ratio = (size / max_size) + 0.3;
        if (ratio > 1.0) ratio = 1.0;

        Color pixelColor;
        pixelColor.red = (unsigned char)(color.red * ratio);
        pixelColor.green = (unsigned char)(color.green * ratio);
        pixelColor.blue = (unsigned char)(color.blue * ratio);

        int left = (int)x;
        int right = (int)(x + size);
        int bottom = (int)y;
        int top = (int)(y - size); 

        draw_line(picture, left, bottom, right, bottom, pixelColor);
        draw_line(picture, right, bottom, right, top, pixelColor);
        draw_line(picture, right, top, left, top, pixelColor);
        draw_line(picture, left, top, left, bottom, pixelColor);

    } else {        
        double newSize = size / 2;
        sierpinski_custom(picture, x, y, newSize, max_size, color);
        sierpinski_custom(picture, x + newSize, y, newSize, max_size, color);
        sierpinski_custom(picture, x + newSize / 2, y - (size * sqrt(3)) / 4, newSize, max_size, color);
    }
}
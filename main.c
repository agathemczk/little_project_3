#include "triangle.h"

int main () {

    Color black = {0, 0, 0};
    Color red = {255, 0, 0};
    Color green = {0, 255, 0};
    Color yellow = {255, 255, 0};
    Color blue = {0, 0, 255};
    Color magenta = {255, 0, 255};
    Color cyan = {0, 255, 255};
    Color white = {255, 255, 255};
    Color favorite = {104, 130, 217};

    Picture picture = new_picture(400, 350);

    for (int y = 0; y < picture.height; y++) {
        for (int x = 0; x < picture.width; x++) {
            set_pixel(&picture, x, y, white);
        }
    }

    /*
    //1
    set_pixel(&picture, 0, 0, favorite);             
    set_pixel(&picture, picture.width - 1, 0, favorite); 
    set_pixel(&picture, 0, picture.height - 1, favorite); 
    set_pixel(&picture, picture.width - 1, picture.height - 1, favorite);

    //2.1
    draw_line(&picture, 2, 2, 7, 7, red);
    draw_line(&picture, 2, 7, 7, 2, blue);
    draw_line(&picture, 1, 2, 1, 7, green);
    draw_line(&picture, 8, 2, 8, 7, green);
    draw_line(&picture, 2, 1, 7, 1, magenta);
    draw_line(&picture, 2, 8, 7, 8, magenta);
    
    //2.2
    sierpinski(&picture, 0, 349, 400, yellow);
    
    //3
    sierpinski_div(&picture, 0, 349, 400, favorite);
    sierpinski(&picture, 0, 349, 400, favorite);
    */

    sierpinski_custom(&picture, 0, 349, 400, 400, cyan);

    save_picture(&picture, "dark_sierpinski.ppm");
    free(picture.pixels);

    return 0;
}
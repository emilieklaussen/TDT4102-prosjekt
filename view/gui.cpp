#include "gui.h"

void GUI::drawBackround()
{
    TDT4102::Image backround("view/images/Backround.png");
    window.draw_image(topLeftCorner, backround, imageWidth, imageHeight);
}
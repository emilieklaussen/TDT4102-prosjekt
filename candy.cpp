#include "candy.h"

Candy::Candy(int cost)
{
    price = cost;
}

void Candy::throwCandy(double v0, double teta, double g, int t)
{
    //at any time t, the projectiles horizontal and vertical position are (når x er origo)
    xPositionCandyDouble = v0*t*std::cos(teta) ;
    yPositionCandyDouble = v0*t*std::sin(teta)- g*t*t; //konstanten foran må være skjermlengde, pluss istedenfor minus?
}

void Candy::consume()
{
    std::cout << "nam nam" << std::endl;
}

int Candy::makeCandyXPosInt()
{
    return static_cast<int>(xPositionCandyDouble);
}

int Candy::makeCandyYPosInt()
{
    return static_cast<int>(yPositionCandyDouble);
}
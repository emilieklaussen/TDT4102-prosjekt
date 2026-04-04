#include "candy.h"

Candy::Candy(double v0, double teta, double throwTime)
{

    startVelocity = v0;

    angle = teta;

    timeForThrow = throwTime;

}

void Candy::throwCandy(double v0, double teta, double g, int gametime) //gametime er game duration, time for throw er antall tid akkurat da tiden ble kasta
{
    //at any time t, the projectiles horizontal and vertical position are (når x er origo)
    xPositionCandyDouble += v0*(gametime - timeForThrow)*std::cos(teta) ;
    yPositionCandyDouble += v0*(gametime - timeForThrow)*std::sin(teta)- g*(gametime - timeForThrow) * (gametime - timeForThrow); //konstanten foran må være skjermlengde, pluss istedenfor minus?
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
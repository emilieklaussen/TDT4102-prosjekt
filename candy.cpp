#include "candy.h"

Candy::Candy(double v0, double teta, double throwTime, double startPositionX, double startPositionY)
{

    startVelocity = v0;

    angle = teta;

    timeForThrow = throwTime;

    teacherPositionX = startPositionX;

    teacherPositionY = startPositionY;

}

double chargeSpeed(double t, double A) //t er tid som går framover, A er en konstant for å få fart
{
    double speed = A*std::sin(t)*std::sin(t);
    return speed;
}

void Candy::throwCandy(double v0, double teta, double phi, double g, double gametime) // gametime er game duration, time for throw er antall tid akkurat da tiden ble kasta
{
    //at any time t, the projectiles horizontal and vertical position are (når x er origo)

    xPositionCandyDouble = teacherPositionX + v0*(gametime - timeForThrow)*std::cos(teta)*std::sin(phi);
    zPositionCandyDouble = v0*(gametime - timeForThrow)*std::cos(teta)*std::cos(phi)/2; 
    yPositionCandyDouble = teacherPositionY + 350 - v0*(gametime - timeForThrow)*std::sin(teta) + g*(gametime - timeForThrow) * (gametime - timeForThrow); //konstanten foran må være skjermlengde, pluss istedenfor minus?

    bool aboveFloor = zAboveFloor(xPositionCandyDouble, yPositionCandyDouble, zPositionCandyDouble);

    /*
    std::cout << "Y: " << yPositionCandyDouble << std::endl;
    std::cout << "X: " << xPositionCandyDouble << std::endl;
    std::cout << "Z: " <<zPositionCandyDouble << std::endl;*/

    landingZ = zPositionCandyDouble;
    landingX = xPositionCandyDouble; //
    landingY = yPositionCandyDouble;

    if (not aboveFloor){ //altså hvis under gulvet

            xPositionCandyDouble = 1000001;
            zPositionCandyDouble = 1000001;
            yPositionCandyDouble = 1000001;
        }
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


bool zAboveFloor(double positionX, double positionY, double positionZ){ //definerer et plan i klasserommet vårt (gulv) og sjekker om en posisjon er under

    // parametrisert plan for gulvet:
    double planeEquation = 0*positionX + 1*positionY + 13.75*positionZ - 750;

    //double planeEquation = -4133.89*positionX + 19916.6*positionY + 122850*positionZ- 12131497.9; //

    if (planeEquation > 0){
        return false;
    } else {
        return true;
    }

} //hvis en gitt position med X, Y og Z er under planet vårt returnerer den false, hvis ikke returnerer den true
#include "candy.h"

void Candy::throwCandy(double v0, double teta, double g, std::chrono::duration<double> t)
{
    //at any time t, the projectiles horizontal and vertical position are (når x er origo)
    xPositionCandy = v0 * t.count() * std::cos(teta);
    yPositionCandy = v0 * t.count() * std::sin(teta) - 0.5* g * t.count()*t.count();
}








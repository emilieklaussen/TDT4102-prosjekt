#pragma once
#include <iostream>
#include <chrono>

enum class CandyType{Candy, CandySwirl, Carrot};


class Candy{
    public:
        // konstruktør
        Candy(double v0, double teta, double throwTime, double startPositionX, double startPositionY);

        double angle;

        double startVelocity;

        double teacherPositionX;

        double teacherPositionY;

        CandyType candytype = CandyType::Candy;


        double timeForThrow; //tid for når denne candyen blir kastet


        double xPositionCandyDouble = 0;
        double yPositionCandyDouble = 0;
        double zPositionCandyDouble = 0;


        void throwCandy(double v0, double teta, double phi, double g, double t);

        virtual void consume();

        int makeCandyXPosInt();
        int makeCandyYPosInt();

};

bool zAboveFloor(double positionX, double positionY, double positionZ);  //hvis en gitt position med X, Y og Z er under planet vårt returnerer den false, hvis ikke returnerer den true


double chargeSpeed(double t, double A); //gir en fart basert på periodisitet


#pragma once
#include <iostream>
#include <chrono>

//enum class Preferance{Caramel, Chocolate, Celery, Liqorice};


class Candy{
    public:
        // konstruktør
        Candy(double v0, double teta, double throwTime, double startPositionX, double startPositionY);

        double angle;

        double startVelocity;

        double teacherPositionX;

        double teacherPositionY;


        double timeForThrow; //tid for når denne candyen blir kastet

        int price;
        int size;

        double xPositionCandyDouble = 0;
        double yPositionCandyDouble = 0;
        double zPositionCandyDouble = 0;


        double landingX;
        double landingY;
        double landingZ;

        void throwCandy(double v0, double teta, double phi, double g, double t);

        virtual void consume();

        int makeCandyXPosInt();
        int makeCandyYPosInt();

};

bool zAboveFloor(double positionX, double positionY, double positionZ);  //hvis en gitt position med X, Y og Z er under planet vårt returnerer den false, hvis ikke returnerer den true


double chargeSpeed(double t, double A); //gir en fart basert på periodisitet


class Celery : public Candy{
    void consume() override;

};

class Caramel : public Candy{
    void consume() override;

};

class Liqorice : public Candy{
    void consume() override;
};

class Chocolate : public Candy{
    void consume() override;
};
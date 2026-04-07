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

        double xPositionCandyDouble = 300;
        double yPositionCandyDouble = 500;
        double zPositionCandyDouble = 0;        

        void throwCandy(double v0, double teta, double phi, double g, double t);

        virtual void consume();

        int makeCandyXPosInt();
        int makeCandyYPosInt();

};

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
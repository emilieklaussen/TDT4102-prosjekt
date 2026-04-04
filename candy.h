#pragma once
#include <iostream>
#include <chrono>

//enum class Preferance{Caramel, Chocolate, Celery, Liqorice};

struct CandyTrajectory {
    std::vector<int> x;
    std::vector<int> y;
};

class Candy{
    public:
        // konstruktør
        Candy(double v0, double teta, double throwTime);

        double startVelocity;

        double angle;

        double timeForThrow; //tid for når denne candyen blir kastet

        int price;
        int size;

        double xPositionCandyDouble = 300;
        double yPositionCandyDouble = 500;
        

        void throwCandy(double v0, double teta, double g, int t);

        virtual void consume();

        int makeCandyXPosInt();
        int makeCandyYPosInt();

};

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
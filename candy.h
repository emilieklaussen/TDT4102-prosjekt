#pragma once
#include <chrono>

//enum class Preferance{Caramel, Chocolate, Celery, Liqorice};

class Candy{
    public:
        // konstruktør
        virtual void consume();
        int getPrice();
        int getSize();

        int price;
        int size;

        double xPositionCandy;
        double yPositionCandy;
        

        void throwCandy(double v0, double teta, double g, std::chrono::duration<double> t);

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
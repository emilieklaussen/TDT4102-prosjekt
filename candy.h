#pragma once

//enum class Preferance{Caramel, Chocolate, Celery, Liqorice};

class Candy{
    public:
        // konstruktør
        virtual void consume();
        int getPrice();
        int getSize();

        int price;
        int size;

        float candyPositionX;
        float candyPositionY;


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
#pragma once

//enum class Preferance{Caramel, Chocolate, Celery, Liqorice};

class Candy{
    public:
        // konstruktør
        virtual void consume();
        int getPrice();
        int getSize();

    private:
        int price;
        int size;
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




/*
class Animal {
    public:
        virtual void sound() {
            cout << "Animal makes a sound\n";
        }
    };
    
    class Dog : public Animal {
    public:
        void sound() override {  // Correct override
            cout << "Dog barks\n";
        }
    };*/

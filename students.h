#pragma once

// Må ha en klasse med studenter

enum class Status{Raised, Idle, Unhappy};
enum class Preferance{Liqorice, Orange, Choclate, Celery};


class Student{
    public:
        Status status = Status::Idle;
        //TDT4102::Point{x,y}
        Student();        //konstruktør, initilisere posisjon, eagerness, preferance,

        //Point getPositon();
        void setPosisition();
        bool giveCandy(); //skal gi goderi til student, returnere om det funka, skal endre status fra Raised eller fra unhappy til Idle
        double eagerness; //hvor ofte student rekker opp hånd (tall mellom 0 og 1)
        Status raisehand(); //får student til å rekke opp hånd
        
        int timer; //hvor lenge man gidder å holde hånda oppe
        int timerToUnhappy; //hvor lang tid det tar før student er ufornøyd

};

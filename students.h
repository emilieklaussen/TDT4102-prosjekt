#pragma once
#include "AnimationWindow.h"
#include <iostream> 

// Må ha en klasse med studenter

enum class Status{Raised, Idle, Unhappy};
enum class Preferance{Liqorice, Orange, Choclate, Celery};


class Student{
    public:
        Student(
            double lowerboundDifficulty,
             double upperboudDifficulty,
                TDT4102::Point position,
                    int zPosition);        //konstruktør, initilisere posisjon, eagerness, preferance,


        bool giveCandy(); //skal gi goderi til student, returnere om det funka, skal endre status fra Raised eller fra unhappy til Idle

        Status status = Status::Idle;  //status skal starte som idle

        void changeStatus(std::chrono::duration<double> delta_time); //endrer status over tid


        TDT4102::Point placement; //plassering
        int placementZ; //plassering av z koordinat


        double eagerness; //rate i eksponensialfordeling

        double timeToHandDown = 5; //time left on handraising
        double timeToAngryFace = 5; //time left until angry
        double timeToRaisedHand;

        //get og set funksjoner:

        Status& getStatus(); //gir statusen til studenten
        double& getTimeToHandDown();




        //lage en operator som kan printe student-objekter, tror jeg må bruke friend og putten den utenfor, vet ikke hvorfor, finn ut av det :)

        friend std::ostream& operator<<(std::ostream& os,const Student student){ //const fordi student ikke skal endres på
            std::cout << "Status: " << static_cast<int>(student.status) <<" // Raised = 0, Idle = 1, Unhappy = 2" << std::endl;
            std::cout << "Position: " << student.placement.x << "," << student.placement.y << std::endl;
            std::cout << "Time until student will raise hand: " << student.timeToRaisedHand << std::endl;
            std::cout << "Time to angry face: " << student.timeToAngryFace << std::endl;
            std::cout << "Time to hand down: " << student.timeToHandDown << std::endl;
            std::cout << "Z Position: " << student.placementZ << std::endl;
            return os;

        }
    

};

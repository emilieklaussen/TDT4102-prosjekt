#pragma once
#include "AnimationWindow.h"
#include <iostream> 

// Må ha en klasse med studenter

enum class Status{Raised, Idle, Unhappy, GotCandy};
enum class Preferance{Liqorice, Orange, Choclate, Celery};


class Student{
    public:
        Student(
            double lowerboundDifficulty,
             double upperboudDifficulty,
                TDT4102::Point position,
                    int zPosition,
                        std::string personGender,
                            char personType);        //konstruktør, initilisere posisjon, eagerness, preferance,


        bool gotCandy; //har studenten fått godteri?

        Status status = Status::Idle;  //status skal starte som idle

        void changeStatus(std::chrono::duration<double> delta_time); //endrer status over tid


        TDT4102::Point placement; //plassering
        int placementZ; //plassering av z koordinat


        double eagerness; //rate i eksponensialfordeling

        double timeToHandDown = 20; //time left on handraising
        double timeToAngryFace = 20; //time left until angry
        double timeToRaisedHand;

        double heartTimer = 2;


        std::string gender; //kan være girl eller boy

        char type; // kan være to typer gutt, tre typer jente

    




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

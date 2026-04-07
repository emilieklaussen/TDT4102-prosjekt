#pragma once
#include "students.h"
#include "candy.h"
#include <vector>
#include <string>

//vektor med student, velger tilfeldige tall, sjekker eagerness, over eller under tallet
//finne en bra statisktisk fordeling

class Classroom{
    public:
        Classroom(int numberOfStudents, std::string difficulty);
        ~Classroom(); //fjerner candiesene i candiesVector

        int numberOfStudents;
        std::string difficulty;

        std::vector<Student> studentsVector;

        std::vector<Candy *> candiesVector; //holder pekere til candies
        
        void advance(Candy& candy); //Utvikler klasserommet fram et tidssteg, skal gå gjennom studentene og se om de skal rekke opp hånd

        std::vector<Student>& getStudentVector();

        int xCoordinateTeacher = 500; //denne brukes ikke akkurat nå, men burde nok gjøre det!
        int yCoordinateTeacher = 270; //denne brukes
    
        void moveTeacher(TDT4102::AnimationWindow window); //denne brukes ikke akkurat nå, men burde nok brukes, dens tilsvarende implementasjon ligger i GUI.h

};




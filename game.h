#pragma once
#include "students.h"
#include "candy.h"
#include <vector>
#include <string>

//vektor med student, velger tilfeldige tall, sjekker eagerness, over eller under tallet
//finne en bra statisktisk fordeling

void fillZPositions(std::vector<int> &zPosition);


class Classroom{
    public:
        Classroom(int numberOfStudents, std::string difficulty);
        ~Classroom(); //fjerner candiesene i candiesVector

        int numberOfStudents;
        std::string difficulty;

        std::vector<Student> studentsVector; //en vektor som holder masse elever

        std::vector<Candy *> candiesVector; //holder pekere til candies

        std::vector<Student>& getStudentVector();

        int xCoordinateTeacher = 500; //denne brukes ikke akkurat nå, men burde nok gjøre det!
        int yCoordinateTeacher = 270; //denne brukes
    
        void moveTeacher(TDT4102::AnimationWindow window); //denne brukes ikke akkurat nå tror jeg

        bool hasCollided(Candy* candy, int uncertainty);  //burde nok være i klasserom klassen
        

};







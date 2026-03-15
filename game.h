#pragma once
#include "students.h"
#include <vector>

//vektor med student, velger tilfeldige tall, sjekker eagerness, over eller under tallet
//finne en bra statisktisk fordeling

class Classroom{
    public:
        //initialisere students
        int totalNumberOfStudents;
        double fillDegree;

        std::vector<Student> studentsVector;
        void advance(); //Utvikler klasserommet fram et tidssteg, skal gå gjennom studentene og se om de skal rekke opp hånd
};




#pragma once
#include "students.h"
#include <vector>
#include <string>

//vektor med student, velger tilfeldige tall, sjekker eagerness, over eller under tallet
//finne en bra statisktisk fordeling

class Classroom{
    public:
        Classroom(int numberOfStudents, std::string difficulty);
        int numberOfStudents;
        std::string difficulty;

        std::vector<Student> studentsVector;
        
        void advance(); //Utvikler klasserommet fram et tidssteg, skal gå gjennom studentene og se om de skal rekke opp hånd

        std::vector<Student>& getStudentVector();
};




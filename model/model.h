#pragma once
#include "students.h"
#include <vector>
#include <string>
#include "teacher.h"


class Classroom{

    //konstruktør som lager stundent, teacher og candy

    Teacher teacher;
    //Candy candy;

    //Candytrajectory throwCandy() kaller på throwcandy i candy returnerer trajectory, kaller på getplayerposisiton()
    //Student checkhitCandy(x,y) returnerer studentet 

    void Moveplayer(int x); //skal bevege læreren

    int x getplayerposition(); //skal gi siste posisjon til læreren så godteriet kastes fra riktig posisjon


    public:
        Classroom(int numberOfStudents, std::string difficulty);
        int numberOfStudents;
        std::string difficulty;

        std::vector<Student> studentsVector;
        
        void advance(); //Utvikler klasserommet fram et tidssteg, skal gå gjennom studentene og se om de skal rekke opp hånd

        std::vector<Student>& getStudentVector();

};
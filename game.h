#pragma once
#include "students.h"
#include "candy.h"
#include "ClassRoomWindow.h"
#include <vector>
#include <string>
#include <random>
#include <fstream>
#include <typeinfo>




// class ClassRoomWindow;

void fillZPositions(std::vector<int> &zPosition);

int readPointsFile(ClassRoomWindow& window);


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

        bool hasCollided(Candy* &candy, int uncertainty, ClassRoomWindow& window); 
        

};









#pragma once
#include "students.h"
#include "candy.h"
#include <vector>
#include <string>
#include <random>
#include <fstream>
#include <typeinfo>



class Gameprogress{ //hadde vært chill å skrive over til denne, vet ikke hvorfor jeg får feilmelding når jeg prøver å bytte ut pointcount fra classroom, oh, det er fordi jeg ikke har laget en instans, kanskje gjør det i main elns?
    public:
        int pointCount = 0;
        bool ownsCarrot = 0;
        bool ownsCaramel = 0;
        

        friend std::istream& operator>>(std::istream& is, Gameprogress& gmp);
        friend std::ostream& operator<<(std::ostream& os, Gameprogress& gmp);
};

void fillZPositions(std::vector<int> &zPosition);

int readPointsFile(Gameprogress& gmp);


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

        bool hasCollided(Candy* &candy, int uncertainty, Gameprogress gmp); 
        

};









#include "game.h"
#include <string>
#include <chrono>
#include "candy.h"



Classroom::Classroom(int numberOfStudents, std::string level) //initialisere et klasserom med studenter
{
    // pass på at to like studenter ikke sitter ved siden av hverandre
    for (int i = 0; i<numberOfStudents; i++){
        Student s{0.05,1,{1,1}}; //eagerness upper og lower bound, position(som ikke brukes akkurat nå)
        Classroom::studentsVector.push_back(s);
        //std::cout << studentsVector.at(i) << std::endl; // PRINTER STUDENTENE I CLASSROOM

    }
}
Classroom::~Classroom()
{
    for(Candy* candy : candiesVector){
        delete candy;

    }
}

std::vector<Student> &Classroom::getStudentVector()
{
    return studentsVector;
}

void Classroom::moveTeacher(TDT4102::AnimationWindow window) //putte dette inn i klassroom.advance?
{

}


void Classroom::advance(Candy& candy) //får studentene til å rekke opp og ned hånda på tilfeldige tidspunker
{
    //start en klokke, det er tiden nå


}


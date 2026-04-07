#include "game.h"
#include <string>
#include <chrono>
#include "candy.h"

std::vector<TDT4102::Point> legalPositions = {
    {420 + 10, 195}, {450 +2, 195}, {480, 195}, {508, 195}, {540, 195}, {560, 195},
    {425, 225}, {449, 225}, {473, 225}, {497, 225}, {521, 225}, {545, 225},
    {410, 255}, {439, 255}, {468, 255}, {497, 255}, {526, 255}, {555, 255},
    {390, 290}, {425, 290}, {460, 290}, {495, 290}, {530, 290}, {565, 290},
    {370, 325}, {411, 325}, {452, 325}, {493, 325}, {534, 325}, {575, 325},
    {355, 360}, {402, 360}, {449, 360}, {496, 360}, {543, 360}, {590, 360}

}; //AIgenerert



Classroom::Classroom(int numberOfStudents, std::string level) //initialisere et klasserom med studenter
{
    // pass på at to like studenter ikke sitter ved siden av hverandre
    for (int i = 0; i<numberOfStudents; i++){
        Student s{0.05,1,{1,1}}; //eagerness upper og lower bound, position(som ikke brukes akkurat nå), burde også ha en type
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

void Classroom::moveTeacher(TDT4102::AnimationWindow window) //brukes ikke??
{

}


void Classroom::advance(Candy& candy) //får studentene til å rekke opp og ned hånda på tilfeldige tidspunker
{
    //start en klokke, det er tiden nå


}





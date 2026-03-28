#include "game.h"
#include <string>
#include <chrono>
#include "candy.h"



Classroom::Classroom(int numberOfStudents, std::string level) //initialisere et klasserom med studenter
{
    // pass på at to like studenter ikke sitter ved siden av hverandre
    for (int i = 0; i<numberOfStudents; i++){
        Student s{0.005,0.01,{1,1}}; //eagerness upper og lower bound, position(som ikke brukes akkurat nå)
        Classroom::studentsVector.push_back(s);
        //std::cout << studentsVector.at(i) << std::endl; // PRINTER STUDENTENE I CLASSROOM

    }
} 

std::vector<Student> &Classroom::getStudentVector()
{
    return studentsVector;
}

void Classroom::moveTeacher(TDT4102::AnimationWindow window) //putte dette inn i klassroom.advance?
{

}


void Classroom::advance() //får studentene til å rekke opp og ned hånda på tilfeldige tidspunker
{
    //start en klokke, det er tiden nå
    auto last_frame = std::chrono::steady_clock::now();
    int gameisrunning = 100;

    Candy candy;

    while(gameisrunning > 0){// finn ut en condition her
        auto current_frame = std::chrono::steady_clock::now();
        // lagre delta_tid siden forrige frame
        std::chrono::duration<double> delta_time = current_frame - last_frame; //noe med .count() her

        candy.throwCandy(5000, 57, 9.81, delta_time);

        for (Student& student : getStudentVector()){ //her må jeg gjøre noe med en referanse tror jeg
            student.changeStatus(delta_time); //endrer status hvis nødvendig
    
        }
        // beveger læreren:
        gameisrunning -= 1;

    } 
}


#include "game.h"
#include <string>
#include <chrono>



Classroom::Classroom(int numberOfStudents, std::string level) //initialisere et klasserom med studenter
{
    // pass på at to like studenter ikke sitter ved siden av hverandre
    for (int i = 0; i<numberOfStudents; i++){
        Student s{0.0000001,00000.1,{1,1}}; //eagerness upper og lower bound, position(som ikke brukes akkurat nå)
        Classroom::studentsVector.push_back(s);
        //std::cout << studentsVector.at(i) << std::endl; // PRINTER STUDENTENE I CLASSROOM

    }
} 

std::vector<Student> &Classroom::getStudentVector()
{
    return studentsVector;
}

/*
syntax:


for (int& element : data_vector) {
            std::cout << element << " ";
        }
            
*/

void Classroom::advance() //får tiden til å gå framover
{
    //std::cout << "Denne printes veldig treigt - hehe, koden min er megaslow" << std::endl;
    //start en klokke, det er tiden nå
    auto last_frame = std::chrono::steady_clock::now();
    int gameisrunning = 100;

    while(gameisrunning > 0){// finn ut en condition her
        auto current_frame = std::chrono::steady_clock::now();
        // lagre delta_tid siden forrige frame
        std::chrono::duration<double> delta_time = current_frame - last_frame; //noe med .count() her

        for (Student& student : getStudentVector()){ //her må jeg gjøre noe med en referanse tror jeg
            student.changeStatus(delta_time); //endrer status hvis nødvendig
            std::cout << student << std::endl; //printer studentene
    
        }

        gameisrunning -= 1;

    } 
}


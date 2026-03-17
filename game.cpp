#include "game.h"
#include <string>
#include <chrono>


// Kastefysikk

// lærer som beveger seg
/*

PROBLEMER I DENNE FILA:
alle studenter inialiseres mes samme startverdi til de skal ta hånda ned


*/



Classroom::Classroom(int numberOfStudents, std::string level) //initialisere et klasserom med studenter
{
    // pass på at to like studenter ikke sitter ved siden av hverandre
    for (int i = 0; i<numberOfStudents; i++){
        Student s{0.1,1,{1,1}};
        Classroom::studentsVector.push_back(s);
        //std::cout << studentsVector.at(i) << std::endl; // PRINTER STUDENTENE I CLASSROOM

    }
} 

void Classroom::advance() //får tiden til å gå framover
{
    //start en klokke, det er tiden nå
    auto last_frame = std::chrono::steady_clock::now();
    int gameisrunning = 10;

    while(gameisrunning > 0){// finn ut en condition her
        auto current_frame = std::chrono::steady_clock::now();
        // lagre delta_tid siden forrige frame
        std::chrono::duration<double> delta_time = current_frame - last_frame; //noe med .count() her

        // sjekke om candy er i lufta og oppdatere posisjon
        //lærer må bevege seg fram og tilbake 
        for (int i = 0; i<studentsVector.size(); i++){
            Student student = studentsVector.at(i);
            student.changeStatus(delta_time); //endrer status hvis nødvendig
                //sjekk om de har blitt truffet av candy ved å sjekke om de har blitt truffet av candy
            std::cout << student << std::endl;
    
            // hvis ja ordne
        }

        gameisrunning -= 1;
            // sjekk om spilleren har putta inn input (f.eks kast eller fikse skjerm elns)

    } 
}

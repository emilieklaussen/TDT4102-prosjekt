#include "game.h"
#include <string>
#include <chrono>
#include "candy.h"


std::vector<TDT4102::Point> legalPositions = { //kun i midten og mange er litt feil
    {420 + 10, 195}, {450 +2, 195}, {480, 195}, {508, 195}, {540, 195}, {560, 195},
    {425, 225}, {449, 225}, {473, 225}, {497, 225}, {521, 225}, {545, 225},
    {410, 255}, {439, 255}, {468, 255}, {497, 255}, {526, 255}, {555, 255},
    {390, 290}, {425, 290}, {460, 290}, {495, 290}, {530, 290}, {565, 290},
    {370, 325}, {411, 325}, {452, 325}, {493, 325}, {534, 325}, {575, 325},
    {355, 360}, {402, 360}, {449, 360}, {496, 360}, {543, 360}, {590, 360}

}; //AIgenerert, burde endres på


std::vector<int> zPositions = {

};

void fillZPositions(std::vector<int> &zPositions){
    for(int i = 0; i<legalPositions.size(); i++){
        auto & [x,y] = legalPositions.at(i); //unpacking i følge internett 
        double z = (750 - y)/13.75;  //VIKTIG Å SJEKKE planeEQUATION FOR Å VITE AT DISSE utrykkene SAMSVARER
        int zint = static_cast<int>(z);

        zPositions.insert(zPositions.begin(),zint);
        
    }
}


Classroom::Classroom(int numberOfStudents, std::string level) //initialisere et klasserom med studenter
{
    fillZPositions(zPositions); //burde absolutt ikke gjøres i konstruktøren
    // pass på at to like studenter ikke sitter ved siden av hverandre
    for (int i = 0; i<numberOfStudents; i++){
        Student s{0.05,0.1,legalPositions.at(i), zPositions.at(i)}; //z positions.at(i) gir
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

bool Classroom::hasCollided(Candy* &candy, int uncertainty) //ta inn en candy eller en peker til en candy, tenk på referanse også
{
    bool zPositionTrue = false;
    bool xPositionTrue = false;
    bool yPositionTrue = false;
    bool raisedTrue = false;
    bool allTrue = false;

    for (int i = 0; i< studentsVector.size(); i++){

        Student student = studentsVector.at(i);
        auto& [xStudent,yStudent] = student.placement;

        raisedTrue = (student.status == Status::Raised) or (student.status == Status::Unhappy); //den kan få godteri hvis sur eller hånd oppe

        if((student.placementZ - uncertainty/2 < candy->zPositionCandyDouble) && (candy->zPositionCandyDouble< student.placementZ + uncertainty/2)){ // z-aksen må ha en annen usikkerhet
            zPositionTrue = true; //hvis betingelsen er sann setter den boolen som true

        };
        if((xStudent - uncertainty < candy->xPositionCandyDouble) && (candy->xPositionCandyDouble < xStudent + uncertainty)){
            xPositionTrue = true;

        };

        if((yStudent - uncertainty*2 < candy->yPositionCandyDouble) && (candy->yPositionCandyDouble < yStudent + uncertainty*2)){
            yPositionTrue = true;

        }

    /*    std::cout <<"Z student: "<< student.placementZ << " Z candy: " << candy->zPositionCandyDouble << std::endl;
    std::cout <<"X student: "<< xStudent << " X candy: " << candy->xPositionCandyDouble << std::endl;
    std::cout <<"Y student: "<< yStudent << " Y candy: " << candy->yPositionCandyDouble << std::endl;
*/

    // HER SKAL FUNKSJONEN ENDRE STATUSEN TIL STUDENTEN DERSOM DEN TOK IMOT ET GODTERI:
    allTrue = zPositionTrue && xPositionTrue && yPositionTrue && raisedTrue;

    if(allTrue){
        allTrue = true;
        std::cout << "nå skal status endres" << std::endl;
        student.status = Status::Idle; 
    }


    }
    std::cout << "zPositionTrue: " << zPositionTrue << std::endl;
    std::cout << "xPositionTrue: " << xPositionTrue << std::endl;
    std::cout << "yPositionTrue: " << yPositionTrue << std::endl;
    std::cout << "raisedTrue: " << raisedTrue << std::endl;

    std::cout << "\thvis jeg traff skal denne bli 1: " << allTrue << "\n" << std::endl;

    // RETURNERER OM GODTERIET TRAFF SOM EN BOOL
    return allTrue;
}






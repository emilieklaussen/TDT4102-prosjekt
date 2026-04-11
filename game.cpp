#include "game.h"
#include <string>
#include <chrono>
#include "candy.h"


std::istream &operator>>(std::istream &is, Gameprogress& gmp)
{
    is >> gmp.pointCount;
    is >> gmp.ownsCaramel;
    is >> gmp.ownsCarrot;

    return is;
}

std::ostream &operator<<(std::ostream &os, Gameprogress& gmp)
{
    os << gmp.pointCount << std::endl;
    os << gmp.ownsCaramel << std::endl;
    os << gmp.ownsCarrot << std::endl;

    return os;
}

int readPointsFile(Gameprogress& gmp){ // Lagrer poengene i fila som medlemsvariabeler til klassen Gameprogress
    std::ifstream inputStream{"points.txt"};

    if (!inputStream) { // Sjekker om strømmen ble åpnet
        std::cout << "Could not open file" << std::endl;
    }

    while(inputStream >> gmp) { // dette fungerer ikke
    }

    return gmp.pointCount;

}




std::vector<TDT4102::Point> legalPositions = {
    {290, 195}, {424, 195}, {480, 195}, {547, 195}, {664, 195}, {740, 195}, 
    {192, 235}, {350, 215}, {445, 235}, {508, 235}, {560, 235}, {868, 215}, 
    {280, 248}, {397, 276}, {464, 277}, {545, 276}, {675, 249}, {812, 249}, 
    {75, 294}, {233, 349-84}, {436, 387-88}, {507, 380-88}, {742, 349-88}, {853, 353-88}, 
    {41, 431-104}, {241, 385-92}, {382, 414-96}, {72, 298-72}, {598, 415-96}, {812, 388-84},
    {169, 423-96}, {463, 454-96}, {514, 454-100}, {618, 220-52}, {797, 421 -100}, {906, 428-108}

}; 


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

    std::vector<std::string> genders = {"girl", "boy"};
    std::vector<char> types = {'A', 'B', 'C'};

    std::random_device rd;

    // pass på at to like studenter ikke sitter ved siden av hverandre?
    for (int i = 0; i<numberOfStudents; i++){
        std::uniform_int_distribution<int> genderChooser(0,1);
        std::uniform_int_distribution<int> typeChooser (0,2);

        int genderint = genderChooser(rd);
        int typeint = typeChooser(rd);

        if (genderint == 1 && typeint == 2){
            typeint = 0;
        } // siden jeg ikke har noen gutt C

        //
        Student s{0.05,0.1,legalPositions.at(i), zPositions.at(i), genders.at(genderint), types.at(typeint)}; //z positions.at(i) gir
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



bool Classroom::hasCollided(Candy* &candy, int uncertainty, Gameprogress gmp) //ta inn en candy eller en peker til en candy, tenk på referanse også
{
  
    for (int i = 0; i< studentsVector.size(); i++){

        bool zPositionTrue = false;
        bool xPositionTrue = false;
        bool yPositionTrue = false;
        bool raisedTrue = false;
        bool allTrue = false;

        Student& student = studentsVector.at(i);
        auto& [xStudent,yStudent] = student.placement;

        raisedTrue = (student.status == Status::Raised) or (student.status == Status::Unhappy); //den kan få godteri hvis sur eller hånd oppe

        if((student.placementZ - uncertainty/7 < candy->zPositionCandyDouble) && (candy->zPositionCandyDouble< student.placementZ + uncertainty/7)){ // z-aksen må ha en annen usikkerhet
            zPositionTrue = true; //hvis betingelsen er sann setter den boolen som true

        };
        if((xStudent - uncertainty < candy->xPositionCandyDouble) && (candy->xPositionCandyDouble < xStudent + uncertainty)){
            xPositionTrue = true;

        };

        if((yStudent - uncertainty < candy->yPositionCandyDouble) && (candy->yPositionCandyDouble < yStudent + uncertainty*2)){
            yPositionTrue = true;

        }

    /*    std::cout <<"Z student: "<< student.placementZ << " Z candy: " << candy->zPositionCandyDouble << std::endl;
    std::cout <<"X student: "<< xStudent << " X candy: " << candy->xPositionCandyDouble << std::endl;
    std::cout <<"Y student: "<< yStudent << " Y candy: " << candy->yPositionCandyDouble << std::endl;
*/

    // HER SKAL FUNKSJONEN ENDRE STATUSEN TIL STUDENTEN DERSOM DEN TOK IMOT ET GODTERI:
        allTrue = zPositionTrue && xPositionTrue && yPositionTrue && raisedTrue;

        if(allTrue){
            //endrer status til student
            std::cout << "nå skal status endres" << std::endl;
            student.status = Status::GotCandy; //denne endres på
            student.gotCandy = true;

            //øker antall poeng i points.txt
            std::filesystem::path fileNamePoints{"points.txt"};
            std::ofstream outputStreamPoints{fileNamePoints};
            gmp.pointCount += 1; 
            outputStreamPoints << gmp;



            return true; //derfor må jeg ha med denne så det forsatt skal fungere å få hjerte
        }

    }

    return false;

}


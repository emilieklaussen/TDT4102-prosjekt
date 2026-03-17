#include "students.h"
#include <random>


Student::Student(
     double lowerboundDifficulty,
      double upperboudDifficulty,
        TDT4102::Point position)
{
    std::random_device rd;

    std::uniform_real_distribution<double> distribDiffeager(lowerboundDifficulty,upperboudDifficulty); //fordeling
    std::uniform_real_distribution<double> distribDiffraised(100,150); // tilfeldige verdier for en initialisert startverdi, kan bruke annen fordeling osv

    eagerness = distribDiffeager(rd);

    placement = position;

    timeToRaisedHand = distribDiffraised(rd); //initilaisert verdi for første runde

}

void Student::changeStatus(std::chrono::duration<double> delta_time) //sjekk om du må ha større grenser på intervallet
{
    if(status == Status::Idle){ 
        std::cout << timeToRaisedHand << std::endl;
        if(timeToRaisedHand < 0){
            status = Status::Raised; //når tiden har gått ut, rekk opp hånd
            std::random_device rd; //trekk en ny eksponentialfordeling
            std::exponential_distribution<double> distExp(eagerness); //finn riktig måte for dette
    
            timeToRaisedHand = distExp(rd); //ny verdi for samme greie
        }else{
            timeToRaisedHand -= delta_time.count(); //litt usikker på hva .count betyr, bare har sett det, må finne ut
        }

    } else if(status == Status::Raised){
        timeToAngryFace -= delta_time.count();
        if (timeToAngryFace < 0){
            status = Status::Unhappy;
            timeToAngryFace = 25;

        }

    } else if(status == Status::Unhappy){
        timeToHandDown -= delta_time.count();
        if (timeToHandDown < 0){
            status = Status::Idle;
            timeToHandDown = 50; //hadde vært nice å ikke måtte endre overalt

        }

    }
   
    //basert på godteri
}

Status& Student::getStatus() //akkurat nå er denne unødvendig fordi status er en public medlemsvariabel, men den blir brukt 1 gang
{
    return status;
}

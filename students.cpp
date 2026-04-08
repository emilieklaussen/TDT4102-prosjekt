#include "students.h"
#include <random>


Student::Student(
     double lowerboundDifficulty,
      double upperboudDifficulty,
        TDT4102::Point position,
            int zPosition)
{

    std::random_device rd;

    std::uniform_real_distribution<double> distribDiffeager(lowerboundDifficulty,upperboudDifficulty); //fordeling for grensene for lambda

    eagerness = distribDiffeager(rd);

    std::exponential_distribution<double> distExp(eagerness); // kan være noe trøbbel her

    placement = position;
    placementZ = zPosition;

    timeToRaisedHand = distExp(rd);

}

void Student::changeStatus(std::chrono::duration<double> delta_time) //sjekk om du må ha større grenser på intervallet
{
    if(status == Status::Idle){ 
        if(gotCandy){
            
        }
        else{
            if(timeToRaisedHand < 0){
                status = Status::Raised; //når tiden har gått ut, rekk opp hånd
                std::random_device rd; //trekk en ny eksponentialfordeling
                std::exponential_distribution<double> distExp(eagerness); // kan være noe trøbbel her
        
                timeToRaisedHand = distExp(rd); //ny verdi for samme greie
            }else{
                timeToRaisedHand -= delta_time.count(); //litt usikker på hva .count betyr, bare har sett det, må finne ut
                //std::cout << "time to raised hand:" << timeToRaisedHand << std::endl;
            }
        }

    } else if(status == Status::Raised){
        timeToAngryFace -= delta_time.count();
        //std::cout << "time to angry face:" << timeToAngryFace << std::endl;
        if (timeToAngryFace < 0){
            status = Status::Unhappy;
            timeToAngryFace = 20;

        }

    } else if(status == Status::Unhappy){
        timeToHandDown -= delta_time.count();
        if (timeToHandDown < 0){
            status = Status::Idle;
            timeToHandDown = 20; //hadde vært nice å ikke måtte endre overalt

        }

    }
   
    //basert på godteri
}

Status& Student::getStatus() //akkurat nå er denne unødvendig fordi status er en public medlemsvariabel, men den blir brukt 1 gang
{
    return status;
}

// #include "std_lib_facilities.h"
#include "GUI.h"
//#include "game.h"




int main() {

    //Teste classroom:, nyttig å lage en operator for å kunne printe studenter

    int test = 0;

    ClassRoomWindow window;

    Classroom klasserom1(36, "lett");

    //

    //drawpicture burde ta inn et klasserom

    test = readPointsFile(window);
    
    drawpicture(klasserom1, window);





    return 0;
}


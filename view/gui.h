#include "AnimationWindow.h"

class GUI{
    TDT4102::AnimationWindow window;

    //draw backround:

    int imageWidth = 1000; //bakgrunn
    int imageHeight = 750; //disse må fikses så det ikke er whitespace
    TDT4102::Point topLeftCorner {0, 0};

    //double heightratiostudent;
    void drawBackround();
    void drawStudents();
    void drawTeacher();
    void drawCandy();
    
    void simulateTrajectory();





};
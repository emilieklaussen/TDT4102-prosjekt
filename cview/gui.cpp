#include "gui.h"


//konstante greier:
struct PointDouble{
    double x;
    double y;
};

std::vector<TDT4102::Point> legalPositions = {
    {420, 195+59-15}, {450, 195+59-15}, {480, 195+59-15}, {508, 195+59-15}, {540, 195+59-15}, {560, 195+59-15},
    {425, 225-70}, {449, 225-70}, {473, 225-70}, {497, 225-70}, {521, 225-70}, {545, 225-70},
    {410, 255}, {439, 255}, {468, 255}, {497, 255}, {526, 255}, {555, 255},
    {390, 290}, {425, 290}, {460, 290}, {495, 290}, {530, 290}, {565, 290},
    {370, 325}, {411, 325}, {452, 325}, {493, 325}, {534, 325}, {575, 325},
    {355, 360}, {402, 360}, {449, 360}, {496, 360}, {543, 360}, {590, 360}

};

std::vector<int> studentWitdths = 
{
    30, 30, 30, 30, 30, 30,
    32, 32, 32, 32, 32, 32,
    26, 26, 26, 26, 26, 26,
    32, 32, 32, 32, 32, 32,
    38, 38, 38, 38, 38, 38, 
    45, 45, 45, 45, 45, 45
 
};


std::vector<int> studentHeights; // for i in studentWidths gang en konstant med tallet og få en ny vektorliste



void GUI::drawBackround()
{
    TDT4102::Image backround("view/images/Backround.png");
    window.draw_image(topLeftCorner, backround, imageWidth, imageHeight);
}

void GUI::drawStudents()
{
    for (int i = 0; i<klasserom.getStudentVector().size(); i++){

        Student student = klasserom.getStudentVector().at(i); //husk at GUI ikke skal snakke med model, så klasseromvektoren må fåes på en annen måte
        if (student.status == Status::Idle){
            TDT4102::Image boy("images/bulk-image-crop/idlegirl2.png");
            window.draw_image(legalPositions.at(i), boy, studentWitdths.at(i), studentHeights.at(i));
        } else if (student.status == Status::Raised){
            TDT4102::Image boy("images/bulk-image-crop/raisedgirl2.png");
            window.draw_image(legalPositions.at(i), boy, studentWitdths.at(i), studentHeights.at(i));
        } else if (student.status == Status::Unhappy){
            TDT4102::Image boy("images/bulk-image-crop/unhappy girl2.png");
            window.draw_image(legalPositions.at(i), boy, studentWitdths.at(i), studentHeights.at(i));
        }

        
    }

}

void GUI::drawEverything()
{    
    while(!window.should_close()){

        //Koordinater for musepeker, nyttig underveis
        TDT4102::Point mouseCoordinates = window.get_mouse_coordinates();
        std::string coordinateText = std::to_string(mouseCoordinates.x) + ", " + std::to_string(mouseCoordinates.y);
        window.draw_text(mouseCoordinates, coordinateText);

        //må finne en måte å få tiden til å gå framover, før hadde jeg klasserom.advance (men gui skal ikke snakke med model)


        drawBackround();
        drawStudents();
        drawTeacher();
        drawCandy();
        
        simulateTrajectory();

        window.next_frame();
}


        klasserom.advance();



        // Tegne og bevege læreren (dette burde også puttes i en funksjon hehe):


        if(rightArrowPressed){ //hadde først while her
            xCoordinateTeacher += 10;
        } 
    
        if(leftArrowPressed){
            xCoordinateTeacher -= 10;
        }

        TDT4102::Image bart("/Users/emiliekristinnygard/Documents/C++/Prosjekt/images/teacherbetter.png");

        window.draw_image({xCoordinateTeacher, klasserom.yCoordinateTeacher},bart ,imageWidthTeacher ,imageHeightTeacher);

        

    }

}
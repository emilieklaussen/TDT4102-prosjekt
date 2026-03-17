#include "GUI.h" 
#include "students.h"
#include "game.h"

void drawpicture(Classroom klasserom) {
    TDT4102::AnimationWindow window;

    //tegne bakgrunn:
    TDT4102::Image backround("images/students/backround/Classroom_picture.png");

        // tegne studenter;

    std::vector<TDT4102::Point> positionVector; 
    /*    lage en posisjon for hver student - 
    dette burde finjusteres (tenke på hvor denne skal plasseres f.eks, hver student
    har jo en posisjon i klassen sin, så dette kan plasseres et helt annet sted), f.eks kan 
    man bare hente ut den ferdige posisjonen til hver student*/

    TDT4102::Image boy("images/students/boyidle.png");


    while(!window.should_close()) {
        TDT4102::Point mouseCoordinates = window.get_mouse_coordinates();
        std::string coordinateText = std::to_string(mouseCoordinates.x) + ", " + std::to_string(mouseCoordinates.y);
        window.draw_text(mouseCoordinates, coordinateText);

        klasserom.advance();

        TDT4102::Point topLeftCorner {0, 0};
        int imageWidth = 1000;
        int imageHeight = 800; //disse må fikses så det ikke er whitespace

        int imageWidthStudent = 150;
        int imageHeightStudent = 100;

        window.draw_image(topLeftCorner, backround, imageWidth, imageHeight);
        for (int i = 0; i<klasserom.getStudentVector().size(); i++){
            //midlertidig posisjon:
            int x = i*100;
            int y = i*100;
            TDT4102::Point position = {x,y};
            positionVector.push_back(position);

            //logikk for tegning
            Student student = klasserom.getStudentVector().at(i);
            if (student.status == Status::Idle){
                TDT4102::Image boy("images/students/idlegirl2.png");
                window.draw_image(positionVector.at(i), boy, imageWidthStudent, imageHeightStudent);
            } else if (student.status == Status::Raised){
                std::cout << "Denne if sjekken utføres, så noen studenter har faktsik status Raised, og klasserommet går fram i tid" << std::endl;
                TDT4102::Image boy("images/students/raisedgirl2.png");
                window.draw_image(positionVector.at(i), boy, imageWidthStudent, imageHeightStudent);
            } else if (student.status == Status::Unhappy){
                TDT4102::Image boy("images/students/unhappy girl2.png");
                window.draw_image(positionVector.at(i), boy, imageWidthStudent, imageHeightStudent);
            }



            //tegning:
            
        }
        
        window.next_frame();
    }

}
#include "GUI.h" 
#include "students.h"
#include "game.h"
#include "candy.h"
#include "teacher.h"

TDT4102::Image candy1("images/candy1.png");

// konstanter for bildene:
int imageWidth = 1000; //bakgrunn
int imageHeight = 750; //disse må fikses så det ikke er whitespace

int imageWidthStudent = 55; //disse skal variere og ikke være konstante
int imageHeightStudent = 100;

int imageWidthTeacher = 120;
int imageHeightTeacher = static_cast<int>(3.5*imageWidthTeacher);

//Vektor med lovlige posisjoner for studenter:

//Datatype som kan holde doubles, siden TDT4102 bare har ints;

struct PointDouble{
    double x;
    double y;
};

std::vector<TDT4102::Point> legalPositions = {
    {420 + 10, 195}, {450 +2, 195}, {480, 195}, {508, 195}, {540, 195}, {560, 195},
    {425, 225}, {449, 225}, {473, 225}, {497, 225}, {521, 225}, {545, 225},
    {410, 255}, {439, 255}, {468, 255}, {497, 255}, {526, 255}, {555, 255},
    {390, 290}, {425, 290}, {460, 290}, {495, 290}, {530, 290}, {565, 290},
    {370, 325}, {411, 325}, {452, 325}, {493, 325}, {534, 325}, {575, 325},
    {355, 360}, {402, 360}, {449, 360}, {496, 360}, {543, 360}, {590, 360}

}; //AIgenerert

std::vector<int> studentWitdths = 
{
    30, 30, 30, 30, 30, 30,
    32, 32, 32, 32, 32, 32,
    26, 26, 26, 26, 26, 26,
    32, 32, 32, 32, 32, 32,
    38, 38, 38, 38, 38, 38, 
    45, 45, 45, 45, 45, 45
 
}; //AIgenerert


std::vector<int> studentHeights = //burde være 2 av studentWitdths
{
    60, 60, 60, 60, 60, 60,
    60, 60, 60, 60, 60, 60,
    52, 52, 52, 52, 52, 52,
    64, 64, 64, 64, 64, 64,
    76, 76, 76, 76, 76, 76, 
    90, 90, 90, 90, 90, 90

};

Teacher teacher;

bool enterPressed = false;


void drawpicture(Classroom klasserom) {
    TDT4102::AnimationWindow window;

    //tegne bakgrunn:
    TDT4102::Image backround("images/Backround.png");

        // tegne studenter;

    std::vector<TDT4102::Point> positionVector; 
    /*    lage en posisjon for hver student - 
    dette burde finjusteres (tenke på hvor denne skal plasseres f.eks, hver student
    har jo en posisjon i klassen sin, så dette kan plasseres et helt annet sted), f.eks kan 
    man bare hente ut den ferdige posisjonen til hver student*/

    TDT4102::Image boy("images/bulk-image-crop/girlidle.png");

    auto last_frame = std::chrono::steady_clock::now();

    double total_game_time = 0;


    while(!window.should_close()) {

        /// TING SOM HANDLER OM TIDSUTVIKLING

        auto current_frame = std::chrono::steady_clock::now();

        std::chrono::duration<double> delta_time = current_frame - last_frame; //tid fra forrige frame 

        last_frame = current_frame;

        total_game_time += delta_time.count();


        //std::cout << total_game_time << std::endl;
        //std::cout << "tid mellom hver loop:"<< delta_time.count() << std::endl;

        // GÅR GJENNOM STUDENTENE OG ENDRER STATUS

        for (Student& student : klasserom.getStudentVector()){ 
            student.changeStatus(delta_time); 
        }


        // TEGNE MUS OG BAKGRUNNSBILDE


        TDT4102::Point mouseCoordinates = window.get_mouse_coordinates();
        std::string coordinateText = std::to_string(mouseCoordinates.x) + ", " + std::to_string(mouseCoordinates.y);
        window.draw_text(mouseCoordinates, coordinateText);

        TDT4102::Point topLeftCorner {0, 0};


        window.draw_image(topLeftCorner, backround, imageWidth, imageHeight);
        for (int i = 0; i<klasserom.getStudentVector().size(); i++){

            //LOGIKK FOR TEGNING AV STUDENTER
            Student student = klasserom.getStudentVector().at(i);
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




        // KASTE EN CANDY NÅR ENTER TRYKKES

        bool lastEnterPress = enterPressed;

        enterPressed = window.is_key_down(KeyboardKey::ENTER);

        // BAKGRUNNSREKTANGEL FOR FARTSVISNING:
        int widthRectangle = 50;
        int heightRectangle = 100;

        TDT4102::Point positionRectangle = {930,640};

        window.draw_rectangle(positionRectangle, widthRectangle , heightRectangle, TDT4102::Color::black);

        if (enterPressed){ // DENNE ER KUN FOR TEGNING AV REKTANGEL (burde lage funksjon som heter draw speedboks elns)
            double startSpeed = chargeSpeed(total_game_time, heightRectangle);
            int startSpeedint = static_cast<int>(startSpeed); //gjør startspeeden til int for tegning av boks
            window.draw_rectangle(positionRectangle, widthRectangle, startSpeedint, TDT4102::Color::red);
        }

        if(lastEnterPress and not enterPressed){ // kaster når enter ikke lenger er nede (unngår mange candies)
            double throwTime = total_game_time;
            double startSpeed = chargeSpeed(total_game_time, 250); // farten avhenger av hvor lenge man har holdt nede, A er en konstant
            klasserom.candiesVector.push_back(new Candy(startSpeed, 3, throwTime, teacher.x, teacher.y)); //allokerer minne til en candy


        }
        for(Candy* candy : klasserom.candiesVector){
            candy->throwCandy(candy->startVelocity,3.14156/2-0.1, 0., 50, total_game_time);
            double size = static_cast<int>(std::atan(1/(0.66+ candy->zPositionCandyDouble*1/12))*70);
            

            window.draw_image({candy->makeCandyXPosInt(), candy->makeCandyYPosInt()}, candy1, size, size);
            //std::cout << candy->yPositionCandyDouble << std::endl;
            //std::cout << candy->makeCandyYPosInt() << std::endl;
            //std::cout << total_game_time << std::endl;
            
        }

        

        // TEGNE OG BEVEGE LÆREREN:
        bool rightArrowPressed = window.is_key_down(KeyboardKey::RIGHT); //kan hende disse burde være i klassen
        bool leftArrowPressed = window.is_key_down(KeyboardKey::LEFT);


        if(rightArrowPressed){
            if(teacher.x == imageWidth - imageWidthTeacher){
                teacher.x += 0;
            } else {
                teacher.x += 10;
            }
        } 
    
        if(leftArrowPressed){
            if (teacher.x == 0){
                teacher.x -= 0;
            } else {
                teacher.x -= 10;
            }
        }


        TDT4102::Image bart("/Users/emiliekristinnygard/Documents/C++/Prosjekt/images/teacherbetter.png");

        window.draw_image({teacher.x, klasserom.yCoordinateTeacher}, bart , imageWidthTeacher ,imageHeightTeacher);

    
        
        window.next_frame();
    }

}
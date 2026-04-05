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

int imageWidthTeacher = 150;
int imageHeightTeacher = 4*imageWidthTeacher;

//Vektor med lovlige posisjoner for studenter:

//Datatype som kan holde doubles, siden TDT4102 bare har ints;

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

}; //AI generert

std::vector<int> studentWitdths = 
{
    30, 30, 30, 30, 30, 30,
    32, 32, 32, 32, 32, 32,
    26, 26, 26, 26, 26, 26,
    32, 32, 32, 32, 32, 32,
    38, 38, 38, 38, 38, 38, 
    45, 45, 45, 45, 45, 45
 
}; //AI generert


std::vector<int> studentHeights = 
{
    52, 52, 52, 52, 52, 52,
    63, 63, 63, 63, 63, 63,
    26, 26, 26, 26, 26, 26,
    32, 32, 32, 32, 32, 32,
    38, 38, 38, 38, 38, 38, 
    45, 45, 45, 45, 45, 45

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

        // TEGNE OG BEVEGE LÆREREN:
        bool rightArrowPressed = window.is_key_down(KeyboardKey::RIGHT); //kan hende disse burde være i klassen
        bool leftArrowPressed = window.is_key_down(KeyboardKey::LEFT);


        if(rightArrowPressed){
            teacher.x += 10;
        } 
    
        if(leftArrowPressed){
            teacher.x -= 10;
        }


        TDT4102::Image bart("/Users/emiliekristinnygard/Documents/C++/Prosjekt/images/teacherbetter.png");

        window.draw_image({teacher.x, klasserom.yCoordinateTeacher}, bart , imageWidthTeacher ,imageHeightTeacher);


        // KASTE EN CANDY NÅR ENTER TRYKKES

        bool lastEnterPress = enterPressed;

        enterPressed = window.is_key_down(KeyboardKey::ENTER);


        if(lastEnterPress and not enterPressed){ // kaster når enter ikke lenger er nede (unngår mange candies)
            double throwTime = total_game_time;
            klasserom.candiesVector.push_back(new Candy(5, 0.4, throwTime, teacher.x)); //allokerer minne til en candy
        }
        for(Candy* candy : klasserom.candiesVector){
            candy->throwCandy(5,0.57, 0.1, 15, total_game_time);
            double size = static_cast<int>(std::atan(1/(0.66+ candy->zPositionCandyDouble))*70);
            

            window.draw_image({candy->makeCandyXPosInt(), candy->makeCandyYPosInt()}, candy1, size, size);
            std::cout << candy->yPositionCandyDouble << std::endl;
            std::cout << candy->makeCandyYPosInt() << std::endl;
            //std::cout << total_game_time << std::endl;
            
        }


        







    
        
        window.next_frame();
    }

}
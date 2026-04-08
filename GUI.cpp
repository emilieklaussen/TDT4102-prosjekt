#include "GUI.h" 
#include "students.h"
#include "game.h"
#include "candy.h"
#include "teacher.h"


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

std::vector<int> studentWitdths = 
{
    30, 30, 30, 30, 30, 30,
    32, 32, 32, 32, 32, 32,
    36, 36, 36, 36, 36, 36,
    48, 41, 42, 44, 44, 44,
    48, 42, 42, 44, 46, 46, 
    45, 45, 45, 45, 45, 45
 
};


std::vector<int> studentHeights = //burde være 2 av studentWitdths
{
    60, 60, 60, 60, 60, 60,
    60, 60, 60, 60, 60, 60,
    72, 72, 72, 72, 72, 72,
    96, 82, 84, 88, 88, 88,
    96, 84, 84, 84, 84, 84, 
    90, 90, 90, 90, 90, 90

};

Teacher teacher;

bool enterPressed = false;


void drawpicture(Classroom klasserom) {
    TDT4102::AnimationWindow window;

    //tegne bakgrunn:
    TDT4102::Image backround("images/Backround.png");
    TDT4102::Image candy1("images/candy1.png");

        // tegne studenter;

    std::vector<TDT4102::Point> positionVector; 
    /*    lage en posisjon for hver student - 
    dette burde finjusteres (tenke på hvor denne skal plasseres f.eks, hver student
    har jo en posisjon i klassen sin, så dette kan plasseres et helt annet sted), f.eks kan 
    man bare hente ut den ferdige posisjonen til hver student*/

    TDT4102::Image boy("images/bulk-image-crop/girlidle.png");
    TDT4102::Image heart("images/Heart.png");

    auto last_frame = std::chrono::steady_clock::now();

    double total_game_time = 0;

    double heart_timer = 0;


    while(!window.should_close()) {

        /// TING SOM HANDLER OM TIDSUTVIKLING

        auto current_frame = std::chrono::steady_clock::now();

        std::chrono::duration<double> delta_time = current_frame - last_frame; //tid fra forrige frame 

        last_frame = current_frame;

        total_game_time += delta_time.count();


        //std::cout << total_game_time << std::endl;
        //std::cout << "tid mellom hver loop:"<< delta_time.count() << std::endl;


        // TEGNE MUS OG BAKGRUNNSBILDE


        TDT4102::Point mouseCoordinates = window.get_mouse_coordinates();
        std::string coordinateText = "    " + std::to_string(mouseCoordinates.x) + ", " + std::to_string(mouseCoordinates.y);
        window.draw_text(mouseCoordinates, coordinateText);

        TDT4102::Point topLeftCorner {0, 0};
        window.draw_image(topLeftCorner, backround, imageWidth, imageHeight);

        // KJØPE NYE CANDIES


        // GÅR GJENNOM STUDENTENE OG ENDRER STATUS

        for (Student& student : klasserom.studentsVector){ 
            student.changeStatus(delta_time); 
        }

        for (int i = 0; i<klasserom.studentsVector.size(); i++){
            Student& student = klasserom.studentsVector.at(i); //her var det ikke referanse tidligere
            Status status = student.status; 
            std::string statusstring;

            if (student.status == Status::Idle){
                statusstring = "idle";

            } else if (student.status == Status::Raised){
                statusstring = "raised";


            } else if (student.status == Status::Unhappy){
                statusstring = "angry";

            }

            std::string gender = student.gender;
            char type = student.type; //husk at du ikke har en C gutt, disse kan være tomme stoler?

            if(gender == "boy" and type == 'C'){
                //Do nothing, får forhåpentligvis noen tomme plasser av å gjøre dette (men som kanskje likevel har en status, så må faktisk tegne noen her, hvis ikke kan man kaste godteri til lufta)

            } else{
                TDT4102::Image persondrawn("images/bulk-image-crop/"+gender+type+statusstring+".png");

                window.draw_image(student.placement, persondrawn, studentWitdths.at(i), studentHeights.at(i));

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

        if (enterPressed){ 
            double startSpeed = chargeSpeed(total_game_time, heightRectangle);
            int startSpeedint = static_cast<int>(startSpeed); //gjør startspeeden til int for tegning av boks
            window.draw_rectangle(positionRectangle, widthRectangle, - startSpeedint, TDT4102::Color::red);
        }

        if(lastEnterPress and not enterPressed){ // kaster når enter ikke lenger er nede (unngår mange candies)
            double throwTime = total_game_time;
            double startSpeed = chargeSpeed(total_game_time, 250); // farten avhenger av hvor lenge man har holdt nede, A er en konstant
            klasserom.candiesVector.push_back(new Candy(startSpeed, 3, throwTime, teacher.x, teacher.y)); //allokerer minne til en candy

        }



        for(int i = 0; i<klasserom.candiesVector.size(); i++){
            Candy* candy = klasserom.candiesVector.at(i);
            candy->throwCandy(candy->startVelocity,3.14156/2-0.1, 0., 60, total_game_time);
            double size = static_cast<int>(std::atan(1/(0.66+ candy->zPositionCandyDouble*1/13))*70); //originalt 0.66

            if (klasserom.hasCollided(candy, 50)){ // candy er en peker, men funksjonen har ikke koordinatene til candiet
                std::cout << "gratulerer!!" << std::endl;
                heart_timer = 5;
            }

            bool aboveFloor = zAboveFloor(candy->xPositionCandyDouble, candy->yPositionCandyDouble, candy->zPositionCandyDouble);
            if (!aboveFloor){
                delete candy;
                klasserom.candiesVector.erase(klasserom.candiesVector.begin() + i);
            }

            window.draw_image({candy->makeCandyXPosInt(), candy->makeCandyYPosInt()}, candy1, size, size);
            //std::cout << candy->yPositionCandyDouble << std::endl;
            //std::cout << candy->makeCandyYPosInt() << std::endl;
            //std::cout << total_game_time << std::endl;

            //SJEKKER OM CANDY HAR KOLLIDERT MED NOEN
            
        }

        // Handle heart showing
        if (heart_timer > 0){
            heart_timer-= delta_time.count();
            window.draw_image({100,100}, heart, 100,100);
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
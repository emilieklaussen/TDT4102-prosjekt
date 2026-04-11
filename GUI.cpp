#include "GUI.h" 
#include "students.h"
#include "game.h"
#include "candy.h"
#include "teacher.h"


int imageWidth = 1000; //bakgrunn
int imageHeight = 750; //disse må fikses så det ikke er whitespace

int imageWidthStudent = 55; //disse skal variere og ikke være konstante
int imageHeightStudent = 100;

int imageWidthTeacher = 120;
int imageHeightTeacher = static_cast<int>(3.5*imageWidthTeacher);


ClassRoomWindow::ClassRoomWindow()
    : AnimationWindow(50, 50, 1500, 768, "Classroom"), 
    openStore{{922, 10}, 75, 50, "Store"}, 
    closeStore{{922,10}, 75, 50, "Close"},
    buyCarrot{{922,100}, 75, 50, "Buy"},
    buyCandySwirl{{922,215}, 75, 50, "Buy"}


    {
    // Here we convert the class method to a void function
    // by binding this instance of the class to the function
    openStore.setCallback(std::bind(&ClassRoomWindow::CallbackFunctionOpenStore, this));
    closeStore.setCallback(std::bind(&ClassRoomWindow::CallbackFunctionCloseStore, this));
    buyCarrot.setCallback(std::bind(&ClassRoomWindow::CallbackFunctionBuyCarrot, this));
    buyCandySwirl.setCallback(std::bind(&ClassRoomWindow::CallbackFunctionBuyCandySwirl, this));


    add(openStore);
    add(closeStore);

    add(buyCarrot);
    add(buyCandySwirl);

    if (StoreIsOpen){
        closeStore.setVisible(true);
    } else{
        closeStore.setVisible(false);
    }
}

void ClassRoomWindow::CallbackFunctionOpenStore()
{
    StoreIsOpen = true;
    timeForOpenWindow = 50;
}

void ClassRoomWindow::CallbackFunctionCloseStore()
{
    StoreIsOpen = false;
    timeForOpenWindow = 0;

}

void ClassRoomWindow::CallbackFunctionBuyCarrot()
{
    if (!CarrotAvailable && money > 10){//la oss si at prisen er 100, dette kan godt endres på
        CarrotAvailable = true;
        money -=10;
    }
}

void ClassRoomWindow::CallbackFunctionBuyCandySwirl()
{
    //trekk fra penger
}


// konstanter for bildene:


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
    52, 48, 48, 36, 48, 46, 
    48, 48, 50, 28, 50, 54
 
};


std::vector<int> studentHeights = //burde være 2 av studentWitdths
{
    60, 60, 60, 60, 60, 60,
    60, 60, 60, 60, 60, 60,
    72, 72, 72, 72, 72, 72,
    96, 82, 84, 88, 88, 88,
    104, 92, 96, 72, 96, 84, 
    96, 96, 100, 52, 100, 108

};

Teacher teacher;

bool enterPressed = false;





void drawpicture(Classroom klasserom) {
    Gameprogress gmp;
    TDT4102::Image backround("images/Backround.png");
    ClassRoomWindow window;

    TDT4102::Point topLeftCorner {0, 0};
    


    //tegne bakgrunn:
    TDT4102::Image candy1("images/candy1.png");

        // tegne studenter;

    std::vector<TDT4102::Point> positionVector; 
    /*    lage en posisjon for hver student - 
    dette burde finjusteres (tenke på hvor denne skal plasseres f.eks, hver student
    har jo en posisjon i klassen sin, så dette kan plasseres et helt annet sted), f.eks kan 
    man bare hente ut den ferdige posisjonen til hver student*/

    TDT4102::Image boy("images/bulk-image-crop/girlidle.png");
    TDT4102::Image heart("images/Heart.png");
    TDT4102::Image points("images/Points.png");
    TDT4102::Image multiplication("images/multiplication.png");
    TDT4102::Image store("images/store.png");
    TDT4102::Image meny("images/Meny.png");
    TDT4102::Image carrot("images/Carrot.png");
    TDT4102::Image butikk("images/Butikk.png");
    TDT4102::Image candyswirl("images/Candyswirl.png");
    TDT4102::Image hanginglock("images/Hengelås.png");

    auto last_frame = std::chrono::steady_clock::now();

    double total_game_time = 0;

    //Poengoversikt:

    int points_int = readPointsFile(gmp);
    std::string buttonLabel = std::to_string(gmp.pointCount);
    TDT4102::Button button {{80,29}, 37, 35, buttonLabel};
    button.setButtonColor(TDT4102::Color::white);
    button.setLabelColor(TDT4102::Color::black);
    button.setButtonColorBorder(TDT4102::Color::white);
    window.add(button);




    while(!window.should_close()) {
        window.draw_image(topLeftCorner, backround, imageWidth, imageHeight);



        /// TING SOM HANDLER OM TIDSUTVIKLING

        auto current_frame = std::chrono::steady_clock::now();

        std::chrono::duration<double> delta_time = current_frame - last_frame; //tid fra forrige frame 

        last_frame = current_frame;

        total_game_time += delta_time.count();


        // TEGNE MUS og koordinater
        TDT4102::Point mouseCoordinates = window.get_mouse_coordinates();
        std::string coordinateText = "    " + std::to_string(mouseCoordinates.x) + ", " + std::to_string(mouseCoordinates.y);
        window.draw_text({mouseCoordinates.x + 20, mouseCoordinates.y + 20 }, coordinateText);
           



        // POENGOVERSIKT - bruker en knapp for å vise poengene fordi den har flere fargevalg og har runde kanter

        int points_int = readPointsFile(gmp);
        std::string buttonLabel = std::to_string(points_int);
        button.setLabel(buttonLabel);

        //window.draw_rectangle({874,6},75,35, TDT4102::Color::white);
        window.draw_image({42,29}, heart, 35,35);
        //window.draw_image({905,15}, multiplication, 20,20);

        // KJØPE NYE CANDIES


        // GÅR GJENNOM STUDENTENE OG ENDRER STATUS

        for (Student& student : klasserom.studentsVector){ 
            student.changeStatus(delta_time); 
        }

        for (int i = 0; i<klasserom.studentsVector.size(); i++){
            Student& student = klasserom.studentsVector.at(i);
            Status status = student.status; 
            std::string statusstring;

            if (student.status == Status::Idle or student.status == Status::GotCandy){
                statusstring = "idle";

            } else if (student.status == Status::Raised){
                statusstring = "raised";


            } else if (student.status == Status::Unhappy){
                statusstring = "angry";

            }

            std::string gender = student.gender;
            char type = student.type; 

            TDT4102::Image persondrawn("images/bulk-image-crop/"+gender+type+statusstring+".png");

            window.draw_image(student.placement, persondrawn, studentWitdths.at(i), studentHeights.at(i));

            auto & [x,y] = student.placement;

            if(student.status == Status::GotCandy){
                int size = static_cast<int>(std::atan(1/(0.66+ student.placementZ*1/13))*70);
                window.draw_image({x,y-size}, heart, size ,size );
                }

            }
            


        // KASTE EN CANDY NÅR ENTER TRYKKES

        bool lastEnterPress = enterPressed;

        enterPressed = window.is_key_down(KeyboardKey::ENTER);

        // BAKGRUNNSREKTANGEL FOR FARTSVISNING:
        int widthRectangle = 50;
        int heightRectangle = 100;

        TDT4102::Point positionBlackRectangle = {930,640};
        TDT4102::Point positionRedRectangle = {930,740};

        window.draw_rectangle(positionBlackRectangle, widthRectangle , heightRectangle, TDT4102::Color::black);

        if (enterPressed){ 
            double startSpeed = chargeSpeed(total_game_time, heightRectangle);
            int startSpeedint = static_cast<int>(startSpeed); //gjør startspeeden til int for tegning av boks
            window.draw_rectangle(positionRedRectangle, widthRectangle, - startSpeedint, TDT4102::Color::red);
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

            if (klasserom.hasCollided(candy, 50, gmp)){ // candy er en peker, men funksjonen har ikke koordinatene til candiet
                delete candy;
                klasserom.candiesVector.erase(klasserom.candiesVector.begin() + i);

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


        //BUTIKK




        if (window.timeForOpenWindow > 0){ // IF STORE IS OPEN
            window.StoreIsOpen = true;
            window.timeForOpenWindow -= delta_time.count();
            window.closeStore.setVisible(true);
            window.draw_image({1000,1},butikk, 300, 500);
            window.openStore.setVisible(false);
            window.closeStore.setVisible(true);
            window.buyCarrot.setVisible(true);
            window.buyCandySwirl.setVisible(true);

            window.draw_image({1130,376}, carrot, 60,60);
            window.draw_image({1160,230}, candyswirl, 60,90, 45);

            if (!gmp.ownsSwirl){
                window.draw_image({1090,190}, hanginglock, 130,130);
            }

            if(!gmp.ownsCarrot){
                window.draw_image({1090,377}, hanginglock, 130,130);
            }





        }else{ // IF STORE IS CLOSED
            window.StoreIsOpen = false;
            window.closeStore.setVisible(false);
            window.openStore.setVisible(true);
            window.buyCarrot.setVisible(false);
            window.buyCandySwirl.setVisible(false);
        }



    
        
        window.next_frame();
    }

}


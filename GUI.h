#pragma once
#include "AnimationWindow.h"
#include "students.h"
#include "game.h"
#include "candy.h"
#include "widgets/Button.h"


void drawpicture(Classroom klasserom); 

class ClassRoomWindow : public TDT4102::AnimationWindow {
    public: 
     ClassRoomWindow();
     void CallbackFunctionOpenStore(); 
     void CallbackFunctionCloseStore();

     void CallbackFunctionBuyCarrot(); 
     void CallbackFunctionBuyCandySwirl();

     double timeForOpenWindow = 0; //
     bool StoreIsOpen = false;

     // LIKT SOM GMP INNHOLD MED MÅTTE HA TAK I DET:
     int money;
     bool CarrotAvailable = false; //bare putter den her OGSÅ, ikke så smooth løst men whatever
     bool CandySwirlAvailable = false;



     TDT4102::Button openStore;
     TDT4102::Button closeStore;
     TDT4102::Button buyCarrot;
     TDT4102::Button buyCandySwirl;
 };




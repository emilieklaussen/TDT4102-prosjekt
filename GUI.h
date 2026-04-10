#pragma once
#include "AnimationWindow.h"
#include "students.h"
#include "game.h"
#include "candy.h"
#include "widgets/Button.h"

//legge til bakgrunnsbildet

void drawpicture(Classroom klasserom); //hadde vært smooth om den tok inn et classroom elns, lage en get funksjon!

class ClassRoomWindow : public TDT4102::AnimationWindow {
    public: 
     ClassRoomWindow();
     void CallbackFunctionOpenStore(); 
     void CallbackFunctionCloseStore();

     void CallbackFunctionBuyCarrot(); //TODO: definer callbackfunksjoner
     void CallbackFunctionBuyCaramel();
     void CallbackFunctionBuyCandy3();

     double timeForOpenWindow = 0; //
     bool StoreIsOpen = false;


     TDT4102::Button openStore;
     TDT4102::Button closeStore;
     TDT4102::Button buyCarrot;
     TDT4102::Button buyCaramel;
     TDT4102::Button buyCandy3;
 };




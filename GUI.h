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
     void CallbackFunctionStore(); //skal tegne et rektangel i vinduet

    private:
     TDT4102::Button openStore;
     TDT4102::Button closeStore;
 };


void storeButton(TDT4102::AnimationWindow& window);

// #pragma once 
#include "AnimationWindow.h"
#include "widgets/Button.h"

class ClassRoomWindow : public TDT4102::AnimationWindow {
    public: 
     ClassRoomWindow();
     void CallbackFunctionOpenStore(); 
     void CallbackFunctionCloseStore();

     void CallbackFunctionBuyCarrot(); 
     void CallbackFunctionBuyCandySwirl();

     void CallbackFunctionSelectCandy();
     void CallbackFunctionSelectCarrot();
     void CallbackFuntionSelectSwirl();

     double timeForOpenWindow = 0; 
     bool StoreIsOpen = false;

     int pointCount = 0;
     bool ownsSwirl = 0;
     bool ownsCarrot = 0;

     bool selectedCandy = 1;
     bool selectedCarrot = 0;
     bool selectedSwirl = 0;

     TDT4102::Button openStore;
     TDT4102::Button closeStore;
     TDT4102::Button buyCarrot;
     TDT4102::Button buyCandySwirl;

     TDT4102::Button selectCandy;
     TDT4102::Button selectCarrot;
     TDT4102::Button selectSwirl;


};

std::istream& operator>>(std::istream& is, ClassRoomWindow& window);
std::ostream& operator<<(std::ostream& os, ClassRoomWindow& window);

void savePoints(ClassRoomWindow& window);


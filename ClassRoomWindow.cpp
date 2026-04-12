#include "ClassRoomWindow.h"
#include <iostream> 
#include <fstream>

void savePoints(ClassRoomWindow& window)
{
    std::ofstream out("points.txt");
    out << window;
}


ClassRoomWindow::ClassRoomWindow()
    : AnimationWindow(50, 50, 1500, 768, "Classroom"), 
    openStore{{922, 10}, 75, 50, "Store"}, 
    closeStore{{922,10}, 75, 50, "Close"},
    buyCarrot{{1210,419}, 75, 50, "Buy"},
    buyCandySwirl{{1210,279}, 75, 50, "Buy"},
    selectCandy{{1210,139}, 75, 50, "Choose"},
    selectSwirl{{1210,279}, 75, 50, "Choose"},
    selectCarrot{{1210,419}, 75, 50, "Choose"}
    {

    openStore.setCallback(std::bind(&ClassRoomWindow::CallbackFunctionOpenStore, this));
    closeStore.setCallback(std::bind(&ClassRoomWindow::CallbackFunctionCloseStore, this));
    buyCarrot.setCallback(std::bind(&ClassRoomWindow::CallbackFunctionBuyCarrot, this));
    buyCandySwirl.setCallback(std::bind(&ClassRoomWindow::CallbackFunctionBuyCandySwirl, this));

    selectCandy.setCallback(std::bind(&ClassRoomWindow::CallbackFunctionSelectCandy, this));
    selectSwirl.setCallback(std::bind(&ClassRoomWindow::CallbackFuntionSelectSwirl, this));
    selectCarrot.setCallback(std::bind(&ClassRoomWindow::CallbackFunctionSelectCarrot, this));

    add(openStore);
    add(closeStore);

    add(buyCarrot);
    add(buyCandySwirl);

    add(selectCandy);
    add(selectSwirl);
    add(selectCarrot);

    if (StoreIsOpen){
        closeStore.setVisible(true);
    } else{
        closeStore.setVisible(false);
    }
}
std::istream &operator>>(std::istream &is, ClassRoomWindow& window)
{
    is >> window.pointCount;
    is >> window.ownsSwirl;
    is >> window.ownsCarrot;

    return is;
}

std::ostream &operator<<(std::ostream &os, ClassRoomWindow& window)
{
    os << window.pointCount << std::endl;
    os << window.ownsSwirl << std::endl;
    os << window.ownsCarrot << std::endl;

    return os;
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

    if (!ownsCarrot && pointCount >= 400){//la oss si at prisen er 100, dette kan godt endres på
        std::cout << "test" << std::endl;
        ownsCarrot = true;
        pointCount -=400;
    }

}

void ClassRoomWindow::CallbackFunctionBuyCandySwirl()
{
    if (!ownsSwirl && pointCount >= 100){//la oss si at prisen er 100, dette kan godt endres på
        std::cout << "test" << std::endl;
        ownsSwirl = true;
        pointCount -=100;
    }else{
        std::cout << "Du har ikke nok penger" << std::endl;
    }
}

void ClassRoomWindow::CallbackFunctionSelectCandy()
{
    selectedCandy = 1;
    selectedCarrot = 0;
    selectedSwirl = 0;
    
}

void ClassRoomWindow::CallbackFunctionSelectCarrot()
{
    selectedCandy = 0;
    selectedCarrot = 1;
    selectedSwirl = 0;

}

void ClassRoomWindow::CallbackFuntionSelectSwirl()
{
    selectedCandy = 0;
    selectedCarrot = 0;
    selectedSwirl = 1;
}

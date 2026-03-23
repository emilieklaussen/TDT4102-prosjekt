#include "gui.h"
#include "classroom.h"

class Game{
    public:
        int level;
        //t0 (tid 0)
        Classroom classroom; //denne inneholder teacher og students og candy, flyttes inn i konstruktøren?
        GUI gui; //flytt inn i konstruktøren
        Game(); //oppretter instans av model og gui
        //void Start();

        //sjekker om du har trykka på piltastene
        bool rightArrowPressed = gui.window.is_key_down(KeyboardKey::RIGHT);
        bool leftArrowPressed = gui.window.is_key_down(KeyboardKey::LEFT);


};
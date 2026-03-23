class Game{
    int level;
    //t0 (tid 0)
    // Model model;
    // GUI gui;
    Game(); //oppretter instans av model og gui
    //void Start();

    //sjekker om du har trykka på piltastene
    bool rightArrowPressed = window.is_key_down(KeyboardKey::RIGHT);
    bool leftArrowPressed = window.is_key_down(KeyboardKey::LEFT);


};
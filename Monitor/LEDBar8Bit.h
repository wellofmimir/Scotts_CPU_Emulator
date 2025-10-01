#ifndef LEDBAR8BIT_H
#define LEDBAR8BIT_H

#include <vector>
#include <thread>
#include <chrono>

#include "SFML/Graphics.hpp"
#include "SFML/Window.hpp"



class LEDBar8Bit{

private:
    sf::RenderWindow *Display;

    std::vector<sf::CircleShape> LEDs;
    uint8_t Pattern;


    sf::Event Event;

public:
    LEDBar8Bit();
    ~LEDBar8Bit();

    void setBitCodeForLEDPattern(uint8_t BitCode);

    int displayLEDBar();
    void refreshLEDBar();

private:

    void assignBitCodeToLEDPatterns();
    void drawLEDBar();

};

LEDBar8Bit::LEDBar8Bit(){

    for(int i = 0; i < 8; ++i){

        LEDs.push_back(sf::CircleShape(35));
        LEDs[i].setPosition(690 - (95*i) , 10);
    }
}

void LEDBar8Bit::setBitCodeForLEDPattern(uint8_t BitCode){

    Pattern = BitCode;
}

void LEDBar8Bit::assignBitCodeToLEDPatterns(){

    for (int i = 0; i < 8; ++i){

        if (Pattern & (1 << i)){

            LEDs[i].setFillColor(sf::Color::Red);
        }
        else if (!(Pattern & (1 << i))){

            LEDs[i].setFillColor(sf::Color::White);
        }
    }
}

LEDBar8Bit::~LEDBar8Bit(){

    delete Display;
}

int LEDBar8Bit::displayLEDBar(){


    sf::RenderWindow Temp(sf::VideoMode(780, 90), "LED-Bar");
    Display = &Temp;

    assignBitCodeToLEDPatterns();
    drawLEDBar();

    while (Display->isOpen()){

        Display->pollEvent(Event);

        if (Event.type == sf::Event::Closed){
            Display->close();
            return 0;
        }
    }
}

void LEDBar8Bit::refreshLEDBar(){

    assignBitCodeToLEDPatterns();
    drawLEDBar();
}

void LEDBar8Bit::drawLEDBar(){

    Display->clear();

    for(int i = 0; i < 8; ++i){  //reverse order, so the leftmost bit is the highest

        Display->draw(LEDs[i]);
    }

    Display->display();
}


#endif //LEDBAR8BIT_H

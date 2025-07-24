#include <pir.h>

int pirPin = 2; //  gpio3 ist D2 | gpio2 ist D1

void initPir(){
    pinMode(pirPin, INPUT_PULLDOWN);
}

int lesePir(){
    return digitalRead(pirPin);
}


//TODO create interupt for the ULP (ultra low power coprocessor) based on the PIR sensor. 4.1.1.3 in esp doku
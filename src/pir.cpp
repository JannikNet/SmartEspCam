#include <pir.h>
#include <driver/gpio.h>
#include <esp_sleep.h>
#include <Arduino.h>
#include <driver/rtc_io.h>

int pirPin = 2; //  gpio3 ist D2 | gpio2 ist D1
gpio_num_t gpioPin =  GPIO_NUM_2;

void initPir(){
    pinMode(pirPin, INPUT_PULLDOWN);   
    rtc_gpio_pulldown_en(gpioPin); //Pin im Ruhezustand aktiv auf LOW
    rtc_gpio_pullup_dis(gpioPin); //schaltet den Pullup aus
}

bool lesePir(){

    //pirWert = digitalRead(pirPinBackup); 
    //Serial.print("PIR-backupmodu (falls dieser mehr sinn macht als der aktuell konfigurierte ist der an pin3 angeschlossen): ");
    //Serial.println(pirWert);
    if(digitalRead(pirPin)==1){
        return true;
    };  
    return false;

}

void configPirWakeup() {
    // ext0 weckt den ESP32-S3 aus dem Deep Sleep, wenn der Pin HIGH (1) geht
    esp_sleep_enable_ext0_wakeup(gpioPin, 1);
}
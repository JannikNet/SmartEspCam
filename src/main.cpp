#include <website.h>
#include <connectWiFi.h>
#include <cam.h>
#include <person_detect.hpp>
#include "hue.h"

#include <DateiManager.h>
#include <pir.h>
#include <esp_sleep.h> 

// put function declarations here:
TaskHandle_t Task1handle;
TaskHandle_t Task2handle;
SemaphoreHandle_t handleSerialMutex;
void app_main(void);
void Task1( void * parameter);
void Task2( void * parameter);
int result;
//int LED_BUILDIN = D0;

//LED Satus 2:automatic , 1:on , 0:off , 3:error
int LED_State =2;
String IP;
uint8_t pictureMotionFlag= false;
float person_score_f=0;
const String HUE_USERNAME = "SW6z84pycN7EhUICy-6tMKRlLhMiw1AGTD9OIhhn";  // ← nach Registrierung ersetzen
const int    LICHT_ID     = 4;   

// Zeitsteuerung für Energiesparmodus
unsigned long lastActivityTime = 0;
const unsigned long SLEEP_TIMEOUT_MS = 30000; // 30 Sekunden Inaktivität bis Deep Sleep

void setup() {
  Serial.begin(115200);  
  pinMode(LED_BUILTIN,OUTPUT);    
  Serial.println("setup ai");   
  startup_AI_Moddel();
  connectWiFi(&IP);  
  StartDM(&LED_State);                    //startet den DateiManager (LED_State als status anzeige)
  WebsiteBegin(&LED_State);  
  initPir(); 
  

   
 
   //hueDiscoverLights(HUE_USERNAME);
 
   hueSetLight(HUE_USERNAME, LICHT_ID, true);   // AN
   delay(3000);
   hueSetLight(HUE_USERNAME, LICHT_ID, false);  // AUS
 
   // Helligkeit setzen (Lampe muss AN sein):
   // hueSetLight(HUE_USERNAME, LICHT_ID, true);
   // hueSetBrightness(HUE_USERNAME, LICHT_ID, 128);          // 50% hell
  
  
  vTaskDelay(2000);  

  
  Serial.println("setup cam");   
  initCamera();

  Logbuch("Setup abgeschlossen");   
  Logbuch(String(LED_State));  

  lastActivityTime = millis();
  app_main(); //startet die Threads
  vTaskDelete(NULL);
  }


void loop() {
  Serial.println("loop ti loopy"); 
  vTaskDelay(2000);  
}


void Task1( void * parameter){            //aktuell nur für das blinken der led zuständig.

  int lastState = LED_State;
  int listenCounter = 0;
  int pirWert = 0;
  while (1){
/*
    pirStatus = lesePir();
    if(pirStatus==1){
      lastState=LED_State;
      LED_State=1;
    }else{
      LED_State=lastState;
    }
   
    
    if(LED_State==2){
      vTaskDelay(1000);
      digitalWrite(LED_BUILTIN,HIGH);
      vTaskDelay(1000);
      digitalWrite(LED_BUILTIN,LOW);
    } else if(LED_State == 1) {     
      digitalWrite(LED_BUILTIN, LOW);
    } else if(LED_State == 0) {
      digitalWrite(LED_BUILTIN, HIGH);
    } else if(LED_State == 3) {
      for(int i = 0; i< 5; i++){
      digitalWrite(LED_BUILTIN,HIGH);
      vTaskDelay(200);
      digitalWrite(LED_BUILTIN,LOW);
      vTaskDelay(200);
      }
    }*/

    
    
    listenCounter++;
    if((listenCounter%200)==0){      //prints line only once every 20th time.      
      listenCounter=0;
      Serial.println("Listen for Client on ip:" +IP);
      
    }    
    if((listenCounter%10)==0){
      
      char pir[16];
      pirWert = lesePir();
      sprintf(pir, "Pir: %d",pirWert);
      Serial.println(pir);
      Logbuch(pir);
          //Serial.println("run ai");
          //person_score_f =  run_AI_loop();
          Serial.println("take photo");
          takePhotoToSD();
         if(person_score_f >= 0.5) {
          hueSetLight(HUE_USERNAME, LICHT_ID, true);
         }else{
           hueSetLight(HUE_USERNAME, LICHT_ID, false);
         }
      
      if(pirWert>=1){
        lastActivityTime = millis(); // Reset Sleep-Timer bei detektierter Bewegung

        if(pictureMotionFlag==0){          
          

          pictureMotionFlag=1;
        }        
      }else {        
        pictureMotionFlag=0;
      }
    }
    if(listenCounter==600){ //600 = 600*100ms = 60 sek
      listenCounter=1;
      //takePhotoToSD();
    }
      
    // Überprüfung für Energiesparmodus (Deep Sleep)
    if ((millis() - lastActivityTime) > SLEEP_TIMEOUT_MS && person_score_f < 0.5) {
      Serial.println("Inaktivitaet erkannt. Gehe in Deep Sleep...");
      Logbuch("Deep Sleep gestartet");
      
      configPirWakeup();      // PIR als Wakeup-Quelle konfigurieren
      esp_deep_sleep_start(); // ESP32-S3 schlafen legen (wartet hier auf Reset durch PIR)
    }


    //Serial.println("take photo");
    //takePhotoToSD();
    vTaskDelay(1000); 
  }
}

void Task2( void * parameter){     //horcht nach neuen clients der website.
  while(1){    
    

    Website();
    vTaskDelay(100);
  }

}

void app_main(void){

  xTaskCreatePinnedToCore(
    Task1,   /* Task function. */
    "Task1",     /* name of task. */
    80000,       /* Stack size of task */
    NULL,        /* parameter of the task */
    5,           /* priority of the task */
    &Task1handle,
    1);     /* Task handle to keep track of created task */  
  
  xTaskCreatePinnedToCore(
    Task2,   /* Task function. */
    "Task2",     /* name of task. */
    8048,       /* Stack size of task */
    NULL,        /* parameter of the task */
    1,           /* priority of the task */
    &Task2handle,
    0);     /* Task handle to keep track of created task */

}
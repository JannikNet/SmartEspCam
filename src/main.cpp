#include <website.h>
#include <connectWiFi.h>
#include <cam.h>
#include <person_detect.hpp>
#include "hue.h"

#include <DateiManager.h>
#include <pir.h>

// put function declarations here:
TaskHandle_t Task1handle;
TaskHandle_t Task2handle;
void app_main(void);
void Task1(void *parameter);
void Task2(void *parameter);

// int LED_BUILDIN = D0;

// LED Satus 2:automatic , 1:on , 0:off , 3:error
int LED_State = 2;
String IP;
float person_score_f = 0;
String HUE_USERNAME = "SW6z84pycN7EhUICy-6tMKRlLhMiw1AGTD9OIhhn";
int LICHT_ID = 4;

bool pirWert;
bool lichtAn;
bool debugMode=true;

void setup()
{
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);

  Serial.println("setup ai");
  startup_AI_Moddel();
  connectWiFi(&IP);
  StartDM(&LED_State); // startet den DateiManager (LED_State als status anzeige)
  WebsiteBegin(&LED_State, &person_score_f, &pirWert, &lichtAn);

  Serial.println("setup cam");
  initCamera();

  Logbuch("Setup abgeschlossen");
  Logbuch(String(LED_State));

  app_main(); // startet die Threads
  vTaskDelete(NULL);
}

void loop()
{
  Serial.println("loop ti loopy");
  vTaskDelay(2000);
}

void Task1(void *parameter)
{

  int listenCounter = 0;

  while (1)
  {
   
    listenCounter++;
    if ((listenCounter % 200) == 0)
    { // prints line only once every 20th time.
      Serial.println("Listen for Client on ip:" + IP);
    }
    if ((listenCounter % 10) == 0 && listenCounter >= 0)
    {
      person_score_f = run_AI_loop();
      Serial.println(person_score_f);
      pirWert = lesePir();

      if (debugMode == true)
      {
        char pir[16];        
        sprintf(pir, "Pir: %d", pirWert);
        Serial.println(pir);
        Logbuch(pir);
        Serial.println("run ai");
        Serial.println("take photo");
        takePhotoToSD(person_score_f);
      }



      if (((person_score_f >= 0.1 && person_score_f < 0.5)|| pirWert == true) && lichtAn == false)
      {
        hueSetLight(HUE_USERNAME, LICHT_ID, true);
        lichtAn = true;
        
      }
      else if (listenCounter > 100 && person_score_f <= 0.1 && lichtAn == true && pirWert == false)
      {
        hueSetLight(HUE_USERNAME, LICHT_ID, false);
        lichtAn = false;
      }
    }
    if (listenCounter == 600)
    {                    // 600 = 600*100ms = 60 sek
      listenCounter = 1; // frisst kein brot und verhindert einen timer überlauf in etwa 7 Jahren.
    }

    vTaskDelay(100);
  }
}

void Task2(void *parameter)
{ // horcht nach neuen clients der website.
  while (1)
  {
    Website();
    vTaskDelay(100);
  }
}

void app_main(void)
{

  xTaskCreatePinnedToCore(
      Task1,   /* Task function. */
      "Task1", /* name of task. */
      80000,   /* Stack size of task */
      NULL,    /* parameter of the task */
      5,       /* priority of the task */
      &Task1handle,
      1); /* Task handle to keep track of created task */

  xTaskCreatePinnedToCore(
      Task2,   /* Task function. */
      "Task2", /* name of task. */
      8048,    /* Stack size of task */
      NULL,    /* parameter of the task */
      1,       /* priority of the task */
      &Task2handle,
      0); /* Task handle to keep track of created task */
}
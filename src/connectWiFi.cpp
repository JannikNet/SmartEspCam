#include <connectWiFi.h>
#include <config.h>

void connectWiFi(String * IP){

    digitalWrite(LED_BUILTIN,HIGH);
    vTaskDelay(100);
    digitalWrite(LED_BUILTIN,LOW);   
    vTaskDelay(100);
    digitalWrite(LED_BUILTIN,HIGH);
    vTaskDelay(100);
    digitalWrite(LED_BUILTIN,LOW);  
    
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED){
        vTaskDelay(1000);
        Serial.printf(".");
    };

    *IP= WiFi.localIP().toString().c_str();
    Serial.println("WiFi connected on"+ *IP);

  }
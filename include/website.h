#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <SPI.h>
#include <SD.h>

void Website();
void WebsiteBegin(int * LED_State, volatile float *personScore, volatile bool *pir, volatile bool *licht);
void handleRoot();
void handleNotFound();
void handleLed(int neuerstatus,int *LED_State);
void handleLogbuch();
void handleCapture();
void handleCamDebug();
void handleStatus();
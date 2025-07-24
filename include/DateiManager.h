#include <FS.h>
#include <SD.h>
#include <SPI.h>

void lesefs(const char * startpunkt, uint8_t tiefe);
File LeseDatei(const char *path);
void DruckZuTermaninal(File datei);
void StartDM(int *LED_State);
void Logbuch(String zeile);
int countFiles(const char * startpunkt);
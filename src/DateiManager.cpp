#include <DateiManager.h>

// RTC_DATA_ATTR bewirkt, dass die Variable den Deep Sleep überlebt
static RTC_DATA_ATTR int znummer = 0; 
static int SD_state=0;
static int *LED;

void StartDM(int *LED_State){  

   LED=LED_State;             //lokale kopie des LED status um  bei sd karten fehlern dies über die led anzuzeigen.
   SPI.begin(7, 8, 9, 21); // SCK, MISO, MOSI, SS
if (!SD.begin(21, SPI, 40000000)) {
    Serial.println("Fehler: SD-Karte konnte nicht gemountet werden!");
    while(1) { delay(1000); } // Endlosschleife bei Fehler
} else {
    *LED_State=1;
    SD_state=1;
    Serial.println("Critical error coudnt acces sdCard at Setup");
  };
  if (!SD.exists("/bilder")) {
    Serial.println("Ordner /bilder existiert nicht, wird erstellt...");
    SD.mkdir("/bilder");
 }
  uint8_t cardType = SD.cardType();

  // Determine if the type of SD card is available
  if(cardType == CARD_NONE){
    Serial.println("No SD card attached");
   }

  Serial.print("SD Card Type: ");
  if(cardType == CARD_MMC){
    Serial.println("MMC");
  } else if(cardType == CARD_SD){
    Serial.println("SDSC");
  } else if(cardType == CARD_SDHC){
    Serial.println("SDHC");
  } else {
    Serial.println("UNKNOWN");
  }
}


int countFiles(const char * startpunkt){
   Serial.println("starte count der datein.");
   int counterFiles=0;
   File root= SD.open(startpunkt);
 if(!root){
    Serial.println("zugriff fehlgeschlagen");
    SD_state=2;
    return counterFiles;
 }
 if(!root.isDirectory()){
    Serial.println("kein Ordner!");
    return counterFiles;
 }
 File iterFile= root.openNextFile();
 while(iterFile){
   if(iterFile.isDirectory()){
      return counterFiles;
   }else{
      counterFiles++;
      iterFile=root.openNextFile();
   }
 }
 return counterFiles;
}
void lesefs(const char * startpunkt, uint8_t tiefe){//Dateibaum lesen und drucken an serial port. (startpunkt, tiefe)
   if(SD_state!=1){
      *LED = 3;
      return;
   }
 Serial.printf("Lese ordner: %s\n", startpunkt);
 File root= SD.open(startpunkt);
 if(!root){
    Serial.println("zugriff fehlgeschlagen");
    SD_state=2;
    return;
 }
 if(!root.isDirectory()){
    Serial.println("kein Ordner!");
    return;
 }

 File file = root.openNextFile();
 while (file){
 if(file.isDirectory()){
    Serial.print("Dir: ");
    Serial.println(file.name());

    if (tiefe > 0){
        lesefs(file.path(), tiefe - 1);
    }
 }else {
    Serial.print("datei: ");
    Serial.print(file.name());
    Serial.print("size: ");
    Serial.println(file.size());
    }
    file = root.openNextFile();
 }
}

File LeseDatei(const char *path){ //im prinzip SD.open 
   
   if(SD_state!=1){
      *LED = 3;      
      return File();
   }   
 return SD.open(path, FILE_READ);
}

void DruckZuTermaninal(File datei){//liest txt dateien und schreibt dieser auf den Serial port.

   if(SD_state!=1){
      *LED = 3;
      return;
   }

   while(datei.available())  //Lese Zeilen solange bis die datei beendet ist.
      {       
        String zeile = datei.readStringUntil('\n');
        Serial.println(zeile);
      }
}

void Logbuch(String zeile){//schreibt die übergeben zeile an der nächste stelle in die log datei.

   if(SD_state!=1){
      *LED = 3;
      return;
   }

   File logbuch = SD.open("/Log.txt",FILE_APPEND); 
   if(znummer<1){      
      logbuch.println(" ");
      logbuch.println(" ");
      logbuch.println("- - - - - - - Neuer eintrag - - - - - - -");
      logbuch.println(" ");
      logbuch.println(" ");
   }

   znummer++;
   logbuch.print(znummer);     
   logbuch.println(zeile);
   logbuch.flush();
   logbuch.close();
}

void Logbuch(int zeile){//schreibt die übergeben nummer an der nächste stelle in die log datei.

   if(SD_state!=1){
      *LED = 3;
      return;
   }
   File logbuch = SD.open("/Log.txt",FILE_APPEND); 
   znummer++;
   logbuch.print(znummer);     
   logbuch.println(zeile);
   logbuch.flush();
   logbuch.close();
}
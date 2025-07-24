#include <DateiManager.h>

static int znummer;
static int SD_state=0;
static int *LED;

void StartDM(int *LED_State){  
   LED=LED_State;             //lokale kopie des LED status um  bei sd karten fehlern dies über die led anzuzeigen.
   if (SD.begin(21)) {
    Serial.println("SD Card initialized.");
    SD_state=1;
    Logbuch("SD Card und Logbuch initialized.");
  } else {
    *LED_State=3; //mode 3 ist error mode (keine SD karte gefunden)
    SD_state=2;
    Serial.println("Critical error coudnt acces sdCard at Setup");
  };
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
      

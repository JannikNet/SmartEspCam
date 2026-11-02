#include <website.h>
#include <cam.h>
#include <DateiManager.h>
// Set web server port number to 80
WebServer server(80);
// Current time
unsigned long currentTime = millis();
// Previous time
unsigned long previousTime = 0; 
// Define timeout time in milliseconds (example: 2000ms = 2s)
const long timeoutTime = 2000;
// Variable to store the HTTP request
String header;
String imagePath;

// zeigen auf die Statusvariablen in der main
static int *ledStatePtr = nullptr;
static volatile float *personScorePtr = nullptr;
static volatile bool *pirPtr = nullptr;
static volatile bool *lichtPtr = nullptr;

void WebsiteBegin(int * LED_State, volatile float *personScore, volatile bool *pir, volatile bool *licht){    //server.begin starts the website
  ledStatePtr = LED_State;
  personScorePtr = personScore;
  pirPtr = pir;
  lichtPtr = licht;

  server.on("/", handleRoot);
  server.on("/status", handleStatus);
  // nur für Kamera-Debug genutzt, deaktiviert (Kamerazugriff aus zwei Tasks)
  //server.on("/capture",  handleCapture);
  //server.on("/camdebug", handleCamDebug);

  //hier sind 3 set methoden als beispiel get methoden sind komplexer und werden nur gemacht falls notwending
  //eine mögliche lösung wäre es das file der website änderbar zu haben und dann bestimmte knöpe rot oder grün
  // je nach status und wenn grün wird die funktion protokolliert und wenn rot eben nicht

  // [LED_State]() ist ein Lambda ausdruck und übergibt den pointer der inneren funktion
  //server.on("/home.htm&setLEDON", [LED_State]() {handleLed(1,LED_State);}); //on 
  server.on("/home.htm&setLEDON", []() {handleLogbuch();}); //zum testen für log senden umfuntkioniert 
  server.on("/home.htm&setLEDOFF", [LED_State]() {handleLed(0,LED_State);}); //off
  server.on("/home.htm&getLEDSTATE", [LED_State]() {handleLed(2,LED_State);});// auto

  server.on("/inline", []() {
    server.send(200, "text/plain", "this works as well");
  });
  server.onNotFound(handleNotFound);
  server.begin();
  Serial.println("HTTP server started");
  Logbuch("HTTP server started");

}

void handleLed(int neuerstatus,int *LED_State){ //kontrolliert LED verhalten und LED_State wird in der main verwaltet.
  Serial.println("/LED/auto");
  *LED_State = neuerstatus;   
  handleRoot(); 
  String logMessage = "LED status jetzt: " + String(*LED_State);
  Logbuch(logMessage);
}

void Website(){
  server.handleClient();
}

void handleLogbuch(){   //zeigt das logbuch auf der website an.
  File logbuch = LeseDatei("/log.txt");
  server.streamFile(logbuch,"text/plain");
  logbuch.close();
}

void handleRoot() {     //sende die homepage standart als datei von der sd karte gelesen.
  File website = LeseDatei("/website/home.htm");

  if (!website) {     // keine SD / keine Datei -> Statusseite als Ersatz
    Serial.println("Website.cpp | home.htm nicht gefunden, zeige Statusseite");
    handleStatus();
    return;
  }
  server.streamFile(website,"text/html");
  website.close();
}

void handleStatus(){    //zeigt den aktuellen Zustand von KI, PIR und Licht an.
  if (ledStatePtr == nullptr || personScorePtr == nullptr || pirPtr == nullptr || lichtPtr == nullptr) {
    server.send(500, "text/plain", "Status nicht verfuegbar");
    return;
  }
  float score = *personScorePtr;
  bool pir = *pirPtr;
  bool licht = *lichtPtr;
  int ledState = *ledStatePtr;

  bool person = score >= 0.5;
  String ledText;
  if (ledState == 0) ledText = "aus";
  else if (ledState == 1) ledText = "an";
  else if (ledState == 2) ledText = "automatisch";
  else ledText = "Fehler";

  String html =
    "<!DOCTYPE html><html><head><meta charset='utf-8'>"
    "<meta name='viewport' content='width=device-width,initial-scale=1'>"
    "<meta http-equiv='refresh' content='2'>"
    "<title>SmartEspCam Status</title>"
    "<style>body{font-family:sans-serif;max-width:420px;margin:20px auto;padding:0 16px}"
    "table{width:100%;border-collapse:collapse}td{padding:8px;border-bottom:1px solid #ccc}"
    ".ja{color:#fff;background:#2e7d32;padding:2px 8px;border-radius:4px}"
    ".nein{color:#fff;background:#757575;padding:2px 8px;border-radius:4px}</style>"
    "</head><body><h2>SmartEspCam Status</h2><table>";

  html += "<tr><td>Person erkannt</td><td><span class='" + String(person ? "ja'>JA" : "nein'>NEIN") + "</span></td></tr>";
  html += "<tr><td>Person-Score</td><td>" + String(score * 100, 0) + " %</td></tr>";
  html += "<tr><td>PIR-Bewegung</td><td><span class='" + String(pir ? "ja'>JA" : "nein'>NEIN") + "</span></td></tr>";
  html += "<tr><td>Licht</td><td><span class='" + String(licht ? "ja'>AN" : "nein'>AUS") + "</span></td></tr>";
  html += "<tr><td>LED-Modus</td><td>" + ledText + "</td></tr>";
  html += "<tr><td>Laufzeit</td><td>" + String(millis() / 1000) + " s</td></tr>";
  html += "</table><p style='color:#888;font-size:small'>Aktualisiert sich alle 2 s.</p></body></html>";

  server.send(200, "text/html", html);
}

void handleNotFound() {
  //digitalWrite(led, 1);
  String message = "File Not Found\n\n";
  message += "URI: ";
  message += server.uri();
  message += "\nMethod: ";
  message += (server.method() == HTTP_GET) ? "GET" : "POST";
  message += "\nArguments: ";
  message += server.args();
  message += "\n";
  for (uint8_t i = 0; i < server.args(); i++) {
    message += " " + server.argName(i) + ": " + server.arg(i) + "\n";
  }
  server.send(404, "text/plain", message);
  return;
 // digitalWrite(led, 0);
}



/*void Website(int * LED_State){
    WiFiClient client = server.available();   // Listen for incoming clients
  
    if (client) {                             // If a new client connects,
      currentTime = millis();
      previousTime = currentTime;
      
        Serial.println("New Client.");          // print a message out in the serial port      
        String currentLine = "";                // make a String to hold incoming data from the client
        while (client.connected() && currentTime - previousTime <= timeoutTime) {  // loop while the client's connected
          currentTime = millis();
          if (client.available()) {             // if there's bytes to read from the client,
          char c = client.read();             // read a byte, then
          Serial.write(c);                    // print it out the serial monitor
          header += c;
          if (c == '\n') {                    // if the byte is a newline character
            // if the current line is blank, you got two newline characters in a row.
            // that's the end of the client HTTP request, so send a response:
            if (currentLine.length() == 0) {
              Serial.println("sending website");  
  
              
              // HTTP headers always start with a response code (e.g. HTTP/1.1 200 OK)
              // and a content-type so the client knows what's coming, then a blank line:
              client.println("HTTP/1.1 200 OK");
              client.println("Content-type:text/html");
              client.println("Connection: close");
              client.println();
              
              // turns the GPIOs on and off
              if (header.indexOf("GET /LED/on") >= 0) {
                Serial.println("/LED/on");
                *LED_State = 1;
                digitalWrite(LED_BUILTIN, LOW);
              } else if (header.indexOf("GET /LED/off") >= 0) {
                Serial.println("/LED/off");
                *LED_State = 0;
                digitalWrite(LED_BUILTIN, HIGH);
              } else if (header.indexOf("GET /LED/auto") >= 0) {
                Serial.println("/LED/auto");
                *LED_State = 2; 
              } else if (header.indexOf("GET /Take_Pic") >= 0) {
                Serial.println("Take Pic for website");
                imagePath = takePhotoforWebsite();    
                server.on("/list", HTTP_GET, printDirectory);        
              }else Serial.println("url error");
  
              // Display the HTML web page
              client.println("<!DOCTYPE html><html>");
              client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
              client.println("<link rel=\"icon\" href=\"data:,\">");
              //CSS to style the on/off buttons 
              //Feel free to change the background-color and font-size attributes to fit your preferences
              client.println("<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}");
              client.println(".button { background-color: #4CAF50; border: none; color: white; padding: 16px 40px;");
              client.println("text-decoration: none; font-size: 30px; margin: 2px; cursor: pointer;}");
              client.println(".button2 {background-color: #555555;}</style></head>");
              
              // Web Page Heading
              client.println("<body><h1>ESP32 Web Server</h1>");
              
              // Display current state, and ON/OFF buttons for GPIO 26  
  
              String sLED_State="";
              if(*LED_State==0){
                sLED_State="OFF";
              } else if(*LED_State==1){
                sLED_State="ON";
              } else sLED_State="AUTOMATIC";
  
              client.println("<p>LED - State " + sLED_State + "</p>");
              // If the output26State is off, it displays the ON button       
              client.println("<p><a href=\"/LED/on\"><button class=\"button LED_on\">ON</button></a></p>");
              client.println("<p><a href=\"/LED/off\"><button class=\"button LED_off\">OFF</button></a></p>");
              client.println("<p><a href=\"/LED/auto\"><button class=\"button LED_auto\">AUTO</button></a></p>"); 
              client.println("<p><a href=\"/Take_Pic\"><button class=\"button Take_Picture\">Picture</button></a></p>");             
              client.println("<p><img src=\""+imagePath+"\" alt=\""+imagePath+"\"></p>");              
              client.println("</body></html>");
              
              // The HTTP response ends with another blank line
              client.println();
              // Break out of the while loop
              break;
            } else { // if you got a newline, then clear currentLine
              currentLine = "";
            }
          } else if (c != '\r') {  // if you got anything else but a carriage return character,
            currentLine += c;      // add it to the end of the currentLine
          }
          
        }
      }
      // Clear the header variable
      header = "";
      // Close the connection
      client.stop();
      Serial.println("Client disconnected.");
      Serial.println("");
    }  
  }*/
 // Liefert den aktuellen Frame als JPEG
void handleCapture() {
  uint8_t *jpg = nullptr;
  size_t jpg_len = 0;
  if (!captureJpeg(&jpg, &jpg_len)) {
    server.send(500, "text/plain", "camera capture failed");
    return;
  }
  server.setContentLength(jpg_len);
  server.send(200, "image/jpeg", "");
  server.client().write(jpg, jpg_len);   // binär raus
  free(jpg);
}

// Debug-Seite, komplett aus dem Code generiert -> braucht KEINE SD-Karte
void handleCamDebug() {
  String html =
    "<!DOCTYPE html><html><head>"
    "<meta name='viewport' content='width=device-width,initial-scale=1'>"
    "<title>Cam Debug</title></head>"
    "<body style='text-align:center;font-family:sans-serif'>"
    "<h2>Sensor Debug</h2>"
    "<p><img id='cam' src='/capture' "
    "style='width:288px;image-rendering:pixelated;border:1px solid #888'></p>"
    "<p><button onclick=\"document.getElementById('cam').src='/capture?t='+Date.now()\">"
    "Neues Bild</button></p>"
    "<label><input type='checkbox' id='auto' onchange='toggle()'> Auto-Refresh (1s)</label>"
    "<script>let iv=null;function toggle(){"
    "if(document.getElementById('auto').checked){"
    "iv=setInterval(()=>{document.getElementById('cam').src='/capture?t='+Date.now();},1000);"
    "}else{clearInterval(iv);}}</script>"
    "</body></html>";
  server.send(200, "text/html", html);
}
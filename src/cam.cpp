#include <cam.h>
#include <DateiManager.h>
#include <model_settings.h>
#include "img_converters.h"   


unsigned long lastCaptureTime = 0; // Last shooting time
int imageCount = 1;                // File Counter
bool camera_sign = false;          // Check camera status
bool sd_sign = false;              // Check sd status
int count = 1;
sensor_t * s;
char filename[32];
static camera_config_t camera_config = {        
    .pin_pwdn = PWDN_GPIO_NUM,                    
    .pin_reset = RESET_GPIO_NUM,
    .pin_xclk = XCLK_GPIO_NUM,
    .pin_sccb_sda = SIOD_GPIO_NUM,
    .pin_sccb_scl = SIOC_GPIO_NUM,

    .pin_d7 = Y9_GPIO_NUM,
    .pin_d6 = Y8_GPIO_NUM,
    .pin_d5 = Y7_GPIO_NUM,
    .pin_d4 = Y6_GPIO_NUM,
    .pin_d3 = Y5_GPIO_NUM,
    .pin_d2 = Y4_GPIO_NUM,
    .pin_d1 = Y3_GPIO_NUM,
    .pin_d0 = Y2_GPIO_NUM,
    .pin_vsync = VSYNC_GPIO_NUM,
    .pin_href = HREF_GPIO_NUM,
    .pin_pclk = PCLK_GPIO_NUM,

    .xclk_freq_hz = 10000000, //laut datasheet:15 fps =36mhz ,7.5fps = 18Mhz, 2.5fps = 6Mhz, 1.25fps = 3Mhz
    .ledc_timer = LEDC_TIMER_0,
    .ledc_channel = LEDC_CHANNEL_0,

    .pixel_format = PIXFORMAT_RGB565, //YUV422,GRAYSCALE,RGB565,JPEG
    .frame_size = FRAMESIZE_QQVGA,    //QQVGA-UXGA, For ESP32, do not use sizes above QVGA when not JPEG. The performance of the ESP32-S series has improved a lot, but JPEG mode always gives better frame rates.
    //FRAMESIZE_QVGA,
    .jpeg_quality = 12, //0-63, for OV series camera sensors, lower number means higher quality
    .fb_count = 2,       //When jpeg mode is used, if fb_count more than one, the driver will work in continuous mode.
    .fb_location= CAMERA_FB_IN_PSRAM, 
    
    .grab_mode = CAMERA_GRAB_LATEST,
       
};

/*static camera_config_t camera_config_powersaveMode = {        
    .pin_pwdn = PWDN_GPIO_NUM,                    
    .pin_reset = RESET_GPIO_NUM,
    .pin_xclk = XCLK_GPIO_NUM,
    .pin_sccb_sda = SIOD_GPIO_NUM,
    .pin_sccb_scl = SIOC_GPIO_NUM,

    .pin_d7 = Y9_GPIO_NUM,
    .pin_d6 = Y8_GPIO_NUM,
    .pin_d5 = Y7_GPIO_NUM,
    .pin_d4 = Y6_GPIO_NUM,
    .pin_d3 = Y5_GPIO_NUM,
    .pin_d2 = Y4_GPIO_NUM,
    .pin_d1 = Y3_GPIO_NUM,
    .pin_d0 = Y2_GPIO_NUM,
    .pin_vsync = VSYNC_GPIO_NUM,
    .pin_href = HREF_GPIO_NUM,
    .pin_pclk = PCLK_GPIO_NUM,

    .xclk_freq_hz = 1,
    .ledc_timer = LEDC_TIMER_0,
    .ledc_channel = LEDC_CHANNEL_0,

    .pixel_format = PIXFORMAT_JPEG, //YUV422,GRAYSCALE,RGB565,JPEG
    .frame_size = FRAMESIZE_QVGA,    //QQVGA-UXGA, For ESP32, do not use sizes above QVGA when not JPEG. The performance of the ESP32-S series has improved a lot, but JPEG mode always gives better frame rates.
    //FRAMESIZE_QVGA,
    .jpeg_quality = 5, //0-63, for OV series camera sensors, lower number means higher quality
    .fb_count = 1,       //When jpeg mode is used, if fb_count more than one, the driver will work in continuous mode.
    .fb_location= CAMERA_FB_IN_PSRAM, 
    
    .grab_mode = CAMERA_GRAB_WHEN_EMPTY,
       
};*/



void initCamera() {    //erste initlailisierung, die methode  deinit die kamera am ende wieder zum energie sparen.  

  /*camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.frame_size = FRAMESIZE_240X240;
  config.pixel_format = PIXFORMAT_JPEG; //a lot faster than rgb
  //config.pixel_format = PIXFORMAT_RGB565; //for ai
  config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
  config.fb_location = CAMERA_FB_IN_PSRAM;
  config.jpeg_quality = 10;
  config.fb_count = 1;*/
  
  // if PSRAM IC present, init with UXGA resolution and higher JPEG quality
  //                      for larger pre-allocated frame buffer.

  // camera init
  esp_err_t err = esp_camera_init(&camera_config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;
  }else{
    Serial.println("Camera init succesfull");
  }
  
  camera_sign = true; // Camera initialization check passes
  s = esp_camera_sensor_get();
      // in sensor.h sind settings 
    //ausprobieren welche das beste bild erzeugen. jpeg quali von 5 ist schon sehr niedrig. dann lieber länger belichten und weniger gain. außerdem pixel binning bei hohen gain ausprobieren.
    
  s->set_brightness(s, 2);     // -2 to 2
  s->set_contrast(s, -1);       // -2 to 2
  s->set_saturation(s, 0);     // -2 to 2
  //s->set_special_effect(s, 2); // 0 to 6 (0 - No Effect, 1 - Negative, 2 - Grayscale, 3 - Red Tint, 4 - Green Tint, 5 - Blue Tint, 6 - Sepia)
  s->set_whitebal(s, 1);       // 0 = disable , 1 = enable
  s->set_awb_gain(s, 1);       // 0 = disable , 1 = enable
  s->set_wb_mode(s, 0);        // 0 to 4 - if awb_gain enabled (0 - Auto, 1 - Sunny, 2 - Cloudy, 3 - Office, 4 - Home)
  s->set_exposure_ctrl(s, 1);  // 0 = disable , 1 = enable
  s->set_aec2(s, 0);           // 0 = disable , 1 = enable
  s->set_ae_level(s, 0);       // -2 to 2
  s->set_aec_value(s, 1200);    // 0 to 1200
  s->set_gain_ctrl(s, 1);      // 0 = disable , 1 = enable
  s->set_agc_gain(s, 20);       // 0 to 30
  s->set_gainceiling(s, (gainceiling_t)4);  // 0 to 6
  s->set_bpc(s, 0);            // 0 = disable , 1 = enable
  s->set_wpc(s, 1);            // 0 = disable , 1 = enable
  s->set_raw_gma(s, 1);        // 0 = disable , 1 = enable
  s->set_lenc(s, 0);           // 0 = disable , 1 = enable
  s->set_hmirror(s, 0);        // 0 = disable , 1 = enable
  s->set_vflip(s, 0);          // 0 = disable , 1 = enable
  s->set_dcw(s, 0);            // 0 = disable , 1 = enable
  s->set_colorbar(s, 0);       // 0 = disable , 1 = enable
  // Initialize SD card
  if(!SD.begin(21)){
    Serial.println("Card Mount Failed");
    return;
  }
  uint8_t cardType = SD.cardType();

  // Determine if the type of SD card is available
  if(cardType == CARD_NONE){
    Serial.println("No SD card attached");
    return;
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

  sd_sign = true; // sd initialization check passes
  imageCount = countFiles("/bilder");
  //CamPowerSave();
}

// Save pictures to SD card
void photo_save(const char * fileName) {
  // Take a photo
  camera_fb_t *fb = esp_camera_fb_get();
  if (!fb) {
    Serial.println("Failed to get camera frame buffer");
    return;
  }
  if(fb->format==PIXFORMAT_GRAYSCALE){
    Serial.println("grayscale image detected converting to jpg");
    saveGrayscaleAsJpg(fb, fileName);
    esp_camera_fb_return(fb);
    return;
    }
  
  // Save photo to file  
  
  writeFile(SD, fileName, fb->buf, fb->len);
  
  // Release image buffer
  esp_camera_fb_return(fb);
  //Serial.println("Photo saved to file");

}

void photo_save(const char * fileName, camera_fb_t *fb) {  
  if (!fb) {
    Serial.println("invalid frame buffer received");
    return;
  }
  // Save photo to file    
  writeFile(SD, fileName, fb->buf, fb->len);

}

// SD card write file
void writeFile(fs::FS &fs, const char * path, uint8_t * data, size_t len){
    Serial.printf("Writing file: %s\n", path);

    File file = fs.open(path, FILE_WRITE);
    if(!file){
        Serial.println("Failed to open file for writing");
        return;
    }
    if(file.write(data, len) == len){
        Serial.println("File written");
    } else {
        Serial.println("Write failed");
    }
    file.close();
}

void readFile(){
    //File file = SD.open(path, FILE_WRITE);

}


String takePhotoforWebsite(){
    takePhotoToSD();
    return filename;
}

void takePhotoToSD() {        //takes photos and saves them to the sd card via photo_save
  // Camera & SD available, start taking pictures
  //CamFullPower();
  if(camera_sign && sd_sign){  

    sprintf(filename, "/bilder/image%d.jpg", imageCount);
    photo_save(filename);
    Serial.printf("Saved picture：%s\n", filename);      
    imageCount++;   

    
    //CamPowerSave();
    } else{        

      Serial.println("camera not active!! - - - trying to initialize");
      //initCamera();
    } 
  

}


void savePhotoToSD(camera_fb_t *fb) {        //receives framebuffer and saves the frame to the sd card via photo_save
  // Camera & SD available, start taking pictures

  if(sd_sign){  

    sprintf(filename, "/bilder/image%d.jpg", imageCount);
    photo_save(filename, fb);
    Serial.printf("Saved picture：%s\n", filename);      
    imageCount++;   


    } else{        
      Serial.println("sd card not found or not initialized");
    } 
  

}

/*void CamPowerSave(){ 
  
  
  esp_err_t err = esp_camera_deinit();
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;
  }

  

  //esp_err_t err2 = esp_camera_init(&camera_config_powersaveMode);
  if (err2 != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err2);
    return;
  }
}

void CamFullPower(){

  esp_err_t err = esp_camera_deinit();
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;
  }

 




    esp_err_t err2 = esp_camera_init(&camera_config);
  if (err2 != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err2);
    return;
  }
}*/

// Get an image from the camera module
TfLiteStatus GetImage(tflite::ErrorReporter* error_reporter, int image_width, int image_height, int channels, int8_t* image_data) {
  camera_fb_t* fb = esp_camera_fb_get();
  if (!fb) {
    Serial.println("no framebuffer recieved when trying to capture for ai");
    return kTfLiteError;
  } 

  // code for display support repurposed as image converter for rgb to grayscale
  for (int i = 0; i < kNumRows; i++) {
    for (int j = 0; j < kNumCols; j++) {
      uint16_t pixel = ((uint16_t *) (fb->buf))[i * kNumCols + j];
      //Serial.print("( ");
      //Serial.print(pixel);
      // for inference
      uint8_t hb = pixel & 0xFF;
      uint8_t lb = pixel >> 8;
      uint8_t r = (lb & 0x1F) << 3;
      uint8_t g = ((hb & 0x07) << 5) | ((lb & 0xE0) >> 3);
      uint8_t b = (hb & 0xF8);

      /**
       * Gamma corected rgb to greyscale formula: Y = 0.299R + 0.587G + 0.114B
       * for effiency we use some tricks on this + quantize to [-128, 127]
       */
      int8_t grey_pixel = ((305 * r + 600 * g + 119 * b) >> 10) - 128;
     //Serial.print(" | ");
      //Serial.print(grey_pixel);
      //Serial.print(" )");
     image_data[i * kNumCols + j] = grey_pixel;
     
    }    
  }
  
  /*
  for (int i = 0; i < kNumRows; i++) {
   for (int j = 0; j < kNumCols; j++) {
   Logbuch("(" + String(image_data[i * kNumCols + j]) + "),");
   }
   Logbuch("\n");
  }*/
  
  //TF_LITE_REPORT_ERROR(error_reporter, "Image Captured\n");
  // We have initialised camera to grayscale
  // Just quantize to int8_t

  
 

  esp_camera_fb_return(fb);
  /* here the esp camera can give you grayscale image directly */
  return kTfLiteOk;
}
// Gibt das AI-Eingabebild als ASCII-Art auf Serial aus.
// Aufruf nach GetImage() zum Debuggen.
void debugPrintImage(const int8_t* data, int width, int height) {
  // Stats
  int32_t sum = 0;
  int8_t vmin = 127, vmax = -128;
  for (int i = 0; i < width * height; i++) {
    sum += data[i];
    if (data[i] < vmin) vmin = data[i];
    if (data[i] > vmax) vmax = data[i];
  }
  Serial.printf("\n--- AI Image | %dx%d | min=%d max=%d mean=%d ---\n",
                width, height, vmin, vmax, (int)(sum / (width * height)));

  // ASCII-Art (jeden 2. Pixel in X und Y → 48x48 Zeichen)
  const char* map = "  ..::--==++**##@@";  // 18 Stufen, dunkel→hell
  const int nchars = 18;
  for (int y = 0; y < height; y += 2) {
    for (int x = 0; x < width; x += 2) {
      int idx = (data[y * width + x] + 128) * nchars / 256;
      if (idx >= nchars) idx = nchars - 1;
      Serial.print(map[idx]);
    }
    Serial.println();
  }
  Serial.println("--- End ---\n");
}
// Holt einen Frame und konvertiert ihn zu JPEG.
// Der Aufrufer MUSS *out per free() freigeben. true bei Erfolg.
bool captureJpeg(uint8_t **out, size_t *out_len) {
  if (!camera_sign) {
    Serial.println("captureJpeg: camera nicht initialisiert");
    return false;
  }
  camera_fb_t *fb = esp_camera_fb_get();
  if (!fb) {
    Serial.println("captureJpeg: kein framebuffer");
    return false;
  }

  bool ok;
  if (fb->format == PIXFORMAT_JPEG) {
    // schon JPEG -> kopieren, damit fb sofort zurück kann
    *out = (uint8_t *)malloc(fb->len);
    ok = (*out != nullptr);
    if (ok) { memcpy(*out, fb->buf, fb->len); *out_len = fb->len; }
  } else {
    // RGB565 / grayscale / yuv -> JPEG (quality 80)
    ok = frame2jpg(fb, 80, out, out_len);
    if (!ok) Serial.println("captureJpeg: frame2jpg fehlgeschlagen");
  }

  esp_camera_fb_return(fb);
  return ok;
}

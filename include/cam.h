#include <FS.h>
#include <SD.h>
#include <SPI.h>


#define CAMERA_MODEL_XIAO_ESP32S3
#include "esp_camera.h"
#include <camera_pins.h>



void writeFile(fs::FS &fs, const char * path, uint8_t * data, size_t len);
void photo_save(const char * fileName);
void initCamera();
void takePhotoToSD();
String takePhotoforWebsite();
void CamFullPower();
void CamPowerSave();
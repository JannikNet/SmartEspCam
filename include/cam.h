#include <FS.h>
#include <SD.h>
#include <SPI.h>


#define CAMERA_MODEL_XIAO_ESP32S3
#define TENSORFLOW_LITE_MICRO_EXAMPLES_PERSON_DETECTION_IMAGE_PROVIDER_H_
#include "esp_camera.h"
#include <camera_pins.h>

#include "tensorflow/lite/c/common.h"
#include "tensorflow/lite/micro/micro_log.h"
#include "esp_log.h"
#include "tensorflow/lite/c/common.h"
#include "tensorflow/lite/micro/micro_log.h"




void writeFile(fs::FS &fs, const char * path, uint8_t * data, size_t len);
void photo_save(const char * fileName);
int initCamera();
void takePhotoToSD();
String takePhotoforWebsite();
void CamFullPower();
void CamPowerSave();
TfLiteStatus GetImage(int image_width,
                      int image_height, int channels, int8_t* image_data);
size_t jpgCallBack(void * args, size_t index, const void* data, size_t len);
void save_grayscale(camera_fb_t *fb);
void saveGrayscaleAsJpg(camera_fb_t *fb, const char *path);
void debugPrintImage(const int8_t* data, int width, int height);
bool captureJpeg(uint8_t **out, size_t *out_len);
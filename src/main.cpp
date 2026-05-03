#include <Arduino.h>
#define REMOTEXY_MODE__ESP32CORE_BLE

#include <BLEDevice.h>

#define REMOTEXY_BLUETOOTH_NAME "RemoteXY"
#define REMOTEXY_ACCESS_PASSWORD "12345678"

#include <RemoteXY.h>
#include <FastLED.h> 



#pragma pack(push, 1)  
uint8_t const PROGMEM RemoteXY_CONF_PROGMEM[] =   // 104 bytes V19 
  { 255,5,0,0,0,97,0,19,0,0,0,108,101,100,95,99,111,110,116,114,
  111,108,115,0,31,1,106,200,1,1,3,0,6,6,6,96,96,2,24,12,
  33,114,40,10,199,30,26,108,101,100,49,0,108,101,100,50,0,108,101,100,
  51,0,108,101,100,52,0,108,101,100,53,0,108,101,100,54,0,108,101,100,
  55,0,108,101,100,56,0,97,108,108,95,108,101,100,115,0,4,13,139,83,
  14,128,2,26 };
  
// this structure defines all the variables and events of your control interface 
struct {

    // input variables
  uint8_t rgb_01_r; // =0..255 Red color value, from 0 to 255
  uint8_t rgb_01_g; // =0..255 Green color value, from 0 to 255
  uint8_t rgb_01_b; // =0..255 Blue color value, from 0 to 255
  uint8_t optionSelector_01; // from 0 to 9
  int8_t brightness; // from 0 to 100

    // other variable
  uint8_t connect_flag;  // =1 if wire connected, else =0

} RemoteXY;   
#pragma pack(pop)
 
/////////////////////////////////////////////
//           END RemoteXY include          //
/////////////////////////////////////////////



#define NUM_LEDS 8
#define DATA_PIN 4
CRGB leds[NUM_LEDS];


uint8_t curr_led = RemoteXY.optionSelector_01;
CRGB color = CRGB(RemoteXY.rgb_01_r, RemoteXY.rgb_01_g, RemoteXY.rgb_01_b);
int brightness;

bool is_option_changed() {
  return curr_led != RemoteXY.optionSelector_01;
}

bool is_color_changed() {
  if (color != CRGB(RemoteXY.rgb_01_r, RemoteXY.rgb_01_g, RemoteXY.rgb_01_b)
  or RemoteXY.brightness != brightness) {
    color = CRGB(RemoteXY.rgb_01_r, RemoteXY.rgb_01_g, RemoteXY.rgb_01_b);
    brightness = RemoteXY.brightness;
    return true;
  }
  return false;
}

float get_brightness_() { // 0 - 1
  return RemoteXY.brightness / 100.0;
}

void setup() 
{
  Serial.begin(9600);
  RemoteXY_Init ();  // initialization by macros 
  FastLED.addLeds<WS2812, DATA_PIN>(leds, NUM_LEDS);

}



void loop() 
{ 
  RemoteXYEngine.handler ();   

  if (is_option_changed()) {
    curr_led = RemoteXY.optionSelector_01;
  }

  if (is_color_changed()) {
    float b = get_brightness_();
    if (curr_led < 8) {
      leds[curr_led] = CRGB(RemoteXY.rgb_01_g*b, RemoteXY.rgb_01_r*b, RemoteXY.rgb_01_b*b);
    } else {
      for (int i = 0; i < 8; i++) {
        leds[i] = CRGB(RemoteXY.rgb_01_g*b, RemoteXY.rgb_01_r*b, RemoteXY.rgb_01_b*b);
      }
    }
  }
  
  FastLED.show();
  delay(100);
}


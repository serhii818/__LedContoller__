#include <Arduino.h>
#define REMOTEXY_MODE__ESP32CORE_BLE

#include <BLEDevice.h>

#define REMOTEXY_BLUETOOTH_NAME "RemoteXY"

#include <RemoteXY.h>
#include <FastLED.h> 

// RemoteXY GUI configuration  
#pragma pack(push, 1)  
uint8_t const PROGMEM RemoteXY_CONF_PROGMEM[] =   // 90 bytes V19 
  { 255,4,0,0,0,83,0,19,0,0,0,108,101,100,45,99,111,110,116,114,
  111,108,0,31,1,106,200,1,1,2,0,12,32,113,40,10,198,30,26,108,
  101,100,48,0,108,101,100,49,0,108,101,100,50,0,108,101,100,51,0,108,
  101,100,52,0,108,101,100,53,0,108,101,100,54,0,111,112,116,105,111,110,
  32,55,0,6,4,5,99,99,2,26 };
  
// this structure defines all the variables and events of your control interface 
struct {

    // input variables
  uint8_t optionSelector_01; // from 0 to 8
  uint8_t rgb_01_r; // =0..255 Red color value, from 0 to 255
  uint8_t rgb_01_g; // =0..255 Green color value, from 0 to 255
  uint8_t rgb_01_b; // =0..255 Blue color value, from 0 to 255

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

bool is_option_changed() {
  return curr_led != RemoteXY.optionSelector_01;
}

bool is_color_changed() {
  return color != CRGB(RemoteXY.rgb_01_r, RemoteXY.rgb_01_g, RemoteXY.rgb_01_b);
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
    leds[curr_led] = CRGB(RemoteXY.rgb_01_g, RemoteXY.rgb_01_r, RemoteXY.rgb_01_b);
    printf("Writing %d, %d, %d\n", RemoteXY.rgb_01_r, RemoteXY.rgb_01_g, RemoteXY.rgb_01_b);
  }
  
  FastLED.show();
  delay(500);
}


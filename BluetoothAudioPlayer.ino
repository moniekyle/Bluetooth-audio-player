//bluetooth speaker firmware. Kyle Monie

#include <Arduino.h>
#include <ESP_I2S.h>
#include <BluetoothA2DPSink.h>
I2SClass i2s;

const int sampleRate = 44100;  // settings
const uint32_t sampleCount = 512;
const int switchPin = 15;  //rotary encoder pins
const int clkPin = 13;
const int dtPin = 14;

const int bitclockPin = 12;  //amplifier pins
const int lrclockPin = 27;
const int dinPin = 26;

int prevVolume;  //system state variables
int mute;
int previousVol;
bool on;
int volume = 50;
double scale;
const int maxVolume = 100;  // volume clamps.
const int minVolume = 0;



BluetoothA2DPSink a2dp_sink;

void setup() {
  Serial.begin(115200);

  pinMode(switchPin, INPUT);

  pinMode(clkPin, INPUT);

  pinMode(dtPin, INPUT);

  i2s.setPins(bitclockPin, lrclockPin, dinPin);

  if (!i2s.begin(I2S_MODE_STD, sampleRate, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO)) {
    Serial.println("Failed to initialize I2S!");
    while (1)
      ;
  }

  a2dp_sink.set_stream_reader(audioCallback);
  a2dp_sink.start("Kyle Speaker");

  previousVol = digitalRead(clkPin);
}

int adjustVolume(int &previousVol) {

  

  int clkState = digitalRead(clkPin);


  if (previousVol == HIGH && clkState == LOW) {

    int dtState = digitalRead(dtPin);
  
    if (dtState != clkState) {
      

      volume += 10;
    } else {

      
      volume -= 10;
    }
    // Keep volume within 0 to 255 bounds
    if (volume > maxVolume) volume = maxVolume;
    if (volume < minVolume) volume = minVolume;
  }
  previousVol = clkState;

  // 2. Read the Push Button

  mute = digitalRead(switchPin);
  if (mute == HIGH) {
    volume = 0;  // Reset volume on press
    Serial.println("Reset Button Pressed!");
  }
  return volume;
}


size_t numSamples = sampleCount / sizeof(int16_t);
void audioCallback(const uint8_t *samples, uint32_t numSamples) 
{
  const int16_t *mySamples = reinterpret_cast<const int16_t *>(samples);
  scale = volume / 100.0; 
  for (size_t i = 0; i < sampleCount; ++i ) { 
    
    
    
    int16_t mySample = mySamples[i];  //dereferencing  and operating on the s16 bit sample 
    mySample = mySample * scale;

   i2s.write(
    reinterpret_cast<const uint8_t *>(&mySample), // converting it back to 8 bit
    sizeof(mySample));

   
  }
 
}





void loop() {

  // put your main code here, to run repeatedly:

  volume = adjustVolume(previousVol);
}


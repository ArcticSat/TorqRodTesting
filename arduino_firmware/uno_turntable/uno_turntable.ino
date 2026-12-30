/*
    Torque rod qualification test using Arduino Uno
    
    Libraries included:
    - SparkFun MMC5983MA Arduino Library
    - TB9051FTGMotorCarrier

    TB9051FTG drives the torque rod using PWM
    MMC5983 reads magnetic field during process
*/

#include <Wire.h>
#include "pwm.h"
#include <SparkFun_MMC5983MA_Arduino_Library.h> //Click here to get the library: http://librarymanager/All#SparkFun_MMC5983MA
#include <TB9051FTGMotorCarrier.h>

// TB9051FTGMotorCarrier pin definitions
static constexpr uint8_t pwm1Pin{9};
static constexpr uint8_t pwm2Pin{10};
static constexpr uint8_t ocmPin{A1};
// Button pin definition
const int buttonPin = 2;
const int LEDpin = 4;

// PWM objects for torq rod pins
PwmOut pwm1(pwm1Pin);
PwmOut pwm2(pwm2Pin);

// Instantiate TB9051FTGMotorCarrier
static TB9051FTGMotorCarrier driver{pwm1Pin, pwm2Pin, ocmPin};

// Instantiate MMC5983
SFE_MMC5983MA myMag;

// % duty cycle of PWM 
float throttlePercent = 10.0f;
int buttonState = 0;

void setup()
{
    // initialize the pushbutton pin as an input:
    pinMode(buttonPin, INPUT);
    // init LED pin as output:
    pinMode(LEDpin, OUTPUT);

    // init serial
    Serial.begin(115200);
    Wire.begin();
    // initialize the PWM with 60 Hz frequency and 0% duty cycle
    pwm1.begin(60.0f, 0.0f);
    pwm2.begin(60.0f, 0.0f);
    delay(500);
    // init sensor
    if (myMag.begin() == false)
    {
        Serial.println("MMC5983MA did not respond - check your wiring. Freezing.");
        while (true)
            ;
    }
    myMag.softReset();

    if (!myMag.isXChannelEnabled()){
        myMag.enableXChannel();
    }

    if (!myMag.areYZChannelsEnabled()){
        myMag.enableYZChannels();
    }
    // enable torq rod driver
    driver.enable();

}

void loop()
{
    int polarity = 1;
    int deMag_freq = 20;
    // read the state of the pushbutton value:
    buttonState = digitalRead(buttonPin);
    // do a current sweep, both polarities
    if (buttonState == 1){
        digitalWrite(LEDpin,HIGH);
        // .csv header
        Serial.println("polarity, duty_cycle, mag_X, mag_Y, mag_Z, full_field, current, bg_scaledX, bg_scaledY, bg_scaledZ");
        deMagnetize(deMag_freq);
        throttlePercent = 10.0f;
        
        for (int reading=0; reading<10; reading++){
            takeMeasurement(polarity);
            throttlePercent += 10.0f;
        }

        // let rod fully discharge
        delay(1000);
        deMagnetize(deMag_freq);
        throttlePercent = 10.0f;
        polarity = -1;
        
        for (int reading=0; reading<10; reading++){
            takeMeasurement(polarity);
            throttlePercent += 10.0f;
        }
        throttlePercent = 10.0f;
        
    }
    digitalWrite(LEDpin,LOW);
    
}


void takeMeasurement(int polarity){
    // # of readings to take
    int numReadings = 50;
    // background readings
    uint32_t backgroundX[numReadings], backgroundY[numReadings], backgroundZ[numReadings];
    // background average
    double bg_avgX = 0, bg_avgY = 0, bg_avgZ = 0;
    // sum of squares
    double Bx_bg_sq_sum = 0, By_bg_sq_sum = 0, Bz_bg_sq_sum = 0;
    // scaled background meas
    double bg_scaledX = 0, bg_scaledY = 0, bg_scaledZ = 0;
    float bg_scaledX1 = 0.0, bg_scaledY1 = 0.0, bg_scaledZ1 = 0.0;
    float bg_fullField = 0.0;
    // measurements readings
    uint32_t currentX[numReadings], currentY[numReadings], currentZ[numReadings];
    double avgX = 0, avgY = 0, avgZ = 0;
    double scaledX = 0, scaledY = 0, scaledZ = 0;
    float fullField = 0.0;
    // outputs
    double outX = 0, outY = 0, outZ = 0;
    float outFullField = 0.0f;
    float rodCurrents = 0.0f;
    float avgCurrent = 0.0f;

    myMag.performResetOperation();
    myMag.performSetOperation();

    // take background
    for (int i=0; i<numReadings; i++) {
        myMag.getMeasurementXYZ(&backgroundX[i], &backgroundY[i], &backgroundZ[i]);
        bg_avgX += (double)backgroundX[i];
        bg_avgY += (double)backgroundY[i];
        bg_avgZ += (double)backgroundZ[i];
        Bx_bg_sq_sum += (double)backgroundX[i]*(double)backgroundX[i];
        By_bg_sq_sum += (double)backgroundY[i]*(double)backgroundY[i];
        Bz_bg_sq_sum += (double)backgroundZ[i]*(double)backgroundZ[i];
    }
    bg_avgX = bg_avgX/numReadings;
    bg_avgY = bg_avgY/numReadings;
    bg_avgZ = bg_avgZ/numReadings;

    float Bx_bg_std = sqrt((Bx_bg_sq_sum / numReadings) - (bg_avgX * bg_avgX));
	float By_bg_std = sqrt((By_bg_sq_sum / numReadings) - (bg_avgY * bg_avgY));
	float Bz_bg_std = sqrt((Bz_bg_sq_sum / numReadings) - (bg_avgZ * bg_avgZ));
    // The magnetic field values are 18-bit unsigned. The _approximate_ zero (mid) point is 2^17 (131072).
    // Here we scale each field to +/- 1.0 to make it easier to convert to Gauss.
    //
    bg_scaledX = bg_avgX - 131072.0;
    bg_scaledX /= 131072.0;
    bg_scaledX *= 8000; // convert to mGauss
    bg_scaledY = bg_avgY - 131072.0;
    bg_scaledY /= 131072.0;
    bg_scaledY *= 8000; // convert to mGauss
    bg_scaledZ = bg_avgZ - 131072.0;
    bg_scaledZ /= 131072.0;
    bg_scaledZ *= 8000; // convert to mGauss
    bg_fullField = sqrt(pow(bg_scaledX,2) + pow(bg_scaledY,2) + pow(bg_scaledZ,2));

    // turn on torq rod
    if(polarity == -1){
        pwm2.pulse_perc(throttlePercent);
    }else{
        pwm1.pulse_perc(throttlePercent);
    }
    // charge torque rod
    delay(2000);
    
    // take readings
    myMag.performResetOperation();
    myMag.performSetOperation();
    for (int i=0; i<numReadings; i++) {
        rodCurrents += driver.getCurrent();
        myMag.getMeasurementXYZ(&currentX[i], &currentY[i], &currentZ[i]);
        avgX += (double)currentX[i];
        avgY += (double)currentY[i];
        avgZ += (double)currentZ[i];
    }

    avgCurrent = rodCurrents/numReadings;
    avgX = avgX/numReadings;
    avgY = avgY/numReadings;
    avgZ = avgZ/numReadings;

    // The magnetic field values are 18-bit unsigned. The _approximate_ zero (mid) point is 2^17 (131072).
    // Here we scale each field to +/- 1.0 to make it easier to convert to Gauss.
    //
    // Please note: to properly correct and calibrate the X, Y and Z channels, you need to determine true
    // offsets (zero points) and scale factors (gains) for all three channels. Futher details can be found at:
    // https://thecavepearlproject.org/2015/05/22/calibrating-any-compass-or-accelerometer-for-arduino/
    scaledX = avgX - 131072.0;
    scaledX /= 131072.0;
    scaledX *= 8000; // convert to mGauss
    scaledY = avgY - 131072.0;
    scaledY /= 131072.0;
    scaledY *= 8000; // convert to mGauss
    scaledZ = avgZ - 131072.0;
    scaledZ /= 131072.0;
    scaledZ *= 8000; // convert to mGauss
    fullField = sqrt(pow(scaledX,2) + pow(scaledY,2) + pow(scaledZ,2));

    // turn off rod
    pwm1.pulse_perc(0.0f);
    pwm2.pulse_perc(0.0f);
    // allow discharge
    delay(4000);

    outX = scaledX - bg_scaledX;
    outY = scaledY - bg_scaledY;
    outZ = scaledY - bg_scaledY;
    outFullField = sqrt(pow(outX,2) + pow(outY,2) + pow(outZ,2));

    Serial.print(polarity);
    Serial.print(", ");
    Serial.print(throttlePercent);
    Serial.print(", ");
    Serial.print(outX,3);
    Serial.print(", ");
    Serial.print(outY,3);
    Serial.print(", ");
    Serial.print(outZ,3);
    Serial.print(", ");
    Serial.print(outFullField, 3);
    Serial.print(", ");
    Serial.print(avgCurrent,3);
    Serial.print(", ");
    Serial.print(bg_scaledX,3);
    Serial.print(", ");
    Serial.print(bg_scaledY,3);
    Serial.print(", ");
    Serial.print(bg_scaledZ,3);
    Serial.println();
}



void deMagnetize(int freq_hz){
    throttlePercent = 100.0f;
    float period = 1.0f / freq_hz;
    float half_per = period / 2.0f * 1000.0f;

    while(throttlePercent > 0.0f){
        // Pos half cycle
        pwm1.pulse_perc(throttlePercent);
        delay(250);
        pwm1.pulse_perc(0.0f);

        pwm2.pulse_perc(throttlePercent);
        delay(250);
        pwm2.pulse_perc(0.0f);
        throttlePercent -= 10.0f;
    }
    // allow discharge
    delay(2000);
}

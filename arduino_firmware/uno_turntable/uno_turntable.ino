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

float throttlePercent = 10.0f;
int buttonState = 0;

void setup()
{
    // initialize the pushbutton pin as an input:
    pinMode(buttonPin, INPUT);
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
    Serial.println("MMC5983MA connected");

    // enable torq rod driver
    driver.enable();
    Serial.println("Driver enabled.");


    // take temp
    // int celsius = myMag.getTemperature();
    // float fahrenheit = (celsius * 9.0f / 5.0f) + 32.0f;

    // Serial.print("Die temperature: ");
    // Serial.print(fahrenheit, 0);
    // Serial.println("°F.");
}

void loop()
{
    int polarity = 1;
    // read the state of the pushbutton value:
    buttonState = digitalRead(buttonPin);
    if (buttonState == 1){
        Serial.println("polarity, duty_cycle, mag_X, mag_Y, mag_Z, full_field, current, bg_std_X, bg_std_Y, bg_std_Z");
        for (int reading=0; reading<10; reading++){
            digitalWrite(LEDpin,HIGH);
            takeMeasurement(polarity);
            throttlePercent += 10.0f;
            delay(1000);
        }
        // let rod discharge
        throttlePercent = 10.0f;
        polarity = -1;
        delay(2000);
        for (int reading=0; reading<10; reading++){
            digitalWrite(LEDpin,HIGH);
            takeMeasurement(polarity);
            throttlePercent += 10.0f;
            delay(1000);
        }
        throttlePercent = 10.0f;
        
    }
    digitalWrite(LEDpin,LOW);
    
}


void takeMeasurement(int polarity){
    int numReadings = 50; // # of readings to take
    // background readings
    uint32_t backgroundX[numReadings];
    uint32_t backgroundY[numReadings];
    uint32_t backgroundZ[numReadings];
    double bg_avgX = 0;
    double bg_avgY = 0;
    double bg_avgZ = 0;
    double Bx_bg_sq_sum = 0, By_bg_sq_sum = 0, Bz_bg_sq_sum = 0;
    double bg_scaledX = 0;
    double bg_scaledY = 0;
    double bg_scaledZ = 0;
    float bg_scaledX1 = 0.0;
    float bg_scaledY1 = 0.0;
    float bg_scaledZ1 = 0.0;
    float bg_fullField = 0.0;
    // measurements readings
    uint32_t currentX[numReadings];
    uint32_t currentY[numReadings];
    uint32_t currentZ[numReadings];
    double avgX = 0;
    double avgY = 0;
    double avgZ = 0;
    double scaledX = 0;
    double scaledY = 0;
    double scaledZ = 0;
    float fullField = 0.0;
    // outputs
    double outX = 0;
    double outY = 0;
    double outZ = 0;
    float outFullField = 0;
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
    // driver.setOutput(throttlePercent);
    if(polarity == -1){
        pwm2.pulse_perc(throttlePercent);
    }else{
        pwm1.pulse_perc(throttlePercent);
    }
    // get your hand out the way & charge torq rod
    delay(4000);
    
    // take readings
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
    // driver.setOutput(0.0);
    pwm1.pulse_perc(0.0f);
    pwm2.pulse_perc(0.0f);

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
    Serial.print(Bx_bg_std,3);
    Serial.print(", ");
    Serial.print(By_bg_std,3);
    Serial.print(", ");
    Serial.print(Bz_bg_std,3);
    Serial.println();
}

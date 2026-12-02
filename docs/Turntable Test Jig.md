Reusing Toby's acrylic turntable to make torque rod test jig
https://cad.onshape.com/documents/1616e0f6d3ea4f0d505bc2b6/w/396212abadb8205be1f32935/e/e30fcd8ee98e01943f91dc2a

NOTE: The VNH5019 and dc motor it drives are not included in the current design.
# Bill of Materials

## Mechanical
- Magnetometer mount
	- 4040 Al extrusion base
	- 3030 Al extrusion stand
	- 3D-printed sensor mount
- Acrylic turntable
	- Adopting design for this application
	- 28:1 worm/bevel gear
- Magnetorquer mount
	- 3030 Al extrusion stand
	- 3D-printed rod mount
- DC motor mount
	- 22 mm diameter

## Electrical
- Arduino Uno R4 Minima
	- https://docs.arduino.cc/hardware/uno-r4-minima/
- VNH5019-E motor driver (Pololu) 
	- https://www.pololu.com/product/1451
- Brushed DC Motor 350 RPM @ 12V
	- https://www.pololu.com/product/4882
	- planetary gearbox
	- encoded
- MMC5983MA Dev board
	- https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/338/MMC5983-B_UG_RevA.pdf
- TB9051FTG motor driver (Pololu)
	- https://www.pololu.com/product/2997
- Magnetorquer


# Pinout

## Control Signals

| Arduino | Peripheral     |
| ------- | -------------- |
| GND     | MMC5983 GND    |
| 3.3 V   | MMC5983 3V3    |
| SCL     | MMC5983 SCL    |
| SDA     | MMC5983 SDA    |
|         |                |
| GND     | TB9051FTG GND  |
| 5 V     | TB9051FTG VCC  |
| D5      | TB9051FTG PWM1 |
| GND     | TB9051FTG ENB  |
| 5 V     | TB9051FTG EN   |
| D6      | TB9051FTG PWM2 |
| A1      | TB9051FTG OCM  |
| 5 V     | TB9051FTG VIN  |
| GND     | TB9051FTG GND  |


## Power Signals

N/A

# Software

Libraries:
- Wire
- SparkFun_MMC5983MA_Arduino_Library
- TB9051FTGMotorCarrier


## Torq Rod Driver Philosophy (TB9051FTG)

### PWM
- +/-5V
- ~60 Hz
- Duty cycled

### MMC5983
- Bandwidth: 100 Hz
- ODR: 100 Hz





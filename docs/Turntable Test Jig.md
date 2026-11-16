Reusing Toby's acrylic turntable to make torque rod test jig
https://cad.onshape.com/documents/1616e0f6d3ea4f0d505bc2b6/w/396212abadb8205be1f32935/e/e30fcd8ee98e01943f91dc2a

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
- STM32F303K8 Nucleo MCU
	- https://external-content.duckduckgo.com/iu/?u=https%3A%2F%2Fwww.e-komponent.com%2FData%2FEditorFiles%2F%25C3%259Cr%25C3%25BCn_Resimleri%2FNUCLEO-F303K8%2520board%2520pinout.png&f=1&nofb=1&ipt=feaa8e72ee4c0382211a5d3deee5cc5fe2bb8a4b7ff694a53ddd37b4a37955fc&ipo=images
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

| STM32          | Peripheral        |
| -------------- | ----------------- |
| GND            | VNH5019 GND       |
| 3.3 V          | VNH5019 VDD       |
| PA8 (TIM1_CH1) | VNH5019 PWM       |
| PA7 (GPIO)     | VNH5019 INA       |
| PB0 (GPIO)     | VNH5019 INB       |
| PA0 (ADC1 IN1) | VNH5019 CS        |
|                |                   |
| GND            | MMC5983 GND       |
| 3.3 V          | MMC5983 3V3       |
| PB6 (I2C1_SCL) | MMC5983 SCL       |
| PB7 (I2C1_SDA) | MMC5983 SDA       |
|                |                   |
| GND            | TB9051FTG GND     |
| 5 V            | TB9051FTG VCC     |
| PA6 (GPIO)     | TB9051FTG PWM1    |
| GND            | TB9051FTG ENB     |
| PA9 (TIM1_CH2) | TB9051FTG EN      |
| PA10 (GPIO)    | TB9051FTG PWM2    |
|                |                   |
| PA5 (TIM2_CH1) | Motor encoder A   |
| PA1 (TIM2_CH2) | Motor encoder B   |
| GND            | Motor encoder GND |
| 3V3            | Motor encoder VDD |

## Power Signals

| External          | Device        |
| ----------------- | ------------- |
| 12 V Pow Supply + | VNH5019 VIN   |
| 12 V Pow Supply - | VNH5019 GND   |
| Motor 1           | VNH5019 OUTA  |
| Motor 2           | VNH5019 OUTB  |
| 5 V Pow Supply +  | TB9051FTG VIN |
| 5 V Pow Supply -  | TB9051FTG GND |

# Software

Low level drivers (PWM,GPIO) generated automatically by STM32CubeMX
- [x] Need to write convenient device drivers to run the 
- dc motor
- magnetorquer
See dc_motor.c in torqrod_winder for an example
Use TIM1 as clock source for *all* PWM
V_motor is 12 V
V_torqer is 5 V


### Motor Driver Philosophy

Set INA or INB HIGH for direction control, one or the other
PWM drives BOTH channels (look at \_\_HAL_TIM_SET_COMPARE, and the values passed to them)



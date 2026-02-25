\# 1 Common 

* \[ ] Student names and group number in title block
* \[ ] Battery fusing (this is mandatory)
* \[ ] Use serial wire debug interface for programming
* \[ ] 3.3V MCU regulator can be back driven (the CAT6219 can). Others may require a diode
* \[ ] Short circuit protection for MCU pio pins going to external headers
* \[ ] Battery voltage monitoring
* \[ ] The analogue inputs to the MCU do not exceed 3.3 V
* \[ ] LEDs for debugging (red and green)
* \[ ] pins for LED tape
* \[ ] Jumpers for mode configuration (at least 4 radio channel selectors)
* \[ ] test points
* \[ ] Ground test points
* \[ ] USB signals are not swapped
* \[ ] USB has series termination resistors (27 ohm)
* \[ ] usb set up for debug
* \[ ] Power supply filtering for radio (recommend ferrite bead or resistor in series with powerrail with parallel capacitor)
* \[ ] The radio needs to be connected to SPI pins (MISO/PA12, MOSI/PA13, SCK/PA14)
* \[ ] Radio IRQ connected to MCU PIO pin
* \[ ] Radio uses SPI clock (SCK) not the TWI clock (TWCK)
* \[ ] TWI uses TWCK0/PA4 and TWD0/PA3 or TWCK1/PB5 and TWD1/PB4.
* \[ ] SAM4S erase pin on testpoint
* \[ ] SAM4S has 12MHz crystal
* \[ ] Reset button connected to NRST pin
* \[ ] Power on/off button connected to WKUPn pin
* \[ ] Avoid PB4–PB5 for general I/O (they default to JTAG pins on reset but can be reconfigured in software)
* \[ ] Have external pull-down resistors to ensure chips are disabled on power-up
* \[ ] Have a few spare PIO pins connected to pads for last minute mods
* \[ ] serial wire debug connection set up



\# 2 Hat board

* \[ ] Drive circuit for piezo tweeter
* \[ ] Accelerometer nCS pin connected high to enable I2C operation
* \[ ] Pullup resistors on TWI (I2C) bus



\# 3 Racer board

* \[ ] Can isolate H-bridge and buck regulator with jumper or zero ohm resistors
* \[ ] MOSFET(s) for actuator (if use p-channel MOSFET need transistor to provide sufficient gate voltage to turn MOSFET off)
* \[ ] H-bridge driven by four PWM signals (it is best to use PWMHx, note PWMLx and PWMHx are complementary)
* \[ ] H-bridge AISEN and BISEN pins connected to ground (unless using current control)
* \[ ] bump sensor connection set up

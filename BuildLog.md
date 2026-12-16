## June 12th

All parts came in. Assembled mechanical [chassis](https://github.com/marcoavolpini/DriveWire/blob/main/Chassis.md).

## June 13th

Ran basic code on ESP32 board to show it is communicating properly with my computer over serial. 

## June 14th

Soldered dual motor driver board, and wired basic powertrain circuitry. Ran code to spin a motor, and touched two wires against contacts. Confirmed by doing so that the motor will go forward, and reverse based on the code written. 

## June 29th

Soldered 22 AWG automotive wire to the motor terminals, and wrapped joints in heat shrink wrap. Zip tied cables as needed to reduce strain on joints and keep good organization. 

Also soldered the current sensor board and time of flight sensor board. Soldered jumper wires to the battery pack with heat shrink at the joint for easy connection to power source. Battery pack secured to underside of chassis for lower centre of gravity, and breadboard mounted to top of chassis with adhesive. 

Wired up the full circuit minus the ToF sensor, and created much more in depth code that allows for user input in order to test circuit function. 

Ran into an issue where there was an audible buzzing, and no motor movement when expected with input. After some tinkering, I discovered that the PWM (pulse-width modulation) set at 90 was too low to overcome static friction, and the default frequency of 1kHz was causing the motor windings to vibrate and a frequency audible to the human ear. I adjusted the PWM duty value to 140 and this solved the issue. 

I now have a bug where one motor functions perfectly as expected, but the other is not responding to any inputs. I have two dual motor driver boards, so i tested between the two. I got slightly different results, but neither perfectly drove both motors. I still have to go through some more debugging, but at this point I am suspicious of the motor driver board. 

<p align="center">
  <img src="Images/DriveWireStatus06.29.jpg" width="300">
</p>

# July 1 - July 3
I learned SolidWorks with the goal of 3D printing a professional demo [support stand](https://github.com/marcoavolpini/DriveWire/blob/main/Mechanical/Support-Stand.md) for DriveWire. I need the wheels to be suspended off the ground so that I can debug and demo properly. By July 3rd, using reference planes, sketch tools, and the rib feature, along with basic structural analysis, this is the stand that I produced:

<p align="center">
  <img src="Images/DriveWireStandFinal.png" width="500">
</p>

Also sliced design, and started 3D printing process using black PLA on the Raise3D E2 printer. Supports off to avoid scarring small details, and a 9 hour estimated print time. 

# July 6
3D printer error occured, and print stopped early. I restarted the print and it is going well so far and is 83.5% complete. Here is an image of the progress: 

<p align="center">
  <img src="Images/stand-printing.gif" width="500" alt="DriveWire support stand 3D printing">
</p>

I noticed the bottom corners lifting slightly due to shrinkage during cooling. The part will likely be functional, but for future iterations I will explore solutions such as increased temperature on the heating bed (was 65 degrees for this print), use of brim, and other print settings to improve first layer adhesion. 

# July 7th
I was able to pick up the successful print for the stand: 

<p align="center">
  <img src="Images/DWStandPrintOutside.jpg" width="600" alt="DriveWire printed stand product">
</p>

After testing, the chassis sits perfectly mounted on the stand and seems extremely stable. This will become the testbench where I can continue the debugging and bring-up process. Next step is to debug one motor not recieving power. 

# July 8th
Began debugging the issue where one motor isn't recieving power. 
Debugging extended video: [DriveWire V1 Debugging - Motor Power Issues](https://youtu.be/vDU9MoDfNq8?si=B3OYoYzJ7QpWY6p5)

During previous tests, I confirmed that both DC motors function correctly, and that the 22 AWG automotive wire and soldered motor terminal connections are not the source of the issue.

The suspected failure point was the dual motor driver board. To isolate the issue, I tested whether the fault followed the ESP32 control inputs or stayed with the motor driver output channel.

Before debugging, only the left motor was receiving power. However, its polarity was reversed relative to the firmware command.

First, I swapped the motor driver input signals. After this change, the left motor still ran, but its polarity changed. The right motor remained off. This suggested that the ESP32 control signals were not the main issue, since changing the input mapping affected the working motor but did not restore the inactive motor.

Next, I swapped the motor outputs. After swapping the outputs, the left motor no longer worked, while the right motor began working with reversed polarity. This confirmed that the fault stayed with one output channel of the motor driver board, rather than following the motor, wiring, or ESP32 control signals.

I inspected the driver board visually, but did not find any obvious solder bridges or damaged connections. The issue may be internal to the H-bridge or motor driver IC.

As a temporary workaround, I added the backup dual motor driver board. This second board also appears to have only one fully functional output channel, so each board is now driving one motor using its working channel. Both boards are powered from the same motor supply rail, which was approximately 6.24 V during testing, and both boards share a common ground with the ESP32.

With this setup, both wheels now spin correctly, and the forward, reverse, and pulse commands function as intended.

### New bug discovered: 
The turning commands are currently producing incorrect behavior.

For the right turn command, R, the left wheel spins backward, which suggests its polarity or logic is inverted. However, the right wheel also spins backward.

For the left turn command, L, the right wheel still spins backward, while the left wheel spins forward. The left wheel behavior appears to be an inverted polarity issue, but the right wheel not changing direction between L and R suggests that there may also be a firmware mapping or command logic issue.

The next debugging step is to verify the motor direction mapping in firmware and create a simple truth table for each command, showing the expected and actual direction of each wheel.

| Command | Expected Left | Expected Right | Actual Left | Actual Right |
| ------- | ------------- | -------------- | ----------- | ------------ |
| F       | forward       | forward        | forward     | forward      |
| B       | backward      | backward       | backward    | backward     |
| L       | backward      | forward        | forward     | backward     |
| R       | forward       | backward       | backward    | backward     |


# July 20th
I designed a first version of the schematic of the main battery power architecture in Altium for the first DriveWire custom PCB. 

<p align="center">
  <img src="Images/Battery Power Circuit Schematic Jul 20.png" width="500">
</p>

Battery power comes in through the 2-pin screw terminal connector rated for 300 V and 12 A as per UL standards, with 20mOhm contact resistance. The negative terminal goes to ground and the positive terminal immediately goes to the main fuse. 

For now, I chose the 3568 Keystone fuse holder while planning on using a 5 A MINI Blade Fuse from Littelfuse, rated for 32 V DC. Here is the TCC curve from the spec sheet (looking at the 5 A curve): 

<p align="center">
  <img src="Images/TCC curve 5A fuse.png" width="500">
</p>

Then the fused battery voltage is fed into the drain of a AOD4185 PMOS. This MOSFET is being used for reverse polarity protection, if the battery were to be connected the wrong way. It works by connecting its gate to ground, so that if battery voltage is connected properly, it brings VD high, and allows current to flow through the transistor's body diode to bring up the voltage at the source, VS. As the source voltage increases via the body diode, |VGS| increases, which forms the low resistance channel allowing current to then properly flow through. If the battery was connected the wrong way initially, VD would be negative VBAT, and then the body diode would be reverse biased and no current would flow through to change VS. 

After the reverse polarity protection, I added one more AOD4185 PMOS for the main mechanical power switch. This is because the selected EG1218 slide switch is rated for only 200 mA at 30 VDC, so it is not suitable for carrying the several amps that the complete system could draw. Instead the mosfet handles the current and the SPDT switch controls gate biasing. When the SPDT switch is switched to ground, VGS is at its largest magnitude and the mosfet conducts current, however when the switch is switched to connect to the source, VGS is zero, and no current flows, shutting the circuit power off. 

I am currently considering adding the ability for the ESP32 WROOM module to shut down the main power electronically. 

Then we get to the main VBAT bus, which has just a bit under full battery voltage (with minor losses from the circuitry above), protected from major short circuit currents through the main fuse, reverse polarity connections through the reverse connected PMOS, and controlled by a main switch through a second PMOS. 


# July 23rd
Wired the ToF distance sensor board (VL53L1X board). 

<p align="center">
  <img src="Images/Wired ToF.JPG" width="400">
</p>

Secured the sensor to the front of the chassis facing forward to detect objects in front of DriveWire. Used a temporary adhesive, which has the sensor secured in the appropriate position, however I am realizing a 3D printed bracket to hold the sensor board in the future would be a much more satisfying solution.

I will now begin working on the firmware to test the sensor. 

Later I finished writing a simple test file stored in the project as a .txt file under the TestFiles folder. It prints distance in both mm and cm over serial taking measurements at a frequency of 1 Hz. Here are some of the readings from the test run: 

<p align="center">
  <img src="Images/ToF_test_readings_serial.png" width="600">
</p>

I also tested the maximum range with the physical hardware: 

<p align="center">
  <img src="Images/ToF_test_maxrange.png" width="600">
</p>

Under the tested indoor conditions and target surface, reliable readings were observed up to approximately 1.3 m. DriveWire should be able to brake in that distance if an object is detected in its path, though more testing will need to be done to confirm. 

A video of this process can be found [here](https://youtube.com/shorts/BkFgAW3W1bs?feature=share).


# July 24th
Completed the firmware for motors.cpp and motors.h, and wrote a couple test files to confirm function of driving both motors, reversing, coasting and braking at different speeds. 

Also wrote a test file that compares breaking to coasting from full speed. The Brake command drives both motor terminals high, effectively shorting the winding and causing the Back EMF to resist any rotation in the wheels. 

I observed the brake command bringing the wheels to a stop much quicker and more aggresively than the coast command from full speed. 


# July 29th
I investigated an audible beeping noise produced by both motors during low duty PWM operation. The initial hypothesis was that the default PWM carrier frequency was within the audible range, causing periodic current and torque ripple to mechanically excite the motor windings, housing, or gearbox.

The existing motor-control implementation used analogWrite(), which implicitly configured the ESP32-S3 LEDC peripheral at approximately 1 kHz with 8-bit duty resolution. I replaced this with explicit LEDC configuration using ledcSetup(), ledcAttachPin(), and ledcWrite().

During implementation, I determined that the project uses Arduino-ESP32 core 2.0.17. An earlier attempt had followed the newer Arduino-ESP32 3.x API, which uses functions such as ledcAttach(). That API was incompatible with the installed 2.x framework and caused the previous implementation to fail. Updating the code to use the correct version-specific LEDC functions resolved the configuration issue.

The 8-bit resolution was preserved so that existing motor commands remained on the same 0–255 duty scale.

To test the hypothesis, I held the motor duty command constant and increased the PWM frequency while listening for changes in the motor tone.

| PWM frequency | Observed result                                          |
| ------------: | -------------------------------------------------------- |
|         1 kHz | Clearly audible baseline tone                            |
|         2 kHz | Tone increased to approximately twice the original pitch |
|         4 kHz | Higher-pitched audible tone                              |
|         8 kHz | Audible, but significantly higher pitched                |
|        12 kHz | Faintly audible                                          |
|        17 kHz | Barely audible                                           |
|      17.5 kHz | Effectively unnoticeable during testing                  |
|        18 kHz | Effectively inaudible                                    |

The observed tone consistently increased with PWM frequency, strongly supporting the hypothesis that the noise was caused by PWM-driven electromechanical vibration.

A PWM frequency of **17.5 kHz** was selected as the current operating point because it was effectively inaudible during testing while remaining slightly below 18 kHz to avoid introducing unnecessary switching losses in the motor driver. Both motors were also tested at the maximum 8-bit duty command of `255`, and both operated correctly at the new frequency.

This change resolved the audible motor noise issue and replaced the implicit Arduino PWM configuration with an explicit, configurable motor-control implementation.

### Follow-up testing

Further testing will compare the minimum reliable motor-starting duty at 1 kHz and 17.5 kHz. This will help determine whether the higher switching frequency affects low-speed startup behaviour and whether a minimum-duty mapping or short startup-boost strategy is required.


# July 31
Wrote `sensors.h` and began `sensors.cpp`. For DriveWire V1, I currently have two sensors for telemetry: The INA219 gives me both bus voltage and current readings, and the VL53L0X gives me ToF distance in mm directly outward from the front of the chassis. 

Today I wrote the firmware to refresh system current, voltage and power data through the INA219 sensor using I2C protocol. I also wrote a simple test file to see its function under normal healthy operation: 

<p align="center">
  <img src="Images/Serial INA219 Test.png" width="600">
</p>

Also wrote a test file to test the fault functionality of sensors.cpp for the INA219 sensor. I let it run one telemetry data refresh, then I unplugged the sensor from its 3v3 power supply. It then reported the fault as expected, first outputting three Wire related errors, then confirming that the INA219 is offline, and that the refresh failed:

<p align="center">
  <img src="Images/Serial INA219 Test for Fault.png" width="600">
</p>

# August 1
Updated sensors.cpp `refreshElectricalTelemetry()` so it now immediately returns false after first failed poll, and the test file now shows values previous to sensor failure remain saved: 

<p align="center">
  <img src="Images/electricalTelemetryRefreshFullFunctionalityTest.png" width="600">
</p>

Build the `refreshDistanceTelemetry()` function, as well as the `refreshAllSensors()` function. That is the completed version of sensors.cpp for DriveWire V1, subject to testing of course. In the reasonably near future adding encoders would be very beneficial, in which case this file will be updated. 

I also designed a ToF telemetry  test file. 

I tested the ToF telemetry by giving it valid measurements first, then gave it a distance outside its range (confirming it retains the last valid value and outputs a message about an invalid measurement), and then unpluging it to see it update its status to offline. Everything seems good. I did note a difference between the INA219 and teh VL53L0X upon connecting them back to power during these tests. Read more about that in the [debugging](https://github.com/marcoavolpini/DriveWire/blob/main/Debugging.md) file. 

I also wrote a file to read one of the INA219 registers using only Wire for I2C, just as a debugging file for my own use. I appended a similar function to `sensors.cpp`. I will likely remove this and keep both as `.txt` files in my `TestFiles` folder, to avoid mixing use of libraries and lower level handwritten I2C firmware. Outputs of this explicit implementation resulted in the same voltage values as reading through the Adafruit library: 

<p align="center">
  <img src="Images/INA219_using_Wire.png" width="400">
</p>


# August 10
Updated main.cpp to prepare for operation over serial, and FreeRTOS implementation. Also added [Hardware](https://github.com/marcoavolpini/DriveWire/tree/main/Hardware) folder containing early existing Altium PCB files, as well as a mechanical CAD folder containing the existing [Support Stand CAD](https://github.com/marcoavolpini/DriveWire/tree/main/Mechanical/CAD/Support%20Stand). 


# August 13
Implemented the first RTOS task in DriveWire using FreeRTOS. A dedicated Sensor Task now refreshes the INA219 and VL53L0X every 1.5 seconds using `xTaskDelayUntil()`, then publishes the latest `DriveWireState` snapshot through a single item FreeRTOS queue. The Arduino `loop()` receives and prints an independent copy, preventing it from reading the shared state while sensor data is being updated (avoids data race). The firmware builds successfully and was verified with live sensor telemetry.

# September 12
Added the INA219BIDR chip and surrounding circuitry with a tentative 20 mOhm shunt value and 20K I2C pullups (ToF already has SDA and SCL pullups). 

Created the main VBAT_BUS that is fused, switched and protected from reverse polarity. This will feed into a 3V3 buck converter to power sensors and the ESP32 WROOM module. It also feeds a TPS2121 power mux IC both directly and through a 6V buck converter for motor power and a hardware boost mode (rather than PWM control which is not as perfect of a solution. 

<p align="center">
  <img src="Images/Sept12PowerSch.png" width="400">
</p>

Also tested the system stall current using the new 2S LiPo pack charged to around 7.8 V unloaded (value from testing with my DMM). Can view a YouTube video of the test [here](https://youtu.be/42B50RET46Q?si=w4cIeANYq-4YvmkY). 

The terminal output was as such: 
`DriveWire I2C Firmware Starting... 
Sensors Initialized... 
Program starting... 
Battery voltage: 0.89 V 
Battery current: -0.30 mA 
Distance in front: 315 mm 
Battery voltage: 7.50 V 
Battery current: 324.90 mA 
Distance in front: 139 mm 
Battery voltage: 7.51 V 
Battery current: 264.70 mA 
Distance in front: 319 mm 
Battery voltage: 7.50 V 
Battery current: 293.40 mA 
Distance in front: 233 mm 
Battery voltage: 6.39 V 
Battery current: 1341.40 mA 
Distance in front: 218 mm 
Battery voltage: 7.56 V 
Battery current: 272.20 mA 
Distance in front: 249 mm 
Battery voltage: 6.39 V 
Battery current: 1330.80 mA`

Only two stall currents were captured, with both readings being very similarly between 1.3 and 1.4 amps. This is helpful for PCB component selection when knowing what current ratings have acceptable overhead. 

Something I need to confirm in the future is why the battery sagged by ~1.2 V. It could very possibly be due to my prototype setup with jumpers and a breadboard, but I can confirm with my DMM measuring the power bus during a stall to see voltage. 

# September 14
I retested the stall current with the LiPo pack, and got similar values. This time, I also measured the power rails with a DMM to see if the ~1.2 V voltage drop seen by the INA219 was due to prototype imperfections and resistances, or if the battery was sagging a concerning amount. The power rails (connected directly to battery terminals), went from 7.78 V normal operation to 7.34 V during stall current. So the 6.39 V readings I have been seeing during these tests are due to losses in the circuitry rather than an issue with the battery. This inefficiency is expected to be entirely resolved by the PCB. 

*Todo: consider OV2 battery voltage interlock system with mosfet and microcontroller control*

I decreased the INA219 telemetry period to 0.1s and updated the test in main.cpp to get a stall current plot. Plotted it in MATLAB (relevant files found in Hardware > TestFiles): 

<p align="center">
  <img src="Images/StallCurrentPlot.png" width="600">
</p>

I also completed the Power schematic with some tentative values upon further testing: 

<p align="center">
  <img src="Images/TentativePowerSchematic.png" width="600">
</p>


# September 22
Designing 6V buck converter circuit. Chose TPS62130ARGTR. 

# September 24
Almost finished 6V buck converter schematic. Made soft start capacitor decision, designed voltage divider with 130k and 20k ohm resistors for enough current for stability, without wasting too much energy or degrading thermal performance. All pins complete other than SW: 

<p align="center">
  <img src="Images/6V_buck_schematic_sep24.png" width="600">
</p>

# September 25
Selected inductor based on saturation current, RMS current, DCR, size, shielding and other conditions determined necessary for the 6V buck design. Had to create a custom footprint referencing the datasheet: 

<p align="center">
  <img src="Images/AltiumFootprintInductor.png" width="600">
</p>

# October 10
Chose smaller footprint inductor that still met needs for the 6 V buck. Also chose output capacitor and verified its ESR and DC bias derating capacitance to ensure it will minimize voltage ripple for the motors. 

# October 11
Finalized provisional schematic for 6 V buck, including using two 22 uF capacitors in parallel for input decoupling for 8.7 uF total at 8.4 VDC bias, to come closer to the IC datasheet 10 uF recommendation. 

Starting work on the 3.3 V buck. Determined current limit: 
<p align="center">
  <img src="Images/3V3_current_capacity.png" width="600">
</p>

Also decided that a future Raspberry Pi integration would make more sense designing an additional buck breakout board for the 5 V power supply, feeding from battery voltage off a connector of the main PCB. Not worth designing an LDO or another buck with different current limits for a potential future design, when a breakout board could easily solve the problem and only require a connector for this PCB. 

The 3.3 V buck is complete, so the DriveWire power converter schematics are complete: 
<p align="center">
  <img src="Images/Buck_Converters_Schematic.png" width="600">
</p>

# October 13
ESP32 schematic started; power, ground and input capacitors, as well as RESET and BOOT buttons in place. 

# October 14
UART male header pin footprints for future adapter option; won't be soldered in immediately. USB connector also wired. 

3V3 supply power mux created and completed. Prioritizes using 5 V USB power through the 3.3 V buck, but switches to LiPo input when USB is disconnected. 

# October 15
ESP32 schematic complete: 

<p align="center">
  <img src="Images/ESP32_Schematic.png" width="600">
</p>

Featuring: 
- Native USB programming with ESD protection
- Backup UART programming/debug header
- Manual BOOT and RESET
- All four motor PWM signals
- I²C for INA219 and VL53L0X
- Power-good, boost-control and mux-status signals
- Two removable motor thermistors
- Eight spare GPIOs, including three ADC1 channels
- External JTAG header
- Dual I²C expansion interface

# October 19
Worked on the buck converters' input hot loops, placing the input capacitors close to the ICs with short, wide copper connections to minimize loop area and parasitic inductance. Added local ground-return paths and thermal vias in the exposed ground pads for heat spreading. The 3.3 V buck section is shown below:

<p align="center">
  <img src="Images/Buck_Hotloop_Oct19.png" width="600" alt="3.3 V buck input hot loop with close input capacitors, wide copper routing and thermal vias">
</p>

# October 20
Completed routing for the first DriveWire custom PCB, including the power converters, motor drivers and ESP32 interfaces.

<p align="center">
  <img src="Images/PCB_Routing_Complete_Oct20.png" width="600" alt="DriveWire custom PCB with routing complete">
</p>

Filled unused bottom-layer space with a GND pour and added via stitching to improve copper balance for manufacturing and ground-return continuity for signal integrity. DRC now reports zero active violations (19 waived).

<p align="center">
  <img src="Images/PCB_GND_Pour_Oct20.png" width="600" alt="DriveWire PCB with bottom-layer GND pour and via stitching">
</p>

The first DriveWire PCB design is complete, pending final checks. Planning to submit it for fabrication shortly.

<p align="center">
  <img src="Images/DriveWire_Top_Render_Oct20.png" width="600" alt="Top-view 3D render of the completed DriveWire PCB design">
</p>


# October 21
Added a dedicated [FreeRTOS motor task](Firmware/src/main.cpp) with a single-item command queue and separate motor/sensor state. The task applies left/right PWM commands and coasts both motors if no new command arrives within 500 ms.

Added a temporary test that waits five seconds, then sends PWM 140/255 to both motors every 100 ms for two seconds before stopping commands to exercise the timeout. Sensor telemetry continues alongside the motor task.


# October 23
DriveWire sent to fab! 

<p align="center">
  <img src="Images/JLC_confirmation.png" width="600" alt="JLC PCB order confirmation screen">
</p>

# October 31
DriveWire PCB recieved! 

# November 1
Soldered some of the components onto the board. measured resistance using the DMM between the VBAT and GND rails, and it was in the sevaral kOhm range as expected. Connecting battery voltage, I measured 7.88 V at Q2 source which is perfect. 

I also similarly measured the 3.3 V rail to GND for resistance to check for shorts, and it was also in the several kOhm range, so I connected USB-C to my laptop, and measured 3.31 V across the 3.3 V rail at the ESP32 test point. 

<p align="center">
  <img src="Images/PCB_soldering_nov1.jpg" width="300" alt="JLC PCB order confirmation screen">
</p>

Included the [Python telemetry tool](Firmware/tools/telemetry.py) for live serial plotting, CSV logging and basic post-run analysis of voltage, current and distance. Verified on the USB-powered breadboard prototype.

<p align="center">
  <img src="Images/Live_Serial_Telemetry.png" width="600" alt="Live voltage, current and distance plots from the DriveWire breadboard prototype">
</p>

# November 4
Flashed the firmware onto the custom PCB and verified I²C communication with the onboard INA219. Live telemetry is streaming over USB-C into the Python plotting tool. Testing was done on USB power with the battery and distance sensor disconnected. Also verified 6.02 V on the 6 V buck rail while on battery power. 

<p align="center">
  <img src="Images/PCB_Live_Telemetry_Nov4.png" width="600" alt="Telemetry plots from the DriveWire custom PCB over USB with the battery and distance sensor disconnected">
</p>

# November 5
Connected the VL53L0X ToF sensor to the custom PCB's I²C headers and confirmed live distance readings alongside battery voltage and current in the Python telemetry plots.

Got both motors running through the FreeRTOS motor task on the custom PCB. Initially neither motor moved, even though serial debugging showed the task receiving PWM commands and reaching `drive()`. Tracing the schematic revealed that the DRV8833's active-low `nSLEEP` input is connected to ESP32 GPIO38 and held low by R32. The firmware was never waking the driver. Added the wake sequence to `initializeMotors()`: set the PWM outputs to zero, drive GPIO38 high, then wait 2 ms. Both motors responded after this change.

The first stall plots also exposed a current-scaling mismatch: the Adafruit INA219 default calibration assumes a 100 mΩ shunt, while the PCB uses 20 mΩ. Corrected the firmware to calculate current directly from the measured shunt voltage using `I_mA = Vshunt_mV / 0.020`, which also corrects the calculated power. This fixes the nominal scale; comparison against a reference current measurement is still to come.

Captured a corrected 6 V motor-supply stall run with a **1.503 A peak battery-side current** and battery voltage dipping from approximately **7.69 V to 7.46 V**, then recovering after the the motors were set back to coast. These are battery-side measurements, not individual motor currents or a measurement of the 6 V rail under load. [Corrected CSV capture](Firmware/6VStallRunCorrected.csv).

<p align="center">
  <img src="Images/6VStallCorrected.png" width="720" alt="November 5 stall capture with corrected 20 milliohm current scaling: battery voltage, battery current and front distance">
</p>

The firmware still uses a temporary timed motor test. Next is custom PWM command input through the existing motor-command queue, followed by Wi-Fi control and the web dashboard.

# November 18

The ESP32-S3 joined the apartment Wi-Fi in station mode and served a [basic DriveWire dashboard](Firmware/include/dashboard.h). Verified that the page loaded in a browser and that pressing Forward drove the motors through the existing FreeRTOS motor-command queue.

Added a Stop button that queues active braking and press-and-hold logic that sends Forward about every 100 ms and requests Stop on release. The motor task still coasts after 500 ms without a command. The apartment Wi-Fi made sustained testing inconsistent, so the next step is to verify hold, release, and timeout behavior with the ESP32 hosting its own Wi-Fi network.

# November 25

Started out just trying to get off the building Wi-Fi and got through way more than expected. The ESP32 now hosts its own DriveWire network, and the phone controls felt almost instant. The [dashboard](Firmware/include/dashboard.h) fills the phone screen with eight hold-to-drive buttons for forward, reverse, pivots, and diagonal turns, plus Stop in the middle. Tamed most of Safari's long-press highlighting too.

Got both motor thermistors reading in the serial telemetry on GPIO1 and GPIO2. The right channel was stuck at 0 V until I moved the leads. Snapping the pre-crimped wires into the JST-PH housings gave both sensors a proper plug, and both were reading around 22 °C on the bench.

Got the first Boost toggle talking to the firmware. It changes color when the ESP32 accepts the request, and the motor task reads it from a separate queue. Added basic temperature checks and a boost shutoff when drive commands time out. The temperature trip and motor supply switching still need bench testing.

Tracked down two bugs along the way. The fault task was looping so fast that the watchdog reset the ESP32 even with boost off. A 100 ms delay fixed the busy loop. The Boost button also needed its HTTP route registered before the board could accept the request.

# December 4

Got a lot of the dashboard done today. The ESP32 now serves live telemetry to the browser, which draws rolling 30-second plots for battery current, voltage, and distance in centimeters. Battery power gets a live readout in watts, and the two motor temperature readings use a short moving average so they’re easier to read.

Added keyboard driving with WASD and diagonal shortcuts, Space to stop, and B to toggle Boost. The laptop layout puts the controls beside the plots for the demo, while the phone layout puts the touch controls up top. I also added a small PWM plot under the drive pad. It shows the slight left/right trim when driving straight and the two motors going in opposite directions during a pivot.

Here’s the “finished” laptop dashboard for now. I might still add a couple of status readouts for Boost and fault monitoring.

<p align="center">
  <img src="Images/FinishedDashboardLaptop.png" width="960" alt="DriveWire laptop dashboard with Boost armed, forward-right active, and live motor PWM, battery, distance, and temperature telemetry">
</p>


# December 9
New wheels and motors. 


# December 16
Started working on SolidWorks design for the battery enclosure. I measured holes in the chassis and created a cradle with a sliding clamp that I plan on 3D printing and using to secure the battery pack. 

<p align="center">
  <img src="Images/basic_battery_assembly.png" width="700" alt="Work-In-Progress SolidWorks battery enclosure CAD with sliding clamp in place (SolidWorks Assembly file screenshot)">
</p>

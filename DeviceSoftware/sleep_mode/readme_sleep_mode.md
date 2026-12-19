Sleep Mode Sample Code
======================
NOTE: If you use this sample application for your own purposes, follow the
licensing agreement specified in `Software Use Agreement - use and` 
`accept (ONIPLAW 08142020).pdf` in the root directory of the installed CMSIS-Pack.

Overview
--------
This sample project demonstrates a basic application that:

 1. Starts in Run Mode

 2. Enters Sleep Mode
 
 3. Once any wakeup source is triggered, wakes up and goes back to Run Mode

 4. Goes back to Step 1
 
The source code exists in `app.c`.

Options available for Sleep modes in `app.h`:  
  - Sleep and wakeup from Flash with reset: in `app.h`, define `SLEEP_MODE_TEST` using
    `SLEEP_MODE_TEST_NO_RETENTION`.
  - Sleep and wakeup from RAM: in `app.h`, define `SLEEP_MODE_TEST` using
    `SLEEP_MODE_TEST_MEMORY_RETENTION`.
  - Sleep and wakeup with core retention: in `app.h`, define `SLEEP_MODE_TEST` using
    `SLEEP_MODE_TEST_CORE_RETENTION`.
    
**Note:** when using RSL15 with minor revision 0x00 and selecting 
`SLEEP_MODE_TEST_NO_RETENTION`, the system performs a 
system reset each time the system wakes up from the Sleep Mode. As a result, 
the `ACS_WAKEUP_CTRL` register is reset and the program is unable to 
distinguish which wakeup source has caused the wakeup event. If you wish to 
maintain the wakeup state information, the charge pump must be enabled in Sleep 
Mode by setting `CHARGE_PUMP_CFG` to `CHARGE_PUMP_ALWAYS_ENABLE` (before 
entering the Sleep Mode). This ensures that there is no system or power-on 
reset on wakeup. Refer to the `RSL15 Errata for Chip Identification 2.02.00.pdf` 
document for more details.
 
Different wakeup sources are available including ULP (Ultra Low Power) Data Acquisition using SmartSENSE mode:

  - RTC alarm event: to enable it, in `app.h`, set `WAKEUP_SRC_RTC_ALARM_EN` to 1.
    By default, RTC alarm event duration is 1 s.
    (Clock source, event duration can be set in `wakeup_source_config.h`.)

  - Baseband timer event: to enable it, in `app.h`, set `WAKEUP_SRC_BB_EN` to 1.
    By default, baseband event duration is 0.1 s. 
    (BB sleep time can be set in `wakeup_source_config.h`.)
    
  - Pulse count accumulation in SmartSENSE mode, FIFO full event wakeup: to enable it, in `app.h`, set
    `WAKEUP_SRC_PC_FIFO_EN` to 1; by default, FIFO event duration is 5 s. 
    (Clock source, state durations, and FIFO size can be set in
    `wakeup_source_config.h`.)
    
  - Pulse count in SmartSENSE mode with threshold event wakeup: to enable it, in `app.h`, set
    `WAKEUP_SRC_PC_THRESHOLD_EN` to 1; By default, PC threshold event duration is 2 s. 
    (Number of samples, and ADC threshold value can be set in
    `wakeup_source_config.h`.)
        
  - ADC operation in SmartSENSE mode with FIFO full event wakeup: to enable it, in `app.h`, set
    `WAKEUP_SRC_SAR_ADC_FIFO_EN` to 1; By default, FIFO event duration is 0.250 s. 
    (Clock source, state durations, and FIFO size can be set in
    `wakeup_source_config.h`.)    
    
  - ADC operation in SmartSENSE mode with threshold event wakeup: to enable it, in `app.h`, set
    `WAKEUP_SRC_SAR_ADC_THRESHOLD_EN` to 1; By default, ADC threshold event 
    duration is 15.58 msec. 
    (Number of samples, and ADC threshold value can be set in
    `wakeup_source_config.h`.)
        
  - GPIO1: by default, it is enabled, wakeup is triggered when there is
    a rising edge applied to GPIO1 pin.

This sample has two additional build configurations: `Debug_Low_Power` and 
`Release_Low_Power`. These build configurations turn off unused DRAM blocks
and only retain power for two DRAM blocks. 
These special configuration are applied for two sleep mode options:
`SLEEP_MODE_TEST_MEMORY_RETENTION` and `SLEEP_MODE_TEST_CORE_RETENTION`. 
These build configurations use a modified linker script file (`sections_low_power.ld`)
where the size of DRAM is set to two DRAM blocks.

The default TRIM values for VDDC and VDDM has been set to 1.15 V and 1.10 V
(respectively) to support reliable operation during extended temperature.
This values can be further reduced, depending on the operating temperature of
the device, to reduce the overall power consumption.

Hardware Requirements
---------------------
This application can be executed on an RSL15 Evaluation and Development Board.

Importing a Project
-------------------
To import the sample code into your IDE workspace, refer to the 
*Getting Started Guide* for your IDE for more information.

Hardware Configuration
----------------------
The RSL15 EVB jumper settings after programming the board need to be as follows:

- All switches on DEBUG-EN need to be off.
- VDDO-EN is set
- VBAT-SEL is removed

Power is supplied on the VBAT pin on the GPIO-A or the GPIO-B connector.

Power Measurement Verification
------------------------------

This application uses the following GPIO pins for the following purposes:
- `DEBUG_CATCH_GPIO` (GPIO0) - To activate the Debug Catch Mode.
- GPIO1: Wakeup GPIO pin.
- `SYSCLK_GPIO` (GPIO3)* - To output the system clock.
- `POWER_MODE_GPIO` (GPIO7) - To indicate Sleep Mode.
- `WAKEUP_ACTIVITY_FIFO_FULL` (GPIO5) - To indicate FIFO FULL wakeup event
- `WAKEUP_ACTIVITY_GPIO` (GPIO14) - To indicate GPIO1 wakeup event
- `WAKEUP_ACTIVITY_RTC` (GPIO6) - To indicate RTC wakeup event
- `WAKEUP_ACTIVITY_BBTIMER` (GPIO11) - To indicate BB Timer wakeup event
- `WAKEUP_ACTIVITY_THRESHOLD` (GPIO12) - To indicate Sensor Threshold wakeup event

*Note*: the use of GPIO 3 might interfere with JTAG debugging. If using JTAG, reassign to another GPIO (avoid
       GPIO 2).

By default, this sample code enables debug GPIO capability (`DEBUG_SLEEP_GPIO` is defined to 1), i.e., a
number of GPIOs are used to indicated sleep/run mode and wakeup source activities. You can disable this macro
to achieve the lowest possible power number by re-defining `DEBUG_SLEEP_GPIO` to 0.

The DCDC BUCK is enabled by default. Use `VCC_LDO` for the LDO convertor or `VCC_BUCK` for the Buck convertor.

Four different sleep options are available to be configured:
- `SLEEP_MODE_TEST_NO_RETENTION`
- `SLEEP_MODE_TEST_MEMORY_RETENTION`
- `SLEEP_MODE_TEST_CORE_RETENTION`

The best way to measure the actual power consumption in sleep mode is to use a GPIO as the wakeup source. After
going to sleep, allow up to 20 seconds to discharge the coupling capacitors and then measure the current.

Low-Power Clocks
----------------
This sample application makes use of a low-power clock (i.e., standby clock)
when entering a low-power mode. The EVB offers two options of low-power clock 
sources, XTAL32K oscillator and RC32K oscillator, which can be configured using 
the Low-Power Clock library included in the HAL. The XTAL32K oscillator is used 
 by default, and recommended for use, due to its higher accuracy and lower 
 power consumption. 

You can define the `LPCLOCK_SRC` preprocessor symbol to select your 
desired low-power clock. 
- Setting the symbol to `LPCLOCK_SRC=LPCLOCK_SRC_XTAL32K` selects the XTAL32K. 
- Setting the symbol to `LPCLOCK_SRC=LPCLOCK_SRC_RC32K` selects the RC32K.

To define the symbol in the onsemi IDE, go to 
`Project -> Properties -> C/C++ Build -> Settings -> Tool Settings -> Cross ARM C Compiler -> `
`Preprocessor -> Defined symbols`.

To define the symbol in the IAR IDE, go to 
`Project -> Options -> C/C++ Compiler -> Preprocessor -> Defined symbols`.

To define the symbol in the Keil IDE, go to 
`Project -> Options for Target -> C/C++ -> Preprocessor Symbols`.

Verification
============
To verify that this application is functioning correctly, trace all signals
as follows:

- Run Mode:
    - `SYSCLK_GPIO`: system clock is 3 or 8 MHz
    - `POWER_MODE_GPIO`: low

- Sleep Mode:
    - `SYSCLK_GPIO`: off for the whole sleep duration
    - P`OWER_MODE_GPIO`: high

The system keeps cycling through Run and Sleep mode. The timing of Run-Sleep
cycles depends on the timings of wakeup sources.

The configured GPIO wakeup pin is selected with `GPIO_WAKEUP_PIN` in
`app.h`. The system wakes up on a rising edge on that pin.

There are other block that can be turned off to reduced power consumption
This can be find in `app.h`:
- `SENSOR_POWER_DISABLE` - Set this to 1 to turn off Sensor Interface.
- `CC312_POWER_DISABLE` - Set this to 1 to turn off the Arm CryptoCell-312.
- `DEBUG_SLEEP_GPIO` -  Set this 0 to turn off debug GPIO capability.

Debug Catch Mode 
---------------- 
If the device goes into Low Power Mode or resets quickly, it might be difficult to connect 
the device to a debugger. You can hold the `DEBUG_CATCH_GPIO` low to enter Debug Catch Mode, 
which holds the program execution in a `while` loop to make it easier to connect to the debugger. 

To make use of Debug Catch Mode: 

1. Connect the `DEBUG_CATCH_GPIO` to ground (press and hold the SW1 pushbutton on the 
   evaluation board). 
2. Press the RESET button (this restarts the application, then enters Debug Catch Mode, 
   which holds program execution in a `while` loop). 
3. Connect the debugger so that you can re-program or erase the flash. Disconnect `DEBUG_CATCH_GPIO` 
   from ground (releasing SW1 pushbutton on the evaluation board).

***
Copyright (c) 2023 Semiconductor Components Industries, LLC
(d/b/a onsemi).

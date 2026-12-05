Bluetooth Low Energy Peripheral Server Sample Code
==================================================

NOTE: If you use this sample application for your own purposes, follow the
licensing agreement specified in
`Software Use Agreement - use and accept (ONIPLAW 08142020).pdf` in the root
directory of the installed CMSIS-Pack.

Overview
--------
This Bluetooth Low Energy application demonstrates a peripheral device with two 
standard services (Battery Service and Device Information Service) and two 
application-defined services (Customer Service 0 and Customer Service 1).

Key operations performed by the application:
1. Generates battery, device information, and custom service servers
2. Performs undirected connectible advertising
3. Supports up to four simultaneous connections by default. This can be 
   configured by updating `APP_MAX_NB_CON` in `ble_protocol_config.h` (the 
   Bluetooth Low Energy stack currently supports up to ten connections)
4. Any central device can:  
    - Scan, connect, pair/bond/encrypt (legacy or secure bond)
    - Perform service discovery
    - Read characteristic values from battery, device info, and custom services
5. Host privacy can be enabled in the application by changing 
   `GAPM_OWN_ADDR_TYPE` from `GAPM_STATIC_ADDR` to `GAPM_GEN_RSLV_ADDR`.
6. The application sends periodic notifications of the battery level and custom 
   service characteristics to the connected peer devices (clients).
7. The Bluetooth Low Energy physical data rate is 1 Mbps by default. If 
   different rates are desirable, enable physical data rate update by setting 
   `APP_PHY_UPDATE_REQUEST_ENABLED` to `1` and setting the desired rates with 
   `APP_PREFERRED_PHY_RX` and `APP_PREFERRED_PHY_TX` in `app_ble_init.h` 
8. The device enters memory-retention sleep when the BLE scheduler allows it
   and wakes for scheduled BLE activity. The GPIO3 button interrupt is not a
   deep-sleep wake source.

Application Files
-----------------
**General Files**

- `app.h/c`: The entry point of the program; contains the `main()` function, 
  the main program loop, and all top-level variables
- `app_init.h/c`: Contains general device configurations and initialization 
  functions (for GPIOs, clocks, and trims)
- `app_lowpower_init.h/c` and `app_lowpower_handler.h/c`: Configure BLE-aware
  memory-retention sleep and save/restore peripheral state around sleep.

**Bluetooth Low Energy Specific Files**

- `app_ble_bass.h/c`: Contains a Bluetooth Low Energy Battery Service server 
  (BASS) for monitoring the device battery level and notifying connected peers  
- `app_ble_cuss.h/c`: Contains a Bluetooth Low Energy custom service server 
  (CUSS) designed specifically for the application
- `app_ble_diss.h/c`: Contains a Bluetooth Low Energy Device Information 
  Service server (DISS) for advertising device specifications to peers
- `app_ble_init.h/c`: Contains configurations and initialization functions for 
  Bluetooth Low Energy functionality
- `app_ble_msg_handler.h/c`: Contains handlers for different Bluetooth Low 
  Energy events (e.g. advertising, pairing, activity, etc.)  
- `ble_protocol_config.h`: Contains configurations used by the lower-level 
  Bluetooth Low Energy stack. **Note:** This file is required in any 
  application that uses the Bluetooth Low Energy stack, so the file must not 
  be renamed.  

**Other Files**

- `app_temperature_sensor.h/c`: A driver for the internal temperature sensor;
  this driver is used to initialize the sensor and take measurements

Application GPIO Pinout
-----------------------

| GPIO | I/O    | Use                         | Description                                                 |
| :--: | :----- | :-------------------------- | :---------------------------------------------------------- |
| 0    | Input  | `DEBUG_CATCH_GPIO`          | Enter Debug Catch Mode. Connected to switch `SW1`.          |
| 1    | ---    | ---                         | Not in use.                                                 |
| 2    | ---    | ---                         | Not in use.                                                 |
| 3    | ---    | ---                         | Not in use.                                                 |
| 4    | ---    | ---                         | Not in use.                                                 |
| 5    | Input  | `UART_RX_GPIO`              | UART data reception pin.                                    |
| 6    | Output | `UART_TX_GPIO`              | UART data transmission pin.                                 |
| 7    | ---    | ---                         | Not in use.                                                 |
| 8    | Output | `USER_LED_GPIO`             | Reserved for user configuration.                            |
| 9    | ---    | ---                         | Not in use.                                                 |
| 10   | Output | `BLE_CONN_STATE_LED_GPIO`   | Outputs connection information on the blue LED.             |
| 11   | ---    | ---                         | Not in use.                                                 |
| 12   | ---    | ---                         | Not in use.                                                 |
| 13   | ---    | ---                         | Not in use.                                                 |
| 14   | ---    | ---                         | Not in use.                                                 |
| 15   | ---    | ---                         | Not in use.                                                 |

<br />

**Note:** GPIO15 is not available externally on the QFN package and is not 
accessible on the EVB.

Hardware Requirements
---------------------
This application can be executed on an RSL15 Evaluation and Development Board 
(EVB) with no external connections required.

A central device and logic analyser can be connected to the EVB to observe the 
system's states during runtime. 

See the *Application GPIO Pinout* and *Verification* sections of this readme 
for more details.

Importing a Project
-------------------
To import the sample code into your IDE workspace, refer to the 
*Getting Started Guide* for your IDE for more information.

Logging Capability
------------------
This application uses the swmTrace library to log information over UART using 
the RX pin (GPIO5) and the TX pin (GPIO6).

The logging can alternatively by done using the SEGGER Real-Time Trace (RTT). 
To use the RTT instead of UART, open the project's `RTEConfig` file and update 
the **variant** option found under **Device** > **Libraries** > **SwmTrace**.

**Note:** if you update the configuration to switch between UART and RTT, the 
lower-level libraries get updated automatically to account for the change, 
and all `swmLogInfo()` statements are redirected to the correct logging 
implementation. No changes need to be made on the application side.

Bluetooth Low Energy
--------------------
The application allows users to configure the Bluetooth Low Energy address type 
(public or private) and the location from which to read the Bluetooth Low 
Energy address. 
- By default, the public address type is selected (`GAPM_ADDRESS_TYPE` is 
  configured as `GAPM_CFG_ADDR_PUBLIC` in `app_ble_init.h`).
- When the public address type is selected, the application reads the public 
  address from a location defined by `APP_BLE_PUBLIC_ADDR_LOC` in 
  `app_ble_init.h`. By default, `APP_BLE_PUBLIC_ADDR_LOC` is configured to 
  `FLASH0_MNVR_BASE`, which is a location in MNVR. However, any other 
  valid locations can be used as needed.
- The Bluetooth Low Energy address type can be re-configured to private by 
  changing `GAPM_ADDRESS_TYPE` from `GAPM_CFG_ADDR_PUBLIC` to 
  `GAPM_CFG_ADDR_PRIVATE` in `app_ble_init.h`.

The message subscription mechanism allows the application and services to 
subscribe and receive callback notifications based on the kernel message ID 
or task ID. This allows each module of the application to be independently 
implemented in its own files. The subscription is performed using the 
`MsgHandler_Add()` function. The application subscribes to receive GAPM and 
GAPC events. The services subscribe to receive kernel events in 
their initialization function (see `BASS_Initialize()` in `ble_bass.c` for an 
example). The application event handlers are implemented in `app_msg_handler.c`.

**Custom Service 0**

This custom service (CS0) includes these four characteristics:
- `RX_VALUE`: Sends a notification with an incremental value every 10 seconds, 
  if the notification is enabled
- `TX_VALUE`: Can be written to by any connected peer but can only be read 
  after a secure connection with encryption has been established
- `RX_VALUE_LONG`: Sends the inverted `TX_VALUE_LONG` value to peers
- `TX_VALUE_LONG`: When written to by a connection peer, the value is inverted 
  and written to the `RX_VALUE_LONG` characteristic.

**Custom Service 1**

This custom service (CS1) includes these three characteristics:
- `BUTTON_STATE`: Notifies peers any time a falling or rising edge is detected 
  on GPIO0 (i.e. pressing `SW1` on the EVB) to reflect the current state of 
  the button
- `LED_STATE`: Can be written to by peer devices to control the `USER_LED_GPIO` 
  and turn the green LED on/off
- `TEMPERATURE_VALUE`: Notifies peers of the system's internal temperature, 
  encoded as an IEEE-11073 32-bit floating point value, every 10 seconds

**Battery Service**

The battery service has a single characteristic, which is configured for a 
single battery instance. The service takes a measurement every two seconds, 
averages eight measurements, and notifies peers of the average battery level 
percent every 20 seconds. The application also provides a callback function to 
read the battery level on demand (this value matches the 20-second 
notification value).

**Read Permission with Secure Connection**

In this sample application, **Read Permission** of the `TX_VALUE` 
characteristic in Custom Service 0 is set to **Secure Connection**. In a 
central device, to read the value of the `TX_VALUE` characteristic, make sure 
that both LESEC and MITM are enabled and IO capabilities are set to 
`DISPLAY & YESNO`, then perform the pairing/bonding.

**Advertisement Extension**

The application demonstrates advertisement extension capability on Long Range 
(coded PHY). This can be enabled by setting `APP_EXTENDED_ADV_ENABLE` to 1 in 
`app_ble_init.h`. If pairing with a central device, also set `ADV_EXTENSION`
to 1 in `app.h` of the `ble_central_client` sample application.

**Clearing the Bond List**

The bond list (stored in the data flash area) can be cleared by connecting 
GPIO0 (i.e. push `SW1` on the EVB) to ground for at least five seconds. After 
five seconds, if the bond list is successfully cleared, the `USER_LED_GPIO` 
(i.e. the green LED on the EVB) toggles with a 100-millisecond interval. 
The toggling/blinking stops once GPIO0 is disconnected from ground (i.e. `SW1` 
is released).

Understanding the Application's Bluetooth Communication
-------------------------------------------------------
The Bluetooth communication between this peripheral device and connected peers 
is handled through a series of event messages and callback functions. 
The source code provides some numbered comments ("Step 1", "Step 2", etc.) 
that can be followed to get a better understanding of the application in 
detail. Throughout these processes, the application also logs statements that 
can be used to get a live status of the system. For more details, refer to the 
`RW-BLE-GAP-IS.pdf` document included in the `documentation/ceva` directory 
of the installed CMSIS-Pack.

The basic sequence of operations and event messages exchanged between the 
application and the Bluetooth stack is presented below, in this format:

      step i. App function calls               <--> Bluetooth Low Energy Stack responses to callback function

The assumption here is that all four services are enabled, and are initialized in 
this order: BASS, DISS, CUSS (CS0, CS1). Additionally, the peer device is 
assumed to follow this sequence of requests; however, this might not be the case. 
Steps that might not follow directly from the previous steps are indicated with an *.


  **Reset** (see `main()` in `app.c`)

      step  1. GAPM_SoftwareReset()            --->

  **Startup Device & Services** (see callback function `App_BLE_ConfigHandler()` 
  in `app_ble_init.c`)

      step  2.                                 <--- GAPM_CMP_EVT [event] + GAPM_RESET [operation]
      step  3. GAPM_SetDevConfigCmd()          --->
      step  4.                                 <--- GAPM_CMP_EVT [event] + GAPM_SET_DEV_CONFIG [operation]
      step  5. App_BLE_AddNextService() [BASS] --->
      step  6.                                 <--- GAPM_PROFILE_ADDED_IND [event] + TASK_ID_BASS [task]
      step  7. App_BLE_AddNextService() [DISS] --->
      step  8.                                 <--- GAPM_PROFILE_ADDED_IND [event] + TASK_ID_DISS [task]
      step  9. App_BLE_AddNextService() [CS0]  --->
      step 10.                                 <--- GATTM_ADD_SVC_RSP [event]
      step 11. App_BLE_AddNextService() [CS1]  --->
      step 12.                                 <--- GATTM_ADD_SVC_RSP [event]
      step 13. GAPM_ActivityCreateAdvCmd()     --->

  **Startup Advertising Activities** (see callback function 
  `App_BLE_ActivityHandler()` in `app_ble_init.c`)

      step 14.                                 <--- GAPM_ACTIVITY_CREATED_IND [event]
      step 15. GAPM_SetAdvDataCmd()            --->
      step 16.                                 <--- GAPM_CMP_EVT [event] + GAPM_SET_ADV_DATA [operation]
      step 17. GAPM_AdvActivityStart()         --->

  **Connection / Parameters Update / Device Info Requests** (see callback 
  function `App_BLE_ConnectionHandler()` in `app_ble_init.c`)

      *step 18.                                <--- GAPC_CONNECTION_REQ_IND [event]
      step 19.a) GAPM_ResolvAddrCmd()          --->
      step 19.a.I)                             <--- GAPM_ADDR_SOLVED_IND [event]
      step 19.a.II)                            <--- GAPM_CMP_EVT [event] + GAPM_RESOLV_ADDR [operation]
      step 19.b) GAPC_ConnectionCfm()          --->
      *step 20.                                <--- GAPC_PARAM_UPDATE_REQ_IND [event]
      step 21. GAPC_ParamUpdateCfm()           --->
      *step 22.                                <--- GAPC_GET_DEV_INFO_REQ_IND [event]
      step 23. GAPC_GetDevInfoCfm()            --->

  **Note:** The steps with multiple parts represent branching paths. Step 18 
  branches to step 19.a) and step 19.b). Step 19.a) branches into step 19.a.I) 
  and step 19.a.II). The branches converge back to 19.(b).

  **Pairing / Bonding Requests (see callback function** 
  `App_BLE_PairingHandler()` in `app_ble_init.c`)
  
      *step 24.                                <--- GAPC_BOND_REQ_IND [event] + GAPC_PAIRING_REQ [request]
      step 25. GAPC_BondCfm()                  --->
      step 26.                                 <--- GAPC_BOND_REQ_IND [event] + GAPC_LTK_EXCH [request]
      step 27. GAPC_BondCfm()                  --->
      step 28.                                 <--- GAPC_BOND_REQ_IND [event] + GAPC_IRK_EXCH [request]
      step 29. GAPC_BondCfm()                  --->
      step 30.                                 <--- GAPC_BOND_REQ_IND [event] + GAPC_CSRK_EXCH [request]
      step 31. GAPC_BondCfm()                  --->
      step 32.                                 <--- GAPC_BOND_IND [event]
      step 33. GAPC_AddRecordToBondlist()      --->

  **Encrypt Requests** (see callback function `App_BLE_PairingHandler()` in 
  `app_ble_init.c`)
  
      *step 34.                                <--- GAPC_ENCRYPT_REQ_IND [event]
      step 35. GAPC_EncryptCfm()               --->
      step 36.                                 <--- GAPC_ENCRYPT_IND [event]

  **Disconnection** (see callback function `App_BLE_ConnectionHandler()` in 
  `app_ble_init.c`)
  
      *step 37.                                 <--- GAPC_DISCONNECT_IND [event]
      step 38. GAPM_AdvActivityStart()          --->

Bluetooth Low Energy Abstraction
--------------------------------
This application takes advantage the Bluetooth Low Energy Abstraction layer, 
on top of the Bluetooth Low Energy stack. This provides an extra layer of 
simplicity and modularization to your firmware design, so that you can focus on 
your specific application.

Connection States LED
---------------------
This sample uses the blue LED, found on the EVB on `GPIO10`, to display 
the Bluetooth Low Energy connection status of the device with other Bluetooth 
devices. There are three different connection states that the LED indicates 
through unique blinking patterns:

| LED Behavior                               | Connection State                          |
| :----------------------------------------  | :---------------------------------------- |
| Toggles ON/OFF every 200 ms                | No peer devices connected                 |
| ON continuously                            | Maximum number of peer devices connected  |
| Mostly ON with repeating pattern every 2 s | Between 0 and max devices connected       |

<br />

If there is at least one connected device, but fewer than the maximum, the LED 
blinks OFF (for 200 ms) once for every connected device. This pattern repeats 
on a 2-second period.

The maximum number of connections is set by the `APP_MAX_NB_CON` setting in the
`ble_protocol_config.h` file. For this application, the default maximum is 10.

Verification
------------
To verify that this application is functioning correctly, use RSL15 or another 
third-party central device application to establish a connection and execute 
pairing and bonding functionality. In addition to establishing a connection, 
this application can be used to read/write characteristics and receive 
notifications.

To show how an application can send notifications, the battery service is 
configured to send the battery level every six seconds or less (if a battery level 
change is detected in VBAT). The custom service also sends an incrementing 
value of the first attribute every six seconds.

Alternatively, you can observe the behavior of the LED on the RSL15 Evaluation 
and Development Board (DIO10). The LED behavior is controlled by the 
`APP_LED_Timeout_Handler` function (in `app_msg_handler.c`) and can be one of
the following:

    - If the device has not started advertising, the LED is off.
    - If the device is advertising but it has not connected to any peer, the 
      LED blinks every 200 ms.
    - If the device is connected to fewer than `APP_NB_PEERS` peers, the LED 
      blinks every two seconds according to the number of connected peers (i.e., 
      once if one peer is connected, twice if two peers are connected, etc.).
    - If the device is connected to `APP_NB_PEERS` peers, the LED stays on
      steadily and the application is no longer advertising.

Debug Catch Mode
----------------
If the device goes into Low Power Mode or resets quickly, it might be difficult 
to connect the device to a debugger. You can hold the `DEBUG_CATCH_GPIO` low to 
enter Debug Catch Mode, which holds the program execution in a `while` loop to 
make it easier to connect to the debugger. 

To make use of Debug Catch Mode: 

1. Connect the `DEBUG_CATCH_GPIO` to ground (press and hold the SW1 pushbutton 
   on the evaluation board). 
2. Press the RESET button (this restarts the application, then enters Debug 
   Catch Mode, which holds program execution in a `while` loop). 
3. Connect the debugger so that you can re-program or erase the flash. 
   Disconnect `DEBUG_CATCH_GPIO` from ground (releasing SW1 pushbutton on the 
   evaluation board).

***
  Copyright (c) 2023 Semiconductor Components Industries, LLC (d/b/a
  onsemi), All Rights Reserved

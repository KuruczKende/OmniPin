/**
 * @copyright @parblock
 * Semiconductor Components Industries, LLC dba "onsemi" is providing this "Technology" (including,
 * but not limited to, block diagrams, reference design kit, development product, prototype, sample,
 * any other non-production product, software, design tools, article, forum responses, Reusable
 * Code, etc.) "AS IS" and does not assume any liability arising from its use; nor does onsemi
 * convey any license to its or any third party's intellectual property rights. This Technology is
 * provided only to assist onsemi's customers in evaluating the Technology and the recipient assumes
 * all liability and risk associated with its use, including, but not limited to, compliance with
 * all laws and regulatory standards. onsemi reserves the right to make changes without further
 * notice to any of the Technology.
 *
 * The Technology, including recipient's input or feedback, is and shall remain the property of
 * onsemi. Nothing shall operate or be construed to grant any license, by implication, estoppel or
 * otherwise, under any of onsemi's intellectual property rights. Any source code is onsemi
 * proprietary and confidential information and recipient shall protect such source code to the
 * fullest extent required under law.
 * 
 * The Technology is not a finished product and is not available for resale to recipient's
 * consumers. Unless agreed otherwise in a separate agreement, the Technology is only intended for
 * research, development, demonstration and evaluation purposes and should only be used in
 * laboratory or development areas by persons with technical training and familiarity with the risks
 * associated with handling electrical/mechanical components, systems and subsystems. The recipient
 * assumes full responsibility and liability for proper and safe handling. Any other use, resale or
 * redistribution for any other purpose is strictly prohibited.
 *
 * THE TECHNOLOGY IS NOT WARRANTED AND PROVIDED ON AN "AS IS" BASIS ONLY. ANY WARRANTIES, EXPRESS,
 * IMPLIED OR STATUTORY, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR
 * A PARTICULAR PURPOSE, OR NON-INFRINGEMENT, ARE HEREBY EXPRESSLY DISCLAIMED.
 * 
 * TO THE FULLEST EXTENT PERMITTED BY LAW, IN NO EVENT SHALL ONSEMI BE LIABLE TO RECIPIENT OR ANY
 * OTHER PARTY. IN NO EVENT SHALL ONSEMI BE LIABLE FOR SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES
 * OF ANY NATURE WHATSOEVER (INCLUDING, BUT NOT LIMITED TO, LOSS OR DISGORGEMENT OF PROFITS, LOSS OF
 * USE AND LOSS OF GOODWILL), REGARDLESS OF WHETHER ONSEMI HAS BEEN GIVEN NOTICE OF ANY SUCH ALLEGED
 * DAMAGES, AND REGARDLESS OF WHETHER SUCH ALLEGED DAMAGES ARE SOUGHT UNDER CONTRACT, TORT OR OTHER
 * THEORIES OF LAW.
 *
 * This is Reusable Code.
 *
 * Copyright (c) 2025 Semiconductor Components Industries, LLC ("onsemi"), All Rights Reserved.
 *
 * Do not use this Technology unless the recipient has carefully read and agree to these limited
 * terms and conditions. By using this Technology, the recipient expressly agrees to these limited
 * terms and conditions.
 * @endparblock
 * 
 * @file    app_init.h
 * @brief   Header file for application general initialization.
 *
 */

#ifndef APP_INIT_H
#define APP_INIT_H

/* ----------------------------------------------------------------------------
 * If building with a C++ compiler, make all of the definitions in this header
 * have a C binding.
 * ------------------------------------------------------------------------- */
#ifdef __cplusplus
extern "C"
{
#endif /* ifdef __cplusplus */

/* ----------------------------------------------------------------------------
 * Include Files
 * ------------------------------------------------------------------------- */

/* Device and library headers */
#include <RTE_Device.h>

/* Application headers */

/* ----------------------------------------------------------------------------
 * Symbolic Constants
 * ------------------------------------------------------------------------- */

/* ----- Define the SWMTrace logger settings ------------------------------- */

/**
 * @brief       Enable the swmTrace logger
 * @details     Set this to:
 *                  => 0 to disable the swmTrace
 *                  => 1 to enable the swmTrace
 */
#define SWMTRACE_ENABLE                 (0)

#if SWMTRACE_ENABLE
    /* If swmTrace is enabled, the swmTrace API calls can be used */
    #include <swmTrace_api.h>
#else
    /* If swmTrace is disabled, an empty set of macros is used so that the
     * build will pass and the swmTrace API calls are not executed */
    #include <swmTrace_disable.h>
#endif /* if SWMTRACE_ENABLE */

/**
 * @brief       The desired baud rate used for UART communication
 * @details     Typical "standard" baud rates include:
 *                  => (1200)
 *                  => (2400)
 *                  => (4800)
 *                  => (9600)
 *                  => (19200)
 *                  => (38400)
 *                  => (57600)
 *                  => (115200)
 *                  => (921600)
 */
#define SWM_UART_BAUD                   (921600)

/**
 * @brief       Enable a secure button attribute during runtime.
 * @details     Once all services have been added, if this setting is enabled,
 *              the access rights of the button attribute will be updated to
 *              require an unauthenticated link instead of no authentication
 *              at all.
 * @details     Set this to:
 *                  => 0 to disable the secure button attribute
 *                  => 1 to enable the secure button attribute
 */
#define BUTTON_SECURE_ATTRIBUTE             (0)

/* ----- Define all GPIOs used by the application -------------------------- */

/**
 * @brief       GPIO that is used for Debug Catch Mode
 * @details     Used as an input pin to easily connect the device to the
 *              debugger when held low (see README for process details).
 * @note        By default DEBUG_CATCH_GPIO is set to GPIO0 which is connected
 *              to the SW1 switch on the evaluation board.
 */
#define DEBUG_CATCH_GPIO                (GPIO3)

/**
 * @brief       GPIO that is used for SW1 button input
 * @details     Used as an input pin to enable/disable the toggling
 *              behaviour of the LEDs.
 * @note        This GPIO is overloaded and gets used for Debug Catch Mode
 *              during initialization, and general input during runtime.
 */
#define BUTTON_GPIO                     (GPIO3)
#define BUTTON_INTERRUPT_SRC            (GPIO_SRC_GPIO_3)


/**
 * @brief       GPIO used for user-defined LED behavior
 * @details     Used as an output pin (connected to the green LED on the
 *              evaluation board) reserved for user-defined LED states.
 * @note        The GREEN_LED is connected to GPIO8.
 */
//4
#define USER_LED_GPIO                   (9)

/**
 * @brief       GPIO used for BLE connection feedback
 * @details     Used as an output pin (connected to the blue LED on the
 *              evaluation board) for application states.
 * @note        The BLUE_LED is connected to GPIO10.
 */
#define BLE_CONN_STATE_LED_GPIO         (2)

/**
 * @brief       GPIO used for switching between voltage levels
 * @details     Used as an input pin, connected to the buck converter
 */
#define V_SEL_GPIO         				(4)

/* ----- Define general clocks used by the application --------------------- */

/**
 * @brief       Set the sensor clock target frequency (in Hertz)
 * @details     The SAR-ADC, pulse counter, and ultra-low-power (ULP) data
 *              acquisitions subsystems use this clock frequency.
 */
#define SENSOR_CLK_HZ                   (32768)

/**
 * @brief       Set the system clock target frequency (in Hertz)
 * @details     This clock frequency is used for the RSL15's primary clock and
 *              all other clocks are derived from it (except the standby clock).
 *              When using BLE, the system clock needs to be a multiple of 8MHz
 *              to ensure the BBCLK has a valid frequency.
 * @note        During the clock initialization, in App_ClockConfig, the system
 *              clock will be coerced into a multiple of 8MHz.
 */
#define SYSTEM_CLK_HZ                   (8000000)

/**
 * @brief       Set UART peripheral clock target frequency (in Hertz)
 * @details     This clock frequency is used to achieve the desired baud rate
 *              for UART communications.
 * @note        The UART clock is divided from the system clock and is used to
 *              clock the interface.
 */
#define UART_CLK_HZ                     (SYSTEM_CLK_HZ)

/**
 * @brief       Set user clock target frequency (in Hertz)
 * @details     This clock is not used internally by the RSL15 system. It can
 *              be used for external needs as a clock source for external
 *              components and pulse-code modulated (PCM) interfaces.
 * @note        If this value exceeds the system clock frequency, and the
 *              RF clock is available, the USER_CLK_HZ will be sourced from
 *              the RF clock.
 */
#define USER_CLK_HZ                     (1000000)

/* ----- Define general peripheral settings used by the application -------- */

/**
 * @brief       Enable or disable the buck converter
 * @details     The system allows for two methods of reducing the battery
 *              power supply from a higher voltage (1.2V-3.6V) to usable
 *              supply voltage (1.0V-1.31V). If the VBAT supply voltage is less
 *              than 1.4V, this should be disabled so that the device uses the
 *              low drop out (LDO) regulator. Otherwise, the buck (DC-DC)
 *              converter may be enabled.
 *              Set this to:
 *                  => 0 to disable buck converter mode and enable linear mode
 *                  => 1 to enable buck converter mode and disable linear mode
 */
#define VCC_BUCK_ENABLE                 (0)

/**
 * @brief       The interrupt button debounce filter count
 * @details     Set this value to the number of button debounce inputs
 *              that should be filtered out as noise when the input state
 *              changes.
 * @note        This value should not exceed 255.
 */
#define BUTTON_DEBOUNCE_COUNT           (49)

/**
 * @brief Sleep timing limits used by the BLE low-power scheduler
 * @note Maximum duration is in half-slots (312.5 us); minimum is in us.
 */
#define APP_MAX_SLEEP_DURATION          (96000U)
#define APP_MIN_SLEEP_DURATION          (4200U)
#define APP_MIN_AWAKE_TIME_MS           (5000U)

/**
 * @brief       The DIG_STATUS register value to clear all reset flags
 * @details     This value is used during the device initialization to clear
 *              all of the reset flags so that future reset causes can be
 *              determined.
 */
#define DIG_STATUS_CLEAR_FLAGS          (ACS_RESET_FLAG_CLEAR \
                                         | CM33_SW_RESET_FLAG_CLEAR \
                                         | WATCHDOG_RESET_FLAG_CLEAR \
                                         | LOCKUP_FLAG_CLEAR \
                                         | DEU_RESET_FLAG_CLEAR)

/**
 * @brief       The RESET_STATUS register value to clear all reset flags
 * @details     This value is used during the device initialization to clear
 *              all of the reset flags so that future reset causes can be
 *              determined.
 */
#define RESET_STATUS_CLEAR_FLAGS        (POR_RESET_FLAG_CLEAR \
                                         | PAD_RESET_FLAG_CLEAR \
                                         | BG_VREF_RESET_FLAG_CLEAR \
                                         | VDDC_RESET_FLAG_CLEAR \
                                         | VDDM_RESET_FLAG_CLEAR \
                                         | VDDFLASH_RESET_FLAG_CLEAR \
                                         | CLK_DET_RESET_FLAG_CLEAR \
                                         | TIMEOUT_RESET_FLAG_CLEAR \
                                         | WRONG_STATE_RESET_FLAG_CLEAR \
                                         | CCAO_REBOOT_RESET_FLAG_CLEAR)

/* ----------------------------------------------------------------------------
 * Macros
 * ------------------------------------------------------------------------- */


/* ----------------------------------------------------------------------------
 * Type Definitions
 * ------------------------------------------------------------------------- */


/* ----------------------------------------------------------------------------
 * Global Variables
 * ------------------------------------------------------------------------- */


/* ----------------------------------------------------------------------------
 * Function Prototypes
 * ------------------------------------------------------------------------- */

/**
 * @brief       Disable interrupts and exceptions
 * @details     Set the Priority Mask register to disable exceptions with
 *              configurable priorities and set the Fault Mask register to
 *              disable maskable interrupts.
 *              Also disables and clears all external interrupts.
 * @param       N/A
 * @return      N/A
 */
void App_DisableInterrupts(void);

/**
 * @brief       Enable interrupts and exceptions
 * @details     Clear the Priority Mask register to enable exceptions with
 *              configurable priorities and clear the Fault Mask register to
 *              enable maskable interrupts.
 * @param       N/A
 * @return      N/A
 */
void App_EnableInterrupts(void);

/**
 * @brief       Initialize the device
 * @details     Performs general device configurations including clocks and
 *              trim values.
 * @param       N/A
 * @return      uint32_t
 *                  A code indicating if any trim errors occurred during
 *                  initialization.
 */
uint32_t App_DeviceInit(void);

/**
 * @brief       Initialize the GPIOs
 * @details     Configures and set the initial values of the  GPIOs used by the
 *              application.
 * @param       N/A
 * @return      N/A
 */
void App_GPIOInit(void);

/**
 * @brief Assign or remove GPIO3 from its regular GPIO interrupt channel.
 * @note These functions do not alter GPIO3's pin mux or low-power wake source.
 */
void App_GPIO3InterruptEnable(void);
void App_GPIO3InterruptDisable(void);

/* Restore the regular GPIO3 interrupt after the power-mode library disables it. */
void App_GPIO3InterruptRestore(void);

/**
 * @brief       Initialize swmTrace
 * @details     If the swmTrace is enabled (see SWMTRACE_ENABLE), the SWM trace
 *              logger will be configured to use the UART_TX and UART_RX GPIO
 *              pins log info level messages to the console.
 * @param       N/A
 * @return      N/A
 */
void App_SWMTraceInit(void);

/* ----------------------------------------------------------------------------
 * Close the 'extern "C"' block
 * ------------------------------------------------------------------------- */
#ifdef __cplusplus
}
#endif /* ifdef __cplusplus */

#endif /* APP_INIT_H */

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
 * @file    app.h
 * @brief   Main application header
 *
 */

#ifndef APP_H
#define APP_H

/* ----------------------------------------------------------------------------
 * Include files
 * --------------------------------------------------------------------------*/
#include "app_init.h"
#include "wakeup_source_config.h"
#include "flash_rom.h"
/* ----------------------------------------------------------------------------
 * If building with a C++ compiler, make all of the definitions in this header
 * have a C binding.
 * ------------------------------------------------------------------------- */
#ifdef __cplusplus
extern "C"
{
#endif    /* ifdef __cplusplus */

/* Options for wakeup restart address */
#define SLEEP_MODE_TEST_NO_RETENTION               0
#define SLEEP_MODE_TEST_MEMORY_RETENTION           1
#define SLEEP_MODE_TEST_CORE_RETENTION             2

/** @brief Disable interrupts globally in the system.
 * This macro must be used in conjunction with the @ref GLOBAL_INT_RESTORE macro since this
 * last one will close the brace that the current macro opens.  This means that both
 * macros must be located at the same scope level.
 */

#define GLOBAL_INT_DISABLE();                                               \
do {                                                                        \
    uint32_t __primask_status;                                              \
    asm volatile ("MRS %0, primask" : "=r" (__primask_status) );            \
    asm volatile ("MSR primask, %0" : : "r" (1) );                          \

#define GLOBAL_INT_RESTORE();                                               \
    asm volatile ("MSR primask, %0" : : "r" (__primask_status) );           \
} while(0)

/* app.h:
 *
 *
 * Set wakeup option for sleep mode to be tested:
 *   - SLEEP wake up from FLASH
 *   - SLEEP wake up from RAM
 *   - SLEEP wake up with core retention
 * Set a wakeup source
 *   - RTC ALARM
 *   - SENSOR ADC FIFO FULL
 *   - SENSOR ADC THRESHOLD
 *   - SENSOR PC FIFO FULL
 *   - SENSOR PC THRESHOLD
 *   - BB TIMER
 *   - GPIO
 *
 * wakeup_source_config.h:
 * Set RTC clock source (if RTC ALARM or CLOCK, or BB TIMER is used as a wakeup source)
 * Set sensor clock source (if SENSOR FIFO or ADC THRESHOLD is used as a wakeup source)
 * Set RTC ALARM duration (if RTC ALARM is used as a wakeup source)
 * Set FIFO size value (if SENSOR FIFO is used as a wakeup source)
 * Set ADC threshold value and number of samples (if ADC THRESHOLD is used as a wakeup source)
 * Set BB sleep time (if BB is used as a wakeup source)
 *
 */

/* By default, ACS PWM is disabled */
#define ACS_PWM_ENABLE                  0

/* Power Reduction Defines Begin */

/* Set this to 1 to power down the sensor interface and reduce power consumption.
 * Note: Powering down the sensor interface can cause the baseband timer to
 *       not work correctly. It is recommended to keep this setting as 0 in
 *       Bluetooth Low Energy applications. */
#define SENSOR_POWER_DISABLE            0

/* Set this to 1 to power down the CryptoCell and reduce power consumption.
 * Notes: Setting this to 1 will lock the debug port and SWJ-DP will not work.
 *        Setting this to 1 will reduce sleep mode power consumption for core
 *        retention sleep mode. The CryptoCell is automatically disabled when
 *        in other modes of sleep. */
#define CC312_POWER_DISABLE             0

/* Set this to 1 if you want to have debug GPIO capability for sleep mode or run mode
 * Set this to 0 if you want to reduce power consumption */
#define DEBUG_SLEEP_GPIO                1

/* To enable the Charge Pump in run mode and disable it in sleep mode */
#define CHARGE_PUMP_ENABLE              1

/* To enable the Charge Pump in both run mode and sleep mode */
#define CHARGE_PUMP_ALWAYS_ENABLE       2

#define CHARGE_PUMP_CFG                 CHARGE_PUMP_ENABLE

/* Power Reduction Defines End */


/* The number of sleep cycles defined for the breakpoint test */
#define SLEEP_CYCLE_WKFROMRAM_CNT_BREAKPOINT      2
#define SLEEP_CYCLE_WKFROMFLASH_CNT_BREAKPOINT    10

/* Sleep test mode options:
 *   - SLEEP_MODE_TEST_NO_RETENTION
 *   - SLEEP_MODE_TEST_MEMORY_RETENTION
 *   - SLEEP_MODE_TEST_CORE_RETENTION
 */
#ifndef SLEEP_MODE_TEST
#define SLEEP_MODE_TEST                 SLEEP_MODE_TEST_MEMORY_RETENTION
#endif

/* Wakeup Source Options
 *   - WAKEUP_SRC_RTC_ALARM
 *   - WAKEUP_SRC_BB
 *   - WAKEUP_SRC_PC_FIFO
 *   - WAKEUP_SRC_PC_THRESHOLD
 *   - WAKEUP_SRC_SAR_ADC_FIFO
 *   - WAKEUP_SRC_SAR_ADC_THRESHOLD
 *   - WAKEUP_SRC_GPIO
 * Notes: GPIO wakeup is enabled be default in this application
 *        (no configuration required)
 */

/* Enable Wakeup Sources for the application */
#ifndef WAKEUP_SRC_RTC_ALARM_EN
#define WAKEUP_SRC_RTC_ALARM_EN            1
#endif
#ifndef WAKEUP_SRC_BB_EN
#define WAKEUP_SRC_BB_EN   		           0
#endif
#ifndef WAKEUP_SRC_PC_FIFO_EN
#define WAKEUP_SRC_PC_FIFO_EN              0
#endif
#ifndef WAKEUP_SRC_PC_THRESHOLD_EN
#define WAKEUP_SRC_PC_THRESHOLD_EN         0
#endif
#ifndef WAKEUP_SRC_SAR_ADC_FIFO_EN
#define WAKEUP_SRC_SAR_ADC_FIFO_EN         0
#endif
#ifndef WAKEUP_SRC_SAR_ADC_THRESHOLD_EN
#define WAKEUP_SRC_SAR_ADC_THRESHOLD_EN    0
#endif
#ifndef WAKEUP_SRC_GPIO_EN
#define WAKEUP_SRC_GPIO_EN                 1
#endif

#if ((WAKEUP_SRC_PC_FIFO_EN || WAKEUP_SRC_PC_THRESHOLD_EN) && (WAKEUP_SRC_SAR_ADC_FIFO_EN || WAKEUP_SRC_SAR_ADC_THRESHOLD_EN))
#error "SAR ADC and Pulse Counter cannot be enabled at the same time"
#endif


/* Wakeup source enabled mask */
#define WAKEUP_SRC_EN_MSK     ((WAKEUP_SRC_RTC_ALARM_EN         << WAKEUP_SRC_RTC_ALARM)           | \
                               (WAKEUP_SRC_BB_EN 		        << WAKEUP_SRC_BB)                  | \
							   (WAKEUP_SRC_PC_FIFO_EN           << WAKEUP_SRC_PC_FIFO)             | \
							   (WAKEUP_SRC_PC_THRESHOLD_EN      << WAKEUP_SRC_PC_THRESHOLD)        | \
							   (WAKEUP_SRC_SAR_ADC_FIFO_EN      << WAKEUP_SRC_SAR_ADC_FIFO)        | \
							   (WAKEUP_SRC_SAR_ADC_THRESHOLD_EN << WAKEUP_SRC_SAR_ADC_THRESHOLD)   | \
		   	   	   	   	   	   (WAKEUP_SRC_GPIO_EN              << WAKEUP_SRC_GPIO))

#define SYSTEM_CLK                      8000000

/* Set UART peripheral clock */
#define UART_CLK                        SYSTEM_CLK

/* Set sensor clock */
#define SENSOR_CLK                      32768

/* Set user clock */
#define USER_CLK                        1000000

/* Enable/disable the buck converter
 * If the VBAT supply voltage is less than 1.4V, this should be disabled so
 * that the device uses the low drop out (LDO) regulator.
 * Set this to:
 *  => 0 to disable buck converter mode and enable linear mode
 *  => 1 to enable buck converter mode and disable linear mode
 */
#define VCC_BUCK_ENABLE                 (1)

/* GPIO number that is used for Debug Catch Mode
 * to easily connect the device to the debugger *
 * Notes: GPIO0 is connected to SW1 push-button of EVB */
#define DEBUG_CATCH_GPIO                0

/* GPIO used to output the sysclock */
#define SYSCLK_GPIO                     3

/* GPIO used to output the ACS-PWM */
#define ACS_PWM_GPIO                    4

/* GPIO used to monitor FIFO FULL wakeup activity */
#define WAKEUP_ACTIVITY_FIFO_FULL       5

/* GPIO used to monitor GPIO1 wakeup activity */
#define WAKEUP_ACTIVITY_GPIO            14

/* GPIO used to monitor RTC wakeup activity */
#define WAKEUP_ACTIVITY_RTC             6

/* GPIO used to monitor BBTimer wakeup activity */
#define WAKEUP_ACTIVITY_BBTIMER         11

/* GPIO used to monitor Sesnor Threshold wakeup activity */
#define WAKEUP_ACTIVITY_THRESHOLD       12

/* GPIO wakeup pin */
#define GPIO_WAKEUP_PIN                 1

/* GPIO used to indicate run and power mode
 *   - Run mode: low
 *   - Power mode (sleep or storage): high */ 
#define POWER_MODE_GPIO                 7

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

/* ---------------------------------------------------------------------------
* Function prototypes
* --------------------------------------------------------------------------*/
/**
 * @brief Performs application operations and enters power modes
 */
void Main_Loop(void);

/**
 * @brief
 */
void SoC_Sleep(void);
void WAKEUP_IRQHandler(void);
void FIFO_Wakeup_Process_Handler(void);
void GPIO1_Wakeup_Process_Handler(void);
void RTC_Alarm_Wakeup_Process_Handler(void);
void Threshold_Wakeup_Process_Handler(void);
/* ----------------------------------------------------------------------------
 * Close the 'extern "C"' block
 * ------------------------------------------------------------------------- */
#ifdef __cplusplus
}
#endif    /* ifdef __cplusplus */

#endif    /* APP_H */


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
 * @file    wakeup_source_config.h
 * @brief   Wakeup source configuration header file
 *
 */

#ifndef WAKEUP_SOURCE_CONFIG_H_
#define WAKEUP_SOURCE_CONFIG_H_

/* ----------------------------------------------------------------------------
 * Include files
 * --------------------------------------------------------------------------*/
#include "rsl15.h"
#include <sar_adc.h>

/* ----------------------------------------------------------------------------
 * If building with a C++ compiler, make all of the definitions in this header
 * have a C binding.
 * ------------------------------------------------------------------------- */
#ifdef __cplusplus
extern "C"
{
#endif    /* ifdef __cplusplus */

/* ----------------------------------------------------------------------------
 * Defines
 * --------------------------------------------------------------------------*/

/* Wakeup sources */
#define WAKEUP_SRC_RTC_ALARM                (0)
#define WAKEUP_SRC_BB                       (1)
#define WAKEUP_SRC_PC_FIFO                  (2)
#define WAKEUP_SRC_PC_THRESHOLD             (3)
#define WAKEUP_SRC_SAR_ADC_FIFO             (4)
#define WAKEUP_SRC_SAR_ADC_THRESHOLD        (5)
#define WAKEUP_SRC_GPIO                     (6)

#define WAKEUP_SRC_FLAG_BIT_SET             (1)

/* Clock source for RTC
 * Possible options:
 *   - RTC_CLK_SRC_STANDBY_CLK: standby clock that could be XTAL32k or RC32k
 *                         (XTAL32k or RC32k needs to be enabled accordingly)
 *   - RTC_CLK_SRC_GPIO0: external oscillator on GPIO0
 *   - RTC_CLK_SRC_GPIO1: external oscillator on GPIO1
 *   - RTC_CLK_SRC_GPIO2: external oscillator on GPIO2
 *   - RTC_CLK_SRC_GPIO3: external oscillator on GPIO3
 *   - RTC_CLK_SRC_NO_CLOCK */
#define RTC_CLK_SRC                         (RTC_CLK_SRC_STANDBY_CLK)

/* Clock source for sensor
 * Possible options:
 *   - SENSOR_CLK_RTC: RTC clock
 *   - SENSOR_CLK_SLOWCLK: slow clock */
#define SENSOR_CLK_SRC                      (SENSOR_CLK_RTC)

/* RTC counter threshold (to define RTC ALARM event duration)
 * Possible values:
 *   - RTC_COUNT_THRES_0
 *   - RTC_COUNT_THRES_1
 *   - RTC_COUNT_THRES_32767
 *   - RTC_COUNT_THRES_4294967295
 *   - Arbitrary value: ((uint32_t)(0xFFFFFFFFU << ACS_RTC_COUNT_THRES_THRESHOLD_Pos)) *
 */
#define RTC_ALARM_DURATION                  (RTC_COUNT_THRES_32767)

/* Define the time in low power baseband clock cycles to spend in sleep mode
 * before waking-up the device using baseband timer
 * Possible options:
 *   - DEEPSLTIME_0
 *   - ((uint32_t)(0x1U << BB_DEEPSLWKUP_DEEPSLTIME_Pos))
 *   - etc. */
#define BB_DEEP_SLEEP_TIME                  ((uint32_t)(0xCCB << BB_DEEPSLWKUP_DEEPSLTIME_Pos))

/* Define the time in low power clock cycles allowed
 * for stabilization of the high frequency oscillator (TWOSC) */
#define TWOSC_VALUE                         ((uint32_t)0x60)

/* Define the time in low power clock cycles allowed
 * for the radio module to leave low-power mode (TWRM) */
#define TWRM_VALUE                          ((uint32_t)0x0)

/* The number of ADC samples stored before waking up the core
 * Possible values:
 *   - SENSOR_FIFO_SIZE1: SIZE = 1
 *   - SENSOR_FIFO_SIZE2: SIZE = 2
 *   - etc. */
#define FIFO_SIZE_VALUE                     (SENSOR_FIFO_SIZE16)

/* Pulse count source selection
 * Possible options:
 *   - PC_SRC_GPIO_0
 *   - PC_SRC_GPIO_1
 *   - PC_SRC_GPIO_2
 *   - PC_SRC_GPIO_3
 *   - PC_SRC_CONST_LOW
 *   - PC_SRC_CONST_HIGH
 */
#define PULSE_COUNTER_SRC_SEL               (PC_SRC_CONST_HIGH)

/* The number of periods for count sample state
 * Possible options:
 *   - 0x000: Number of periods for "Count Sample State": 1
 *   - 0x001: Number of periods for "Count Sample State": 2
 *   - 0x002: Number of periods for "Count Sample State": 3
 *   - 0x003: Number of periods for "Count Sample State": 4
 *   - 0x01F: Number of periods for "Count Sample State": 32
 *   - 0x03F: Number of periods for "Count Sample State": 64
 *   - 0x0FF: Number of periods for "Count Sample State": 256
 *   - 0x1FF: Number of periods for "Count Sample State": 512
 *   - 0x7FF: Number of periods for "Count Sample State": 1024 */
#define PULSE_COUNTER_COUNT_INT             ((uint32_t)(0x1FU << SENSOR_PC_CFG_COUNT_INT_Pos))

/* The number of samples
 * Possible options:
 *   - 0x0: 1 sample used
 *   - 0x1: 2 sample used
 *   - 0x2: 3 samples used
 *   - 0x3: 4 samples used
 *   - 0x9: 10 samples used
 *   - 0xF: 16 samples used */
#define NBR_SAMPLES_VALUE                   (SENSOR_NBR_SAMPLES_16)

/* Sensor Threshold
 * Possible options:
 *   - SENSOR_THRESHOLD_MIN: Threshold min comparator is enabled
 *   - SENSOR_THRESHOLD_MAX: Threshold max comparator is enabled */
#define TEST_SENSOR_THRESHOLD_MIN           (0)
#define TEST_SENSOR_THRESHOLD_MAX           (1)

#define ADC_THRESHOLD_VALUE                 (TEST_SENSOR_THRESHOLD_MAX)
#define PC_THRESHOLD_VALUE                  (TEST_SENSOR_THRESHOLD_MIN)

/* Sensor data threshold min and max for wakeup
 * Possible options:
 *   - 0x00000: Increments counter if sample is <= 0x00000
 *   - 0x00001: Increments counter if sample is <= 0x00001
 *   - 0x3FFFF: Increments counter if sample is <= 0x3FFFF */
#define SENSOR_TRHRESHOLD_MIN               ((uint32_t)(0x3U << SENSOR_THRESHOLD_MIN_THRESHOLD_MIN_Pos)

/* Sensor data threshold min and max for wakeup
 * Possible options:
 *   - 0x00000: Increments counter if sample is >= 0x00000
 *   - 0x00001: Increments counter if sample is >= 0x00001
 *   - 0x3FFFF: Increments counter if sample is >= 0x3FFFF */
#define SENSOR_TRHRESHOLD_MAX               ((uint32_t)(0x3U << SENSOR_THRESHOLD_MAX_THRESHOLD_MAX_Pos)

/**
 * @brief       The conversion factors for the 14-bit ADC for the 3V range
 * @details     The 14-bit ADC has (2^14 = 16384) levels, of which only the
 *              positive half (8192 to 16383) is used for (0V to 3V)
 *              measurement (i.e. 8192 levels).
 *              The the conversion formula is
 *                  Voltage = (SAR_input - SAR_offset) / (SAR_scale)
 *              where SAR_scale is the ADC levels per volt, and SAR_offset is
 *              the ADC level at 0V. In this case,
 *                  SAR_offset = 8192
 *                  SAR_scale = (16383 - 8192) / (3.0 - 0.0) = 2730.66
 * @note        This assumes that the SAR negative input (SAR_IN_N) is set to
 *              to use the analog ground supply reference (SAR_IN_N_SRC_VSSA)
 *              and the SAR positive input (SAR_IN_P) has signal between VSSA
 *              and 3000mV.
 *
 *              8192 levels out of 16384. So, the ADC_LEVEL_FACTOR is 2.
 */
#define SAR_ADC_OFFSET                      (8192)      /* levels */
#define ADC_LEVEL_FACTOR                    (2)
#define ADC_VREF_VOLT                       (3)
#define SAR_ADC_SUPPLY_VOLTAGE_MV           (3000)      /* mV */

/* Set # high cycles within PWM period
 * 0x7F: 3.906 ms */
#define ACS_PWM_HIGH_CYCLES                 (0x7F)

/* Set length of PWM period
 * 0xFF: 7.812 ms */
#define ACS_PWM_PERIOD_LENGTH               (0xFF)

/* ---------------------------------------------------------------------------
* Function prototype definitions
* --------------------------------------------------------------------------*/
/**
 * @brief    Configure selected wake up source and enable associated interrupts
 * @details  Unless SAR ADC is selected as the wakeup source, Sensor interface
 *           wouldn't be configured. Wakeup source is selected by compile
 *           time option.
 */
void Wakeup_Source_Config(void);

/**
 * @brief       Configure and enable RTC ALARM event
 * @param [in]  alarm_duration To define RTC ALARM event duration
 * @assumptions The following are pre-defined;
 *              RTC_CLK_SRC: RTC clock source
 *              RTC_ALARM_DURATION: RTC counter threshold
 */
void RTC_ALARM_Init(uint32_t alarm_duration);

/**
 * @brief Configure and enable clock source for RTC
 */
void RTC_ClockSource_Init(void);

/**
 * @brief Configure BB Timer
 */
void BB_Timer_Init(void);

/**
 * @brief Configure PC FIFO Interrupts
 */
void PC_FIFO_Init(void);

/**
 * @brief    Configure PC Threshold Interrupts
 * @details  Configures the delay, storage and FIFO settings of the SAR ADC
 *           besides initializing threshold Interrupts.
 */
void PC_Threshold_Init(void);

/**
 * @brief Reset FIFO
 */
void SensorFIFO_Reset(uint8_t fifo_level);

/**
 * @brief Configure GPIO input
 */
void GPIO_Wakeup_Init(void);

/**
 * @brief    Configure SAR-ADC FIFO Interrupts
 * @details  Configures the delay, storage and FIFO settings of the SAR ADC.
 *           Stores the gain correction and offset values of SAR ADC so that
 *           it can be used to calibrate the voltage value read from it.
 */
void SAR_ADC_FIFO_Init(void);

/**
 * @brief        Pre selection of GPIO as SAR ADC source.
 * @details      Besides the pre selection of GPIO, this function configures
 *               SAR ADC before returning the calibrated voltage value.
 */
float SAR_Pre_Select_GPIO(void);

/**
 * @brief    Configure SAR-ADC Threshold Interrupts
 * @details  Configures the delay, storage and FIFO settings of the SAR ADC
 *           besides initializing threshold Interrupts. Stores the gain
 *           correction and offset values of SAR ADC so that it can be used
 *           to calibrate the voltage value read from it.
 */
void SAR_ADC_Threshold_Init(void);

/**
 * @brief Calibrate ACS-PWm
 */
void ACS_PWM_Init(void);

/* ----------------------------------------------------------------------------
 * Close the 'extern "C"' block
 * ------------------------------------------------------------------------- */
#ifdef __cplusplus
}
#endif    /* ifdef __cplusplus */

#endif /* WAKEUP_SOURCE_CONFIG_H_ */

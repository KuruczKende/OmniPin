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
#define RTC_ALARM_DURATION                  (RTC_COUNT_THRES_32767*15)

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
 * @brief Configure GPIO input
 */
void GPIO_Wakeup_Init(void);

/* ----------------------------------------------------------------------------
 * Close the 'extern "C"' block
 * ------------------------------------------------------------------------- */
#ifdef __cplusplus
}
#endif    /* ifdef __cplusplus */

#endif /* WAKEUP_SOURCE_CONFIG_H_ */

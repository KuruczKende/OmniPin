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
 * @file    wakeup_source_config.c
 * @brief   Wakeup source configuration file
 *
 */

#include "app.h"
#include "wakeup_source_config.h"
#include "rtc.h"
#include "sensor.h"
#include <lowpower_clock.h>

/**
 * @brief    Configure selected wake up source and enable associated interrupts
 */
void Wakeup_Source_Config(void) {
  if ((WAKEUP_SRC_FLAG_BIT_SET << WAKEUP_SRC_RTC_ALARM) & WAKEUP_SRC_EN_MSK) {
    /* Configure and enable RTC ALARM */
    RTC_ALARM_Init(RTC_ALARM_DURATION);
  }

  if ((WAKEUP_SRC_FLAG_BIT_SET << WAKEUP_SRC_GPIO) & WAKEUP_SRC_EN_MSK) {
    /* Configure and enable GPIO wakeup source */
    GPIO_Wakeup_Init();
  }

  /* Clear all wakeup flags */
  WAKEUP_ALL_FLAGS_CLEAR();

  /* Clear NVIC WAKEUP_IRQn interrupt */
  NVIC_ClearPendingIRQ(WAKEUP_IRQn);

  /* Enable the Wakeup interrupt */
  NVIC_EnableIRQ(WAKEUP_IRQn);
}

/**
 * @brief       Configure and enable RTC ALARM event
 */
void RTC_ALARM_Init(uint32_t alarm_duration) {
  /* Configure and enable clock source for RTC */
  /* Configure and initialize the system low-power clock */
  Sys_LPClock_Init();

  /* Disable RTC, RTC ALARM event, RTC CLOCK event */
  Sys_RTC_Config(RTC_CLK_SRC_STANDBY_CLK, (RTC_DISABLE | RTC_DISABLE_ALARM_EVENT | RTC_DISABLE_CLOCK_EVENT));

  /* Reset the RTC Timer (prescale and counter) */
  Sys_RTC_Config(RTC_CLK_SRC_STANDBY_CLK, RTC_RESET);

  /* Set RTC ALARM counter threshold */
  Sys_RTC_Count_Threshold(alarm_duration);

  /* Set RTC clock source
   * Enable RTC, enable RTC ALARM event, disable RTC CLOCK event */
  Sys_RTC_Config(RTC_CLK_SRC_STANDBY_CLK, (RTC_ENABLE | RTC_ENABLE_ALARM_EVENT | RTC_DISABLE_CLOCK_EVENT));

  /* Clear sticky wakeup RTC alarm flag */
  WAKEUP_RTC_ALARM_FLAG_CLEAR();
}

/**
 * @brief Configure and enable clock source for RTC
 */
void RTC_ClockSource_Init(void) {
}

/* Configure GPIO input */
void GPIO_Wakeup_Init(void) {
  SYS_GPIO_CONFIG(GPIO_WAKEUP_PIN,
      (GPIO_MODE_DISABLE | GPIO_LPF_DISABLE | GPIO_NO_PULL | GPIO_6X_DRIVE));
}

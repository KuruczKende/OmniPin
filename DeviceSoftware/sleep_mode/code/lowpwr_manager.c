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
 * @file    lowpwr_manager.c
 *
 */

#include "app.h"

void SoC_Sleep(void) {
  Sys_GPIO_Set_Low(VSW_EN_GPIO);
  Sys_GPIO_Set_Low(VSEL_GPIO);

#if SLEEP_MODE_TEST == SLEEP_MODE_TEST_CORE_RETENTION || SLEEP_MODE_TEST == SLEEP_MODE_TEST_MEMORY_RETENTION
#if defined(CFG_REDUCED_DRAM)
    /* Enable the required amount of DRAMs */
    SYSCTRL->MEM_POWER_ENABLE = DRAM0_POWER_ENABLE
                              |  DRAM1_POWER_ENABLE
                              | FLASH0_POWER_ENABLE
                              | PROM_POWER_ENABLE;
    SYSCTRL->MEM_POWER_STARTUP = DRAM0_POWER_STARTUP
                               | DRAM1_POWER_STARTUP
                               | FLASH0_POWER_STARTUP
                               | PROM_POWER_STARTUP;
#endif /* if defined(CFG_REDUCED_DRAM) */
#endif /* if SLEEP_MODE_TEST == SLEEP_MODE_TEST_CORE_RETENTION || SLEEP_MODE_TEST == SLEEP_MODE_TEST_MEMORY_RETENTION */

#if SLEEP_MODE_TEST == SLEEP_MODE_TEST_NO_RETENTION
    /* To disable the clock detector, it is recommended to:
     * 1. Ignore the reset by setting the ACS_CLK_DET_CTRL.RESET_IGNORE bit.
     * 2. Disable the clock detector by resetting the ACS_CLK_DET_CTRL.ENABLE bit. */
    Sys_ACS_WriteRegister(&ACS->CLK_DET_CTRL, ((ACS->CLK_DET_CTRL | ((uint32_t)(0x1U << ACS_CLK_DET_CTRL_RESET_IGNORE_Pos))) &
        (~((uint32_t)(0x1U << ACS_CLK_DET_CTRL_ENABLE_Pos)))));

    /* Clear reset flags */
    RESET->DIG_STATUS = DIG_STATUS_CLEAR_FLAGS;
    Sys_ACS_WriteRegister(&ACS->RESET_STATUS, RESET_STATUS_CLEAR_FLAGS);
#endif /* if SLEEP_MODE_TEST == SLEEP_MODE_TEST_NO_RETENTION */

  /* Power Mode enter sleep */
  Sys_PowerModes_EnterPowerMode(&app_lowpower_mode_cfg);
}

/**
 * @brief GPIO wakeup Handler routine
 */
void GPIO_Wakeup_Process_Handler(void) {
#if GPIO_WAKEUP_PIN == 0
    WAKEUP_GPIO0_FLAG_CLEAR();
#elif GPIO_WAKEUP_PIN == 1
    WAKEUP_GPIO1_FLAG_CLEAR();
#elif GPIO_WAKEUP_PIN == 2
    WAKEUP_GPIO2_FLAG_CLEAR();
#else
  WAKEUP_GPIO3_FLAG_CLEAR();
#endif
  SetWakupSrc(1);
}

void RTC_Alarm_Wakeup_Process_Handler(void) {
  WAKEUP_RTC_ALARM_FLAG_CLEAR();
  SetWakupSrc(2);

  /* The RTC counters are reset (prescale and counter) */
  Sys_RTC_Config(RTC_CLK_SRC_STANDBY_CLK, RTC_RESET);
}

/**
 * @brief   Wakeup IRQ interrupt handler
 */
void WAKEUP_IRQHandler(void) {
  SYS_WATCHDOG_REFRESH();

  /* Call GPIO handler to process wakeup event */
#if GPIO_WAKEUP_PIN == 0
    if(ACS->WAKEUP_CTRL & WAKEUP_GPIO0_EVENT_SET)
#elif GPIO_WAKEUP_PIN == 1
    if(ACS->WAKEUP_CTRL & WAKEUP_GPIO1_EVENT_SET)
#elif GPIO_WAKEUP_PIN == 2
    if(ACS->WAKEUP_CTRL & WAKEUP_GPIO2_EVENT_SET)
#else
  if (ACS->WAKEUP_CTRL & WAKEUP_GPIO3_EVENT_SET)
#endif
  {
    GPIO_Wakeup_Process_Handler();
  }

  if (ACS->WAKEUP_CTRL & WAKEUP_RTC_ALARM_EVENT_SET) {
    RTC_Alarm_Wakeup_Process_Handler();
  }

  /* If there is an pending wakeup event set during the execution of this
   * Wakeup interrupt handler. Set the NVIC WAKEUP_IRQn so that the pending wakeup
   * event will be serviced again */
  if (ACS->WAKEUP_CTRL) {
    if (!NVIC_GetPendingIRQ(WAKEUP_IRQn)) {
      NVIC_SetPendingIRQ(WAKEUP_IRQn);
    }
  }
  else {
    /* Allow 2 slowclock delay to make sure synchronization flop have captured
     * ACS wakeup line
     */
    Sys_Delay(((CLK_DIV_CFG0->SLOWCLK_PRESCALE_BYTE) + 1) * 2);

    if (ACS->WAKEUP_CTRL) {
      if (!NVIC_GetPendingIRQ(WAKEUP_IRQn)) {
        NVIC_SetPendingIRQ(WAKEUP_IRQn);
      }
    }
  }
}

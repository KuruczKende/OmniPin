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
 * @file    app.c
 * @brief   Sleep Mode Test Application
 *
 */

#include <lowpower_clock.h>
#include "app.h"

/* Indicate the baseband wakeup interrupt BLE_SLP_IRQ */
uint32_t ble_slp_irq = 1;

/* Mask to get all reset flags from ACS_RESET_STATUS register */
#define ACS_RESET_STATUS_RESET_FLAGS_MASK         ((uint32_t)(0x03FF0000))

/* Mask to get ACS Reset flag from RESET_STATUS_DIG register */
#define RESET_DIG_STATUS_ACS_RESET_FLAGS_MASK     ((uint32_t)(0x00000001))

/* Counters to keep track the number of sleep cycles */
uint32_t sleep_cycle_wkfromRAM_cnt = 0;
uint32_t sleep_cycle_wkfromFLASH_cnt = 0;

/* Counters to keep track the number of breakpoint hits */
uint32_t breakpoint_wkfromRAM_cnt = 0;
uint32_t breakpoint_wkfromFLASH_cnt = 0;



/**
 * @brief Interrupt service routing of BLE WAKEUP event
 */
void BLE_SLP_IRQHandler(void)
{
#if DEBUG_SLEEP_GPIO

    Sys_GPIO_Set_Low(WAKEUP_ACTIVITY_BBTIMER);

    /* Toggle this pin 6 times to emulate application operations
     * for RTC wakeup in run mode */
    for(uint8_t i = 0; i < 6; i++)
    {
        Sys_GPIO_Toggle(WAKEUP_ACTIVITY_BBTIMER);
    }
#endif    /* DEBUG_SLEEP_GPIO */
}


/**
 * @brief Performs application operations and enters power modes
 */
void Main_Loop(void)
{
    while (1)
    {
        SYS_WATCHDOG_REFRESH();

        /*
         * If the low-power clock is ready or has not been configured to begin with,
         * attempt to enter a low-power state
         */
        if (LPClock_state == LPCLOCK_DISABLED || LPClock_state == LPCLOCK_READY)
        {
            GLOBAL_INT_DISABLE();

            SoC_Sleep();

            GLOBAL_INT_RESTORE();

            /* Only reached in the case where VDDC is enabled */

        }
    }
}

/**
 * @brief Sleep mode main application
 */
int main(void)
{
    /* Check if reset due to wakeup from sleep mode:
     *   - All reset flags from ACS_RESET_STATUS register are clear, and
     *   - ACS Reset flag from RESET_STATUS_DIG register is set (regardless of
     *     all other flags) */
    if (((ACS->RESET_STATUS & ACS_RESET_STATUS_RESET_FLAGS_MASK) == 0x0) &&
        ((RESET->DIG_STATUS & RESET_DIG_STATUS_ACS_RESET_FLAGS_MASK) == 0x1))
    {
        App_Sleep_Initialization();

        /* Reinitialize the system after wakeup */
        Sys_PowerModes_WakeupWithReset(&app_lowpower_mode_cfg);

        EnableAppInterrupts();

    }
    else /* Else: Not wakeup from SLEEP mode */
    {
        DisableAppInterrupts();

        /* IMPORTANT: always have this to make sure DEBUG_CATCH_GPIO is not frozen
         * (in case sleep then wake up from FLASH, main() is executed and in here
         * pad retention could be enabled)*/
        /* Disable pad retention */
        ACS_BOOT_CFG->PADS_RETENTION_EN_BYTE = PADS_RETENTION_DISABLE_BYTE;

        /* Configure clocks, GPIOs, trace interface and load trim data */
        DeviceInit();

        /* Enable all interrupts */
        EnableAppInterrupts();
    }

    /* Execute main loop */
    Main_Loop();
}

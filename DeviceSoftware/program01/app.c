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
 * @brief   Main application source file.
 *
 */

/* ----------------------------------------------------------------------------
 * Include Files
 * ------------------------------------------------------------------------- */

/* Device and library headers */
#include <hw.h>
#include <ble_abstraction.h>

/* Application headers */
#include "app.h"
#include "app_init.h"
#include "app_ble_bass.h"
#include "app_ble_cuss.h"
#include "app_ble_diss.h"
#include "app_ble_init.h"
#include "app_ble_msg_handler.h"
#include "app_bondlist_handler.h"
#include "app_lowpower_handler.h"
#include "app_lowpower_init.h"
#include "app_temperature_sensor.h"
#include "ble_protocol_config.h"

/* ----------------------------------------------------------------------------
 * Private Symbolic Constants
 * ------------------------------------------------------------------------- */


/* ----------------------------------------------------------------------------
 * Private Macros
 * ------------------------------------------------------------------------- */


/* ----------------------------------------------------------------------------
 * Private Type Definitions
 * ------------------------------------------------------------------------- */


/* ----------------------------------------------------------------------------
 * Global Variables
 * ------------------------------------------------------------------------- */

/**
 * @brief       Button status tracker.
 * @details     This variable is used to track if the button is pressed or not.
 */
static volatile uint8_t button_state = 0;

/* ----------------------------------------------------------------------------
 * Private Function Prototypes
 * ------------------------------------------------------------------------- */

/**
 * @brief       The primary loop function in the application.
 * @details     This function contains the application spin loop for the main
 *              processing.
 * @param       N/A
 * @return      N/A
 * @note        If the sample enters sleep mode with memory retention then
 *              the system will resume from this function after the wakeup
 *              sequence is complete.
 */
static void App_MainLoop(void);
static void App_ProcessButtonState(void);

/* ----------------------------------------------------------------------------
 * Private Function Definitions
 * ------------------------------------------------------------------------- */


/* ----------------------------------------------------------------------------
 * Public Function Definitions
 * ------------------------------------------------------------------------- */

/**
 * @brief       The main entry point for the program
 * @details     Calls all of the application's initialization functions
 *              before passing off to the application's infinite loop
 *              function (App_MainLoop).
 */
int main(void)
{
    /* Disable interrupts and exceptions temporarily at startup */
    App_DisableInterrupts();

    /* Configure clocks and load trim data */
    uint32_t trim_error __attribute__((unused)) = App_DeviceInit();

    /* Configure the application's GPIOs */
    App_GPIOInit();

    /* Configure the trace logger */
    App_SWMTraceInit();

    /* Print a message indicating that base functions have been initialized */
    swmLogInfo("__%s has started.\r\n", "ble_peripheral_server");

    swmLogInfo("    Number of bonds used is: %d/%d \r\n", BondList_Size(), BONDLIST_MAX_SIZE);

    /* Configure memory-retention sleep and its peripheral save/restore hooks */
    App_LowPower_Init(
        &App_MainLoop,
        &App_LowPower_SavePeripheralStates,
        &App_LowPower_RestorePeripheralStates
    );

    /* Configure RF parameters and initialize the BLE stack */
    App_BLE_SystemInit();

    /* Configure the BLE Battery Service */
#if APP_BLE_BASS_ENABLE
    App_BLE_BASSInit(trim_error);
#endif /* APP_BLE_BASS_ENABLE */

    /* Configure the BLE Device Information Service */
#if APP_BLE_DISS_ENABLE
    App_BLE_DISSInit();
#endif /* APP_BLE_DISS_ENABLE */

    /* Configure the BLE Custom Service */
#if APP_BLE_CUSS_ENABLE
    App_BLE_CUSSInit(trim_error);
#endif /* APP_BLE_CUSS_ENABLE */

    /* Subscribe application callback handlers to associated BLE events */
    App_BLE_MsgHandlersInit();

    /* Prepare advertising and scan response data (device name + company ID) */
    App_BLE_PrepareAdvScanData();

    /* Send a message to the BLE stack requesting a reset. This ensures that
     * BLE lower layers are properly configured according to host stack
     * requirements. The stack returns a GAPM_CMT_EVT / GAPM_RESET event upon
     * completion.
     * See App_BLE_ConfigHandler follow what happens next.
     */
    GAPM_SoftwareReset(); /* STEP 1 (see details in readme) */

    /* Enable BLE specific interrupts */
    App_BLE_EnableInterrupts();

    /* Configure the bondlist clearing functionality */
    App_Bondlist_Init();

    /* Enable interrupts and exceptions */
    App_EnableInterrupts();

    /* Execute the application's main spin loop */
    App_MainLoop();

    /* To avoid no return warning - should never be reached */
    return 0;
}

static void App_MainLoop(void)
{
    while (1)
    {
        /* Refresh the watchdog timer */
        SYS_WATCHDOG_REFRESH();

        /* Process BLE work only while the baseband is awake, then sleep if possible */
        if (BLE_Baseband_Is_Awake())
        {
            BLE_Kernel_Process();
            App_LowPower_SleepCheck();
        }
        else
        {
            Sys_PowerModes_IdleUntilBBAwake();
        }
    }
}

void GPIO3_IRQHandler(void)
{
    App_ProcessButtonState();
}

static void App_ProcessButtonState(void)
{
    uint8_t new_button_state = (Sys_GPIO_Read(BUTTON_GPIO) == 0);
    if (new_button_state != button_state)
    {
        button_state = new_button_state;
        App_BLE_CUSSProcessButton(button_state);
        App_Bondlist_ProcessButton(button_state);
    }
}

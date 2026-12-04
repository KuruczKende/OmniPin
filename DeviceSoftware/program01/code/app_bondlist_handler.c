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
 * @file    app_bondlist_handler.c
 * @brief   Source file for the application-specific bondlist functionality.
 *
 */

/* ----------------------------------------------------------------------------
 * Include Files
 * ------------------------------------------------------------------------- */

/* Device and library headers */
#include <ble_abstraction.h>
#include <hw.h>

/* Application headers */
#include "app_ble_msg_handler.h"
#include "app_bondlist_handler.h"
#include "app_init.h"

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


/* ----------------------------------------------------------------------------
 * Private Function Prototypes
 * ------------------------------------------------------------------------- */

/**
 * @brief       Callback handler for all events related to the bondlist.
 * @details     This callback function is executed whenever there is a
 *              bondlist related event from the Bluetooth Low Energy
 *              stack.
 *              See the App_Bondlist_Init() function for the full list
 *              of events linked to this callback.
 * @param       ks_msg_id_t const msg_id
 *                  The kernel message ID number.
 *              void const *param
 *                  A pointer to the message parameter.
 *              ke_task_id_t const dest_id
 *                  The destination task ID number.
 *              ke_task_id_t const src_id
 *                  The source task ID number.
 * @return      N/A
 */
static void App_Bondlist_MsgHandler(ke_msg_id_t const msg_id, void const *param,
    ke_task_id_t const dest_id, ke_task_id_t const src_id);

/* ----------------------------------------------------------------------------
 * Private Function Definitions
 * ------------------------------------------------------------------------- */

static void App_Bondlist_MsgHandler(ke_msg_id_t const msg_id, void const *param,
    ke_task_id_t const dest_id, ke_task_id_t const src_id)
{
    /* Process the event that triggered the handler */
    switch (msg_id)
    {
        /* Event: the button was held for 5s, clear the bond list */
        case APP_BONDLIST_TIMEOUT:
        {
            /* Clear the bond list and check for successful operation */
            if (BondList_RemoveAll())
            {
                /* Trigger the event to start blinking the LED which indicates
                 * that the list has been cleared */
                ke_msg_send_basic(
                    APP_BONDLIST_LED_TIMEOUT,
                    TASK_APP,
                    TASK_APP
                );
            }

            break;
        }

        /* Event: the bond list has been cleared, toggle the LED */
        case APP_BONDLIST_LED_TIMEOUT:
        {
            /* Toggle the LED */
            Sys_GPIO_Toggle(USER_LED_GPIO);

            /* Restart the timer for the next toggle event */
            ke_timer_set(
                APP_BONDLIST_LED_TIMEOUT,
                TASK_APP,
                TIMER_SETTING_MS(BONDLIST_LED_TOGGLE_INTERVAL_MS)
            );

            break;
        }
    }
}

/* ----------------------------------------------------------------------------
 * Public Function Definitions
 * ------------------------------------------------------------------------- */

void App_Bondlist_Init(void)
{
    /* Configure the callback function to handle the bondlist tasks */
    MsgHandler_Add(APP_BONDLIST_TIMEOUT, App_Bondlist_MsgHandler);     /* Clear bond list event */
    MsgHandler_Add(APP_BONDLIST_LED_TIMEOUT, App_Bondlist_MsgHandler); /* Toggle bond list LED event */
}

void App_Bondlist_ProcessButton(uint8_t button_state)
{
    if (button_state == 0)
    {
        /* GPIO0 has been disconnected from the ground (e.g. SW1 pushbutton
         * released). Stop timers used to track when the bond list should be
         * cleared. */
        ke_timer_clear(APP_BONDLIST_TIMEOUT, TASK_APP);
        ke_timer_clear(APP_BONDLIST_LED_TIMEOUT, TASK_APP);
    }
    else if (button_state == 1)
    {
        /* GPIO0 has been connected to the ground (e.g. SW1 pushbutton pressed).
         * Start a timer to clear the bond list once the button is held long
         * enough (i.e. button hasn't been released and timer hasn't reset for
         * the required duration). */
        ke_timer_set(
            APP_BONDLIST_TIMEOUT,
            TASK_APP,
            TIMER_SETTING_S(CLR_BONDLIST_HOLD_DURATION_S)
        );
    }
}

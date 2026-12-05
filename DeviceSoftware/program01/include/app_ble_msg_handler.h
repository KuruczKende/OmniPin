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
 * @file    app_ble_msg_handler.h
 * @brief   Header file for the application's message handlers.
 *
 */

#ifndef APP_BLE_MSG_HANDLER_H
#define APP_BLE_MSG_HANDLER_H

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
#include <ble_abstraction.h>

/* Application headers */

/* ----------------------------------------------------------------------------
 * Symbolic Constants
 * ------------------------------------------------------------------------- */

/**
 * @brief       Application-specific events
 * @details     Defines a set of custom events for specific use by this
 *              application. Can be used to link timers and callback functions
 *              to control how the event occurs and gets handled, respectively.
 */
enum appm_msg
{
    APPM_DUMMY_MSG = TASK_FIRST_MSG(TASK_ID_APP),
    BLE_STATES_TIMEOUT,
    APP_SLEEP_HOLD_TIMEOUT,
	APP_BASS_LEVEL_READ_TIMEOUT,
    APP_CUSS_NTF_TIMEOUT,
    APP_CUSS_BUTTON_NTF,
    APP_BONDLIST_TIMEOUT,
    APP_BONDLIST_LED_TIMEOUT,
};

/* ----------------------------------------------------------------------------
 * Macros
 * ------------------------------------------------------------------------- */

/**
 * @brief       Convert time into the kernel timer resolution
 * @details     A set of macros to convert a given time from regular units
 *              (e.g. on a second or millisecond scale) to the units used by
 *              the kernel timers (e.g. milliseconds).
 */
#define TIMER_SETTING_MS(MS)            (MS)
#define TIMER_SETTING_S(S)              ((S) * 1000)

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
 * @brief       Callback handler for BLE configuration events
 * @details     This callback function is executed whenever there is a
 *              configuration-related event from the BLE stack (e.g. profile
 *              added, service added).
 *              See the App_BLE_MsgHandlersInit() function for the full list
 *              of events linked to this callback.
 * @param       ks_msg_id_t const msg_id
 *                  The kernel message ID number.
 *              void const *param
 *                  The message parameter.
 *              ke_task_id_t const dest_id
 *                  The destination task ID number.
 *              ke_task_id_t const src_id
 *                  The source task ID number
 * @return      N/A
 */
void App_BLE_ConfigHandler(ke_msg_id_t const msg_id, void const *param,
    ke_task_id_t const dest_id, ke_task_id_t const src_id);

/**
 * @brief       Callback handler for BLE activity events
 * @details     This callback function is executed whenever there is an
 *              activity-related event from the BLE stack (e.g. activity has
 *              been created, activity has stopped).
 *              See the App_BLE_MsgHandlersInit() function for the full list
 *              of events linked to this callback.
 * @param       ks_msg_id_t const msg_id
 *                  The kernel message ID number.
 *              void const *param
 *                  The message parameter.
 *              ke_task_id_t const dest_id
 *                  The destination task ID number.
 *              ke_task_id_t const src_id
 *                  The source task ID number
 * @return      N/A
 */
void App_BLE_ActivityHandler(ke_msg_id_t const msg_id, void const *param,
    ke_task_id_t const dest_id, ke_task_id_t const src_id);

/**
 * @brief       Callback handler for BLE connection events
 * @details     This callback function is executed whenever there is a
 *              coonnection-related event from the BLE stack (e.g. connection
 *              established, disconnected, address resolved, etc.).
 *              See the App_BLE_MsgHandlersInit() function for the full list
 *              of events linked to this callback.
 * @param       ks_msg_id_t const msg_id
 *                  The kernel message ID number.
 *              void const *param
 *                  The message parameter.
 *              ke_task_id_t const dest_id
 *                  The destination task ID number.
 *              ke_task_id_t const src_id
 *                  The source task ID number
 * @return      N/A
 */
void App_BLE_ConnectionHandler(ke_msg_id_t const msg_id, void const *param,
    ke_task_id_t const dest_id, ke_task_id_t const src_id);

/**
 * @brief       Callback handler for BLE pairing events
 * @details     This callback function is executed whenever there is a
 *              pairing-related event from the BLE stack (e.g. bonding
 *              requested, encryption requested, etc.).
 *              See the App_BLE_MsgHandlersInit() function for the full list
 *              of events linked to this callback.
 * @param       ks_msg_id_t const msg_id
 *                  The kernel message ID number.
 *              void const *param
 *                  The message parameter.
 *              ke_task_id_t const dest_id
 *                  The destination task ID number.
 *              ke_task_id_t const src_id
 *                  The source task ID number
 * @return      N/A
 */
void App_BLE_PairingHandler(ke_msg_id_t const msg_id, void const *param,
    ke_task_id_t const dest_id, ke_task_id_t const src_id);

/**
 * @brief       Callback handler for connection state LED events
 * @details     This callback function is executed whenever there is an event
 *              related to the connection state LED. When called, the fucntion
 *              resets a kernel timer used to track the ON/OFF state of the LED
 *              and toggles the LED to the correct status position.
 *              See the App_BLE_MsgHandlersInit() function for the full list
 *              of events linked to this callback.
 * @param       ks_msg_id_t const msg_id
 *                  The kernel message ID number.
 *              void const *param
 *                  The message parameter.
 *              ke_task_id_t const dest_id
 *                  The destination task ID number.
 *              ke_task_id_t const src_id
 *                  The source task ID number
 * @return      N/A
 */
void App_BLE_LEDHandler(ke_msg_id_t const msg_id, void const *param,
    ke_task_id_t const dest_id, ke_task_id_t const src_id);

/**
 * @brief       Set up advertising and scan response data buffers
 * @details     Loads the device name and company ID into the app_adv_data
 *              buffer used as the advertising data, and loads company ID into
 *              the app_scan_rsp_data buffer that is used as a scan response.
 * @param       N/A
 * @return      N/A
 */
void App_BLE_PrepareAdvScanData(void);

/* ----------------------------------------------------------------------------
 * Close the 'extern "C"' block
 * ------------------------------------------------------------------------- */
#ifdef __cplusplus
}
#endif /* ifdef __cplusplus */

#endif /* APP_BLE_MSG_HANDLER_H */

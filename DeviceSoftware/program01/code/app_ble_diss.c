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
 * @file    app_ble_diss.c
 * @brief   Source file for the Device Information Service Server (DISS).
 *
 */

/* ----------------------------------------------------------------------------
 * Include Files
 * ------------------------------------------------------------------------- */

/* Device and library headers */

/* Application headers */
#include "app_ble_diss.h"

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
 * @brief       The Device Information structured used by the DISS
 * @details     This structure compiles the device information data and lengths
 *              and is passed into the DISS so that the information can be
 *              shared with peer devices.
 */
const struct DISS_DeviceInfo_t diss_device_info =
{
    .MANUFACTURER_NAME = {
        .len = APP_DISS_MANUFACTURER_NAME_LEN,
        .data = (uint8_t*) APP_DISS_MANUFACTURER_NAME
    },
    .MODEL_NB_STR = {
        .len = APP_DISS_MODEL_NB_STR_LEN,
        .data = (uint8_t*) APP_DISS_MODEL_NB_STR
    },
    .SERIAL_NB_STR = {
        .len = APP_DISS_SERIAL_NB_STR_LEN,
        .data = (uint8_t*) APP_DISS_SERIAL_NB_STR
    },
    .FIRM_REV_STR = {
        .len = APP_DISS_FIRM_REV_STR_LEN,
        .data = (uint8_t*) APP_DISS_FIRM_REV_STR
    },
    .SYSTEM_ID = {
        .len = APP_DISS_SYSTEM_ID_LEN,
        .data = (uint8_t*) APP_DISS_SYSTEM_ID
    },
    .HARD_REV_STR = {
        .len = APP_DISS_HARD_REV_STR_LEN,
        .data = (uint8_t*) APP_DISS_HARD_REV_STR
    },
    .SW_REV_STR = {
        .len = APP_DISS_SW_REV_STR_LEN,
        .data = (uint8_t*) APP_DISS_SW_REV_STR
    },
    .IEEE = {
        .len = APP_DISS_IEEE_LEN,
        .data = (uint8_t*) APP_DISS_IEEE
    },
    .PNP = {
        .len = APP_DISS_PNP_ID_LEN,
        .data = (uint8_t*) APP_DISS_PNP_ID
    },
};

/* ----------------------------------------------------------------------------
 * Private Function Prototypes
 * ------------------------------------------------------------------------- */


/* ----------------------------------------------------------------------------
 * Private Function Definitions
 * ------------------------------------------------------------------------- */


/* ----------------------------------------------------------------------------
 * Public Function Definitions
 * ------------------------------------------------------------------------- */

void App_BLE_DISSInit(void)
{
    /* Initialize the service */
    DISS_Initialize(APP_DISS_FEATURES, &diss_device_info);
}

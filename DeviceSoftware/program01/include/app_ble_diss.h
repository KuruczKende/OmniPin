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
 * @file    app_ble_diss.h
 * @brief   Header file for the Device Information Service Server (DISS).
 *
 */

#ifndef APP_BLE_DISS_H
#define APP_BLE_DISS_H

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

/* ----- Define general Device Info Service Server (DISS) settings --------- */

/**
 * @brief       The characteristics to add to the Device Information Service
 * @details     All of the characteristics for the DISS are optional, though
 *              some may be required for specific profiles. This setting can
 *              be used to select with characteristics/features should be added
 *              to the DISS.
 *              Set this to:
 *                  => DIS_ALL_FEAT_SUP to include all characteristics
 *                  => DIS_MANUFACTURER_NAME_CHAR_SUP_BIT to add the manufacturer name
 *                  => DIS_MODEL_NB_STR_CHAR_SUP_BIT to add the model number
 *                  => DIS_SERIAL_NB_STR_CHAR_SUP_BIT to add the serial number
 *                  => DIS_HARD_REV_STR_CHAR_SUP_BIT to add the hardware revision
 *                  => DIS_FIRM_REV_STR_CHAR_SUP_BIT to add the firmware revision
 *                  => DIS_SW_REV_STR_CHAR_SUP_BIT to add the software revision
 *                  => DIS_SYSTEM_ID_CHAR_SUP_BIT to add the system ID
 *                  => DIS_IEEE_CHAR_SUP_BIT to add the IEEE 11073-20601 certificate
 *                  => DIS_PNP_ID_CHAR_SUP_BIT to add the PnP ID
 *                  => any combination of the above chained with the OR operator
 */
#define APP_DISS_FEATURES               (DIS_ALL_FEAT_SUP)

/* ----- Define characteristics used by the DISS --------------------------- */

/**
 * @brief       The Manufacturer Name characteristic
 * @details     A string indicating the name of the manufacturer of the device.
 */
#define APP_DISS_MANUFACTURER_NAME      ("Peripheral_DISS")
#define APP_DISS_MANUFACTURER_NAME_LEN  (15)

/**
 * @brief       The Model Number String characteristic
 * @details     A string indicating the model number of the device.
 */
#define APP_DISS_MODEL_NB_STR           ("RW-BLE-1.0")
#define APP_DISS_MODEL_NB_STR_LEN       (10)

/**
 * @brief       The Serial Number String characteristic
 * @details     A string indicating the serial number of the device.
 */
#define APP_DISS_SERIAL_NB_STR          ("1.0.0.0-LE")
#define APP_DISS_SERIAL_NB_STR_LEN      (10)

/**
 * @brief       The Hardware Revision String characteristic
 * @details     A string indicating the hardware revision number of the device.
 */
#define APP_DISS_HARD_REV_STR           ("1.0.0")
#define APP_DISS_HARD_REV_STR_LEN       (5)

/**
 * @brief       The Firmware Revision String characteristic
 * @details     A string indicating the firmware revision number of the device.
 */
#define APP_DISS_FIRM_REV_STR           ("6.1.2")
#define APP_DISS_FIRM_REV_STR_LEN       (5)

/**
 * @brief       The Software Revision String characteristic
 * @details     A string indicating the software revision number of the device.
 */
#define APP_DISS_SW_REV_STR             ("6.3.0")
#define APP_DISS_SW_REV_STR_LEN         (5)

/**
 * @brief       The System ID characteristic
 * @details     A string of bytes indicating the system ID of the device,
 *              ordered from LSB to MSB.
 */
#define APP_DISS_SYSTEM_ID              ("\x12\x34\x56\xFF\xFE\x9A\xBC\xDE")
#define APP_DISS_SYSTEM_ID_LEN          (8)

/**
 * @brief       The IEEE Certificate characteristic
 * @details     A string of bytes indicating the IEEE 11073-20601 Regulatory
 *              Certification Data List of the device that shows how the device
 *              is certified.
 * @note        The string provided here is just a dummy value provided for
 *              demonstration purposes.
 */
#define APP_DISS_IEEE                   ("\xFF\xEE\xDD\xCC\xBB\xAA")
#define APP_DISS_IEEE_LEN               (6)

/**
 * @brief       The Plug and Play ID characteristic
 * @details     A string bytes indicating the PnP ID of the device, ordered
 *              from LSB to MSB. The first byte is used for the Vendor ID
 *              Source, the next two bytes for the Vendor ID, the next two
 *              bytes for the Product ID, and the last two bytes for the
 *              Product Version. For our demo string we have:
 *                  Vendor ID Source: 0x02 (USB Implementer's Forum ID)
 *                  Vendor ID: 0x1057 (onsemi ID)
 *                  Product ID: 0x0040
 *                  Product Version: 0x0300
 */
#define APP_DISS_PNP_ID                 ("\x02\x57\x10\x40\x00\x00\x03")
#define APP_DISS_PNP_ID_LEN             (7)

/* ----------------------------------------------------------------------------
 * Macros
 * ------------------------------------------------------------------------- */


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
 * @brief       Initialize the Device Information Service Server
 * @details     Compiles a device information structure and uses the DIS
 *              library to initialize the service.
 * @param       N/A
 * @return      N/A
 */
void App_BLE_DISSInit(void);

/* ----------------------------------------------------------------------------
 * Close the 'extern "C"' block
 * ------------------------------------------------------------------------- */
#ifdef __cplusplus
}
#endif /* ifdef __cplusplus */

#endif /* APP_BLE_DISS_H */

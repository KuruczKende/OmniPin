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
 * @file    ble_protocol_config.h
 * @brief   BLE protocol layer configurations header
 *
 */

#ifndef BLE_PROTOCOL_CONFIG_H
#define BLE_PROTOCOL_CONFIG_H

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
#include <ble.h>
#include <flash_rom.h>

/* Application headers */

/* ----------------------------------------------------------------------------
 * Symbolic Constants
 * ------------------------------------------------------------------------- */

/* ----- App-controlled BLE stack variables for adjusting FLASH usage ------ */

/**
 * @brief       Define the desired number of bonds to be stored in the FLASH
 */
#define BONDLIST_MAX_SIZE               (28)

/* ----- App-controlled BLE stack variables for adjusting RAM usage -------- */

/**
 * @brief       Enable custom heap memory size
 * @details     The heap memory size is used by the kernel and BLE stack, and
 *              may be customized to adjust application RAM usage. See the
 *              defines prefixed with APP_RWIP_ to adjust the custom heap
 *              sizing.
 *              Set this to:
 *                  => 0 to disable custom heap sizes and use the default
 *                  => 1 to enable the application custom heap sizes
 */
#define APP_HEAP_SIZE_DEFINED           (1)

/**
 * @brief       Maximum number of connections
 * @details     The maximum number of simultaneous connections that the device
 *              will need to handle for the application.
 *              This value may range from 0 to 10.
 */
#define APP_MAX_NB_CON                  (10)

/**
 * @brief       Maximum number of BLE activities used by the application
 * @details     Some examples of BLE activities include:
 *                  - scanning for nearby devices
 *                  - connecting to a device
 *                  - discovering services & characteristics
 *                  - reading from a characteristic
 *                  - writing to a characteristic
 *                  - subscribing to notifications for a characteristic
 *                  - disconnecting from  a device
 */
#define APP_MAX_NB_ACTIVITY             (11)

/**
 * @brief       Maximum number of profiles used by the application
 * @details     Some common profiles includes:
 *                  - Generic Access Profile (GAP)
 *                  - Generic Attribute Profile (GATT)
 *                  - Battery Service Server Profile (BASS)
 *                  - Device Information Service Server Profile (DISS)
 */
#define APP_MAX_NB_PROFILES             (8)

/**
 * @brief       Size of environment variables in heap memory
 */
#define APP_RWIP_HEAP_ENV_SIZE          ((600 + (APP_MAX_NB_ACTIVITY) * 230) + \
                                            APP_MAX_NB_CON * ((sizeof(struct gapc_env_tag)  + KE_HEAP_MEM_RESERVED) + \
                                                (sizeof(struct gattc_env_tag)  + KE_HEAP_MEM_RESERVED) + \
                                                (sizeof(struct l2cc_env_tag)   + KE_HEAP_MEM_RESERVED)) + \
                                            ((APP_MAX_NB_ACTIVITY)*(sizeof(struct gapm_actv_scan_tag) + KE_HEAP_MEM_RESERVED)))

/**
 * @brief       Size of data base memory in heap
 */
#define APP_RWIP_HEAP_DB_SIZE           (3072)

/**
 * @brief       Size of message heap memory
 */
#define APP_RWIP_HEAP_MSG_SIZE          ((1650 + 2 * \
                                            ((16 + (APP_MAX_NB_ACTIVITY - 1) * 56) + \
                                                (58 + (APP_MAX_NB_ACTIVITY - 1) * 26) + \
                                                ((APP_MAX_NB_ACTIVITY) * 66) + \
                                                ((APP_MAX_NB_ACTIVITY) * 100) + \
                                                ((APP_MAX_NB_ACTIVITY) * 12))) + \
                                            (((BLEHL_HEAP_MSG_SIZE_PER_CON * APP_MAX_NB_CON) > BLEHL_HEAP_DATA_THP_SIZE) \
                                                ? (BLEHL_HEAP_MSG_SIZE_PER_CON * APP_MAX_NB_CON) : BLEHL_HEAP_DATA_THP_SIZE)) \

/**
 * @brief       Non-retention memory in heap for security algorithm calculations
 */
#define APP_RWIP_HEAP_NON_RET_SIZE      (328 * 2)

/**
 * @brief       Enables the application to provide the seed value for the BLE
 *              stack's random number generator.
 * @details     Set this to:
 *                  => 0 to use the seed provided by the BLE stack
 *                  => 1 to use the seed provided by the application
 * @note        Implementation can be found in ble_protocol_support.c
 */
#define APP_BLE_RAND_SEED_DEFINED       (0)

/**
 * @brief       Enables the application to provide a custom random number
 *              generator function for BLE stack operations.
 * @details     Set this to:
 *                  => 0 to use the default random number generator function (rand())
 *                  => 1 to use the application-provided random number generator function
 * @note        Implementation can be found in ble_protocol_support.c
 */
#define APP_BLE_RAND_GENERATE_DEFINED   (0)

/**
 * @brief       Enables the application to provide a custom RSSI calculation to
 *              be used by the BLE stack.
 * @details     Set this to:
 *                  => 0 to use the default RSSI calculation (see ble_protocol_support.c)
 *                  => 1 to use the application-provided RSSI calculation
 * @note        Implementation can be found in ble_protocol_support.c
 */
#define APP_BLE_RSSI_CONVERSION_DEFINED (0)

/**
 * @brief       RF oscillator accuracy in ppm
 */
#define RADIO_CLOCK_ACCURACY            (20)

/**
 * @brief       Lower power clock period
 */
#define LPCLK_PERIOD_VALUE              (float)(1000000.0f / 32768)

/**
 * @brief       Enable RF tester pattern
 */
#define RF_TESTER_GENERATES_PATTERN     (0)

/**
 * @brief       It should reflect GPIO configuration
 */
#define DTM_ANTENNA_ID_TO_PATTERN       { 0x0, 0x01, 0x02, 0x03}

/**
 * @brief       Enable application-specified private key and public key
 * @details     Set this to:
 *                  => 0 to disable the use of application defined keys
 *                  => 1 to enable the use of application defined keys
 */
#define APP_SECURELE_KEYS_FORCED        (0)

/**
 * @brief       Application-provided private key
 * @details     A 256-bit private key used to decrypt data when using a secure
 *              connection.
 * @note        APP_SECURELE_KEYS_FORCED must be enabled to use this key.
 */
#define APP_PRIVATE_KEY                 { 0xEC, 0x89, 0x3C, 0x11, 0xBB, 0x2E, \
                                          0xEB, 0x5C, 0x80, 0x88, 0x63, 0x57, \
                                          0xCC, 0xE2, 0x05, 0x17, 0x20, 0x75, \
                                          0x5A, 0x26, 0x3E, 0x8D, 0xCF, 0x26, \
                                          0x63, 0x1D, 0x26, 0x0B, 0xCE, 0x4D, \
                                          0x9E, 0x07 }

/**
 * @brief       Application-provided public key
 * @details     A 512-bit public key used to encrypt data when using a secure
 *              connection.
 * @note        APP_SECURELE_KEYS_FORCED must be enabled to use this key.
 */
#define APP_PUBLIC_KEY                  { 0x56, 0x09, 0x79, 0x1D, 0x5A, 0x5F, \
                                          0x4A, 0x5C, 0xFE, 0x89, 0x56, 0xEC, \
                                          0xE6, 0xF7, 0x92, 0x21, 0xAC, 0x93, \
                                          0x99, 0x10, 0x51, 0x82, 0xF4, 0xDD, \
                                          0x84, 0x07, 0x50, 0x99, 0xE7, 0xC2, \
                                          0xF1, 0xC8, \
                                          0x40, 0x84, 0xB4, 0xA6, 0x08, 0x67, \
                                          0xFD, 0xAC, 0x81, 0x5D, 0xB0, 0x41, \
                                          0x27, 0x75, 0x9B, 0xA7, 0x92, 0x57, \
                                          0x0C, 0x44, 0xB1, 0x57, 0x7C, 0x76, \
                                          0x5B, 0x56, 0xF0, 0xBA, 0x03, 0xF4, \
                                          0xAA, 0x67}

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


/* ----------------------------------------------------------------------------
 * Close the 'extern "C"' block
 * ------------------------------------------------------------------------- */
#ifdef __cplusplus
}
#endif /* ifdef __cplusplus */

#endif /* BLE_PROTOCOL_CONFIG_H */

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
 * @file    app_ble_cuss.h
 * @brief   Header file for the application-specific Bluetooth Custom Service
 *          Server (CUSS) which includes two custom services (CS0 and CS1).
 *
 */

#ifndef APP_BLE_CUSS_H
#define APP_BLE_CUSS_H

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

/* ----- Define general Custom Service Server (CUSS) settings -------------- */

/**
 * @brief       Enable the temperature value characteristic within CS1
 * @details     This setting can be used to enable or disable the temperature
 *              characteristic from Custom Service 1. Disabling this setting
 *              removes the characteristic from the attribute database and
 *              data buffers, and disables the notifications for the
 *              characteristic.
 *              Set this to:
 *                  => 0 to disable the temperature characteristic
 *                  => 1 to enable the temperature characteristic
 */
#define CUSS_ENABLE_TEMPERATURE_CHAR    (1)

/**
 * @brief       The time interval (in seconds) between CUSS notifications
 * @details     This value is passed to App_BLE_CUSSInitNotifications to set
 *              a kernel timer for the APP_CUSS_NTF_TIMEOUT event. This
 *              event updates values of characteristics in the CUSS and sends
 *              out notifications for those characteristics.
 *              Set this to 0 to disable the periodic notifications.
 */
#define CUSS_NOTIFICATION_INTERVAL_S    (10)    /* 10 seconds */

/* ----- Define settings for custom service 0 ------------------------------ */

/**
 * @brief       The UUID for the application's first custom service
 * @details     This 128-bit UUID is used during Bluetooth Low Energy
 *              communications and the transfer of data to identify custom
 *              service 0 and its characteristics.
 */
#define CS_SVC_UUID                     { 0x24, 0xdc, 0x0e, 0x6e, 0x01, 0x40, \
                                          0xca, 0x9e, 0xe5, 0xa9, 0xa3, 0x00, \
                                          0xb5, 0xf3, 0x93, 0xe0 }

/**
 * @brief       The UUIDs for the characteristics of custom service 0
 * @details     These 128-bit UUIDs are used during Bluetooth Low Energy
 *              communications to identify the various characteristics and data
 *              that belong to custom service 0.
 *              Refer to the ReadMe for details about the functions of each
 *              characteristic.
 */
#define CS_CHAR_TX_UUID                 { 0x24, 0xdc, 0x0e, 0x6e, 0x02, 0x40, \
                                          0xca, 0x9e, 0xe5, 0xa9, 0xa3, 0x00, \
                                          0xb5, 0xf3, 0x93, 0xe0 }
#define CS_CHAR_RX_UUID                 { 0x24, 0xdc, 0x0e, 0x6e, 0x03, 0x40, \
                                          0xca, 0x9e, 0xe5, 0xa9, 0xa3, 0x00, \
                                          0xb5, 0xf3, 0x93, 0xe0 }
#define CS_CHAR_LONG_TX_UUID            { 0x24, 0xdc, 0x0e, 0x6e, 0x04, 0x40, \
                                          0xca, 0x9e, 0xe5, 0xa9, 0xa3, 0x00, \
                                          0xb5, 0xf3, 0x93, 0xe0 }
#define CS_CHAR_LONG_RX_UUID            { 0x24, 0xdc, 0x0e, 0x6e, 0x05, 0x40, \
                                          0xca, 0x9e, 0xe5, 0xa9, 0xa3, 0x00, \
                                          0xb5, 0xf3, 0x93, 0xe0 }

/**
 * @brief       The maximum length of data, in bytes, of the characteristics
 * @details     These max values determine the size of each of the
 *              characteristics in this service and are used by the application
 *              to transfers data to and from the buffers used for Bluetooth
 *              Low Energy communication.
 */
#define CS_VALUE_MAX_LENGTH             (20)    /* Used by the TX and RX characteristics */
#define CS_LONG_VALUE_MAX_LENGTH        (40)    /* Used by the TX_LONG and RX_LONG characteristics */

/**
 * @brief       The descriptors for the characteristics of custom service 0
 * @details     These descriptors are packaged with their respective
 *              characteristics to provide metadata within Bluetooth Low Energy
 *              communications.
 */
#define CS_CHAR_TX_NAME                 "TX_VALUE"
#define CS_CHAR_RX_NAME                 "RX_VALUE"
#define CS_CHAR_LONG_TX_NAME            "TX_VALUE_LONG"
#define CS_CHAR_LONG_RX_NAME            "RX_VALUE_LONG"

/**
 * @brief       Set the use of indications for the RX_VALUE_LONG characteristic
 * @details     The client can receive data from the server either via
 *              notification (does not require acknowledgement) or indication
 *              (requires acknowledgement).
 *              Set this to:
 *                  => 0 to disable the use of indication
 *                  => 1 to enable the use of indication
 */
#define RX_LONG_USE_INDICATION          (0)

/**
 * @brief       The permissions of the characteristics
 * @details     These set of definitions are used to set the permissions for
 *              the characteristics in the attribute database. The full set of
 *              possible permissions are found in att.h, which contains the
 *              attribute protocol definitions.
 *              Some permissions used in this application are:
 *                  => PERM(RD, ENABLE) enables the read access
 *                  => PERM(NTF, ENABLE) enables notification access
 *                  => PERM(IND, ENABLE) enables indication access
 *                  => PERM(WRITE_REQ, ENABLE) enables write (request) access
 *                  => PERM(WRITE_COMMAND, ENABLE) enables write access
 *                  => PERM(RP, SEC_CON) sets read access to require a secure
 *                     connection with the client
 * @note        NTF and WRITE_REQ are an unacknowledged types, while IND and
 *              WRITE_COMMAND must be acknowledged by the client.
 */
#define CS_TX_PERMISSIONS               (PERM(RD, ENABLE) \
                                         | PERM(WRITE_REQ, ENABLE) \
                                         | PERM(WRITE_COMMAND, ENABLE) \
                                         | PERM(RP, SEC_CON))
#define CS_RX_PERMISSIONS               (PERM(RD, ENABLE) | PERM(NTF, ENABLE))
#define CS_TX_LONG_PERMISSIONS          (PERM(RD, ENABLE) \
                                         | PERM(WRITE_REQ, ENABLE) \
                                         | PERM(WRITE_COMMAND, ENABLE))
#if RX_LONG_USE_INDICATION
    #define CS_RX_LONG_PERMISSIONS      (PERM(RD, ENABLE) | PERM(IND, ENABLE))
#else /* if RX_LONG_USE_INDICATION */
    #define CS_RX_LONG_PERMISSIONS      (PERM(RD, ENABLE) | PERM(NTF, ENABLE))
#endif /* if RX_LONG_USE_INDICATION */

/* ----- Define settings for custom service 1 ------------------------------ */

/**
 * @brief       The UUID for the application's second custom service
 * @details     This 128-bit UUID is used during Bluetooth Low Energy
 *              communications and the transfer of data to identify custom
 *              service 1 and its characteristics. This service focuses on the
 *              communication of 3 physical values: Button input, LED output,
 *              and Temperature input.
 */
#define CS_BLT_SVC_UUID                 { 0x24, 0xdc, 0x0e, 0x6e, 0x01, 0x50, \
                                          0xca, 0x9e, 0xe5, 0xa9, 0xa3, 0x00, \
                                          0xb5, 0xf3, 0x93, 0xe0 }

/**
 * @brief       The UUIDs for the characteristics of custom service 1
 * @details     These 128-bit UUIDs are used during Bluetooth Low Energy
 *              communications to identify the various characteristics and data
 *              that belong to custom service 1.
 *              Refer to the ReadMe for details about the functions of each
 *              characteristic.
 */
#define CS_CHAR_BUTTON_UUID             { 0x24, 0xdc, 0x0e, 0x6e, 0x04, 0x50, \
                                          0xca, 0x9e, 0xe5, 0xa9, 0xa3, 0x00, \
                                          0xb5, 0xf3, 0x93, 0xe0 }
#define CS_CHAR_LED_UUID                { 0x24, 0xdc, 0x0e, 0x6e, 0x03, 0x50, \
                                          0xca, 0x9e, 0xe5, 0xa9, 0xa3, 0x00, \
                                          0xb5, 0xf3, 0x93, 0xe0 }
#define CS_CHAR_TEMP_UUID               { 0x24, 0xdc, 0x0e, 0x6e, 0x02, 0x50, \
                                          0xca, 0x9e, 0xe5, 0xa9, 0xa3, 0x00, \
                                          0xb5, 0xf3, 0x93, 0xe0 }

/**
 * @brief       The maximum length of data, in bytes, of the characteristics
 * @details     These max values determine the size of each of the
 *              characteristics in this service and are used by the application
 *              to transfers data to and from the buffers used for Bluetooth
 *              Low Energy communication.
 */
#define CS_BUTTON_MAX_LENGTH            (1) /* Used by the Button characteristic */
#define CS_LED_MAX_LENGTH               (1) /* Used by the LED characteristic */
#define CS_TEMPERATURE_MAX_LENGTH       (4) /* Used by the Temperature characteristic */

/**
 * @brief       The descriptors for the characteristics of custom service 1
 * @details     These descriptors are packaged with their respective
 *              characteristics to provide metadata within Bluetooth Low Energy
 *              communications.
 */
#define CS_CHAR_BUTTON_NAME             "BUTTON_STATE"
#define CS_CHAR_LED_NAME                "LED_STATE"
#define CS_CHAR_TEMP_NAME               "TEMPERATURE_VALUE"

/**
 * @brief       The permissions of the characteristics
 * @details     These set of definitions are used to set the permissions for
 *              the characteristics in the attribute database. The full set of
 *              possible permissions are found in att.h, which contains the
 *              attribute protocol definitions.
 *              Some permissions used in this application are:
 *                  => PERM(RD, ENABLE) enables the read access
 *                  => PERM(NTF, ENABLE) enables notification access
 *                  => PERM(IND, ENABLE) enables indication access
 *                  => PERM(WRITE_REQ, ENABLE) enables write (request) access
 *                  => PERM(WRITE_COMMAND, ENABLE) enables write access
 *                  => PERM(RP, SEC_CON) sets read access to require a secure
 *                     connection with the client
 * @note        NTF and WRITE_REQ are an unacknowledged types, while IND and
 *              WRITE_COMMAND must be acknowledged by the client.
 */
#define CS_BUTTON_PERMISSIONS           (PERM(RD, ENABLE) | PERM(NTF, ENABLE))
#define CS_LED_PERMISSIONS              (PERM(RD, ENABLE) \
                                         | PERM(WRITE_REQ, ENABLE) \
                                         | PERM(WRITE_COMMAND, ENABLE))
#define CS_TEMP_PERMISSIONS             (PERM(RD, ENABLE) | PERM(NTF, ENABLE))

/* ----- Define database indices for the customer services ----------------- */

/**
 * @brief       The IDs for the application's custom services
 * @details     These IDs are used to index which custom service the attributes
 *              belong to, and are used to look up those attributes in the GATT
 *              custom service database.
 */
typedef enum
{
    CUSS_SVC0,
    CUSS_SVC1,
} App_CustomServiceIDs_t;

/**
 * @brief       The indices for the application's first custom service
 * @details     These indices are used to store and to look up the different
 *              attributes/characteristics in the database array for custom
 *              service 0.
 */
enum App_CS0Attributes_t
{
    /* Service 0 */
    CS0_SERVICE_IDX,

    /* TX Characteristic in Service 0 */
    CS0_TX_VALUE_CHAR_IDX,      /* Characteristic */
    CS0_TX_VALUE_VAL_IDX,       /* Value */
    CS0_TX_VALUE_CCC_IDX,       /* Client Characteristic Configuration */
    CS0_TX_VALUE_USR_DSCP_IDX,  /* User Description */

    /* RX Characteristic in Service 0 */
    CS0_RX_VALUE_CHAR_IDX,
    CS0_RX_VALUE_VAL_IDX,
    CS0_RX_VALUE_CCC_IDX,
    CS0_RX_VALUE_USR_DSCP_IDX,

    /* TX Long Characteristic in Service 0 */
    CS0_TX_LONG_VALUE_CHAR_IDX,
    CS0_TX_LONG_VALUE_VAL_IDX,
    CS0_TX_LONG_VALUE_CCC_IDX,
    CS0_TX_LONG_VALUE_USR_DSCP_IDX,

    /* RX Long Characteristic in Service 0 */
    CS0_RX_LONG_VALUE_CHAR_IDX,
    CS0_RX_LONG_VALUE_VAL_IDX,
    CS0_RX_LONG_VALUE_CCC_IDX,
    CS0_RX_LONG_VALUE_USR_DSCP_IDX,

    /* Max number of services and characteristics */
    CS0_ATT_DB_SIZE,
};

/**
 * @brief       The indices for the application's second custom service
 * @details     These indices are used to store and to look up the different
 *              attributes/characteristics in the database array for custom
 *              service 1.
 */
enum App_CS1Attributes_t
{
    /* Service 1 */
    CS1_SERVICE_IDX,

    /* Button Characteristic in Service 1 */
    CS1_BUTTON_VALUE_CHAR_IDX,
    CS1_BUTTON_VALUE_VAL_IDX,
    CS1_BUTTON_VALUE_CCC_IDX,
    CS1_BUTTON_VALUE_USR_DSCP_IDX,

    /* LED Characteristic in Service 1 */
    CS1_LED_VALUE_CHAR_IDX,
    CS1_LED_VALUE_VAL_IDX,
    CS1_LED_VALUE_CCC_IDX,
    CS1_LED_VALUE_USR_DSCP_IDX,

    /* Temperature Characteristic in Service 1 */
    CS1_TEMP_VALUE_CHAR_IDX,
    CS1_TEMP_VALUE_VAL_IDX,
    CS1_TEMP_VALUE_CCC_IDX,
    CS1_TEMP_VALUE_USR_DSCP_IDX,

    /* Max number of services and characteristics */
    CS1_ATT_DB_SIZE,
};

/* ----------------------------------------------------------------------------
 * Macros
 * ------------------------------------------------------------------------- */


/* ----------------------------------------------------------------------------
 * Type Definitions
 * ------------------------------------------------------------------------- */

/**
 * @brief       Data buffers used by customer service 0
 * @details     This collection of buffers is used to store the application
 *              data that is sent or received via Bluetooth Low Energy
 *              communication for the different services and characteristics.
 * @note        The TX and RX designators are from the client's perspective,
 *              so TX is actually data received "from the air" and RX is data
 *              sent "to the air".
 */
struct App_CS0Buffers_t
{
    /* From Bluetooth transfer buffer (used with TX characteristic) */
    uint8_t from_air_buffer[CS_VALUE_MAX_LENGTH];
    uint16_t from_air_cccd_value[APP_MAX_NB_CON];

    /* To Bluetooth transfer buffer (used with RX characteristic) */
    uint8_t to_air_buffer[CS_VALUE_MAX_LENGTH];
    uint16_t to_air_cccd_value[APP_MAX_NB_CON];

    /* From Bluetooth long transfer buffer (used with TX Long characteristic) */
    uint8_t from_air_buffer_long[CS_LONG_VALUE_MAX_LENGTH];
    uint16_t from_air_cccd_value_long[APP_MAX_NB_CON];

    /* To Bluetooth long transfer buffer (used with RX Long characteristic) */
    uint8_t to_air_buffer_long[CS_LONG_VALUE_MAX_LENGTH];
    uint16_t to_air_cccd_value_long[APP_MAX_NB_CON];
};

/**
 * @brief       Data buffers used by customer service 1
 * @details     This collection of buffers is used to store the application
 *              data that is sent or received via Bluetooth Low Energy
 *              communication for the different services and characteristics.
 */
struct App_CS1Buffers_t
{
    /* To Bluetooth Button transfer buffer */
    uint8_t button_to_air_buffer[CS_BUTTON_MAX_LENGTH];
    uint16_t button_to_air_cccd_value[APP_MAX_NB_CON];

    /* From Bluetooth LED transfer buffer */
    uint8_t led_from_air_buffer[CS_LED_MAX_LENGTH];
    uint16_t led_from_air_cccd_value[APP_MAX_NB_CON];

#if CUSS_ENABLE_TEMPERATURE_CHAR
    /* To Bluetooth Temperature transfer buffer */
    uint8_t temp_to_air_buffer[CS_TEMPERATURE_MAX_LENGTH];
    uint16_t temp_to_air_cccd_value[APP_MAX_NB_CON];
#endif /* CUSS_ENABLE_TEMPERATURE_CHAR */
};

/* ----------------------------------------------------------------------------
 * Global Variables
 * ------------------------------------------------------------------------- */


/* ----------------------------------------------------------------------------
 * Function Prototypes
 * ------------------------------------------------------------------------- */

/**
 * @brief       Data access callback function for all characteristics
 * @details     This function is called by the Bluetooth Low Energy abstraction
 *              whenever a "ReadReqInd" or "WriteReqInd" occurs in the
 *              specified attribute.
 *              The destination buffer is updated with the data in the source
 *              buffer to satisfy the data access request, and additional
 *              processing can occur based on the attribute for which the
 *              callback has occurred.
 *              The callback is linked to specified attributes as described in
 *              the attribute databases during construction
 *              (see app_cs_svc0_att_db and app_cs_svc1_att_db).
 * @param       uint8_t conidx
 *                  Connection index.
 *              uint16_t attidx
 *                  Attribute index in the user defined database.
 *              uint16_t handle
 *                  Attribute handle allocated in the Bluetooth stack.
 *              uint8_t *dest_buffer
 *                  Pointer to the destination data buffer. When this callback
 *                  is caused by a write operation, this might be a
 *                  characteristic buffer in the attribute database.
 *              const uint8_t *src_buffer
 *                  Pointer to the source data buffer. When this callback is
 *                  caused by a read operation, this might be a characteristic
 *                  buffer in the attribute database.
 *              uint16_t length
 *                  Length of data to be copied into the dest_buffer.
 *              uint16_t operation
 *                  The operation type that caused the callback. This value is
 *                  set to GATT_ReadReqInd for read operations and
 *                  GATTC_WriteReqInd for write operations.
 *              uint8_t hl_status
 *                  An error status code indicating any Bluetooth Low Energy
 *                  High Layer errors.
 *              uint8_t *cfm_msg_instr
 *                  An instruction to send or withhold a confirmation message.
 *                  This pointer is used as a return value that is updated by
 *                  the callback. A value of CFM_MSG_INSTR_TO_SEND or
 *                  CFM_MSG_INSTR_NOT_TO_SEND is used to send or withhold the
 *                  message, respectively.
 * @return      uint8_t
 *                  Returns ATT_ERR_NO_ERROR if hl_status shows no errors
 *                  (i.e. GAP_ERR_NO_ERROR), otherwise returns hl_status.
 * @note        When this callback is caused by a write operation, the
 *              dest_buffer is a characteristic buffer in the attribute
 *              database and the src_buffer is a Bluetooth Low Energy stack
 *              buffer. When this callback is caused by a read operation, the
 *              buffers are reversed.
 */
uint8_t App_BLE_CUSSReadWriteRequestCallback(uint8_t conidx, uint16_t attidx,
    uint16_t handle, uint8_t *dest_buffer, const uint8_t *src_buffer,
    uint16_t length, uint16_t operation, uint8_t hl_status,
    uint8_t *cfm_msg_instr);

/**
 * @brief       Data access callback function for the TX Long characteristic
 * @details     This function is called by the Bluetooth Low Energy abstraction
 *              whenever a "ReadReqInd" or "WriteReqInd" occurs in the TX Long
 *              attribute.
 *              The TX Long data buffer is updated or fetched, depending on the
 *              callback type, and the RX Long data buffer is updated with the
 *              inverted value of the TX Long buffer.
 *              The callback is linked to the TX Long attribute specification
 *              added to the attribute database (see app_cs_svc0_att_db).
 */
uint8_t App_BLE_CUSSTXLongCharCallback(uint8_t conidx, uint16_t attidx,
    uint16_t handle, uint8_t *dest_buffer, const uint8_t *src_buffer,
    uint16_t length, uint16_t operation, uint8_t hl_status,
    uint8_t *cfm_msg_instr);

/**
 * @brief       Data access callback function for the LED characteristic
 * @details     User callback data access function for the LED characteristic.
 *              This function is called by the Bluetooth Low Energy abstraction
 *              whenever a "ReadReqInd" or "WriteReqInd" occurs in the LED
 *              attribute.
 *              The LED data buffer is updated or fetched, depending on the
 *              callback type.
 *              The callback is linked to the LED attribute specification
 *              added to the attribute database (see app_cs_svc1_att_db).
 */
uint8_t App_BLE_CUSSLEDCharCallback(uint8_t conidx, uint16_t attidx,
    uint16_t handle, uint8_t *dest_buffer, const uint8_t *src_buffer,
    uint16_t length, uint16_t operation, uint8_t hl_status,
    uint8_t *cfm_msg_instr);

/**
 * @brief       Initialize Custom Service Server
 * @details     Initializes the data buffers to 0, starts notifications for the
 *              characteristics, and configures the event/task types with their
 *              associated callback functions.
 * @param       uint32_t trim_error
 *                  A code indicating if any trim errors occurred during
 *                  initialization.
 * @return      N/A
 */
void App_BLE_CUSSInit(uint32_t trim_error);

/**
 * @brief       Check and process the current button state.
 * @details     Gets called by the button handler so that the CUSS can check
 *              if the button's state has changed and perform any necessary
 *              processing as a result.
 * @param       uint8_t new_button_state
 *                  The current state of the button.
 * @return      N/A
 */
void App_BLE_CUSSProcessButton(uint8_t new_button_state);

/**
 * @brief       Add Custom Service 0 to the GATT attribute database
 * @details     A wrapper function to add the attributes of Custom Service 0
 *              to the Bluetooth stack.
 * @param       N/A
 * @return      N/A
 */
void App_BLE_CUSSAddToDatabaseCS0(void);

/**
 * @brief       Add Custom Service 1 to the GATT attribute database
 * @details     A wrapper function to add the attributes of Custom Service 1
 *              to the Bluetooth stack.
 * @param       N/A
 * @return      N/A
 */
void App_BLE_CUSSAddToDatabaseCS1(void);

/**
 * @brief       Callback handler for all events related to the custom services
 * @details     This callback function is executed whenever there is a
 *              custom service related event from the Bluetooth Low Energy
 *              stack (e.g. service added, notification timeout, state changes).
 *              See the App_BLE_CUSSInit() function for the full list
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
void App_BLE_CUSSMsgHandler(ke_msg_id_t const msg_id, void const *param,
    ke_task_id_t const dest_id, ke_task_id_t const src_id);

/* ----------------------------------------------------------------------------
 * Close the 'extern "C"' block
 * ------------------------------------------------------------------------- */
#ifdef __cplusplus
}
#endif /* ifdef __cplusplus */

#endif /* APP_BLE_CUSS_H */

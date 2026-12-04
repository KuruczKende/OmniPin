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
 * @file    app_ble_cuss.c
 * @brief   Source file for the application-specific Bluetooth Custom Service
 *          Server (CUSS) which includes two custom services (CS0 and CS1).
 *
 */

/* ----------------------------------------------------------------------------
 * Include Files
 * ------------------------------------------------------------------------- */

/* Device and library headers */
#include <ble_abstraction.h>
#include <hw.h>
#include <stdio.h>

/* Application headers */
#include "app_ble_cuss.h"
#include "app_ble_msg_handler.h"
#include "app_init.h"
#include "app_temperature_sensor.h"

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
 * @brief       Custom Service Server notification timeout global tracker
 * @details     This variable is used to track the desired time interval (in
 *              milliseconds) for sending notifications. It is used throughout
 *              the module to set kernel timers associated with the
 *              APP_CUSS_NTF_TIMEOUT event. This variable is also checked to see
 *              if the notifications are enabled (i.e. value is non-zero).
 */
static uint32_t notification_timeout_ms = 0;

/**
 * @brief       Notification count tracker
 * @details     This variable is used to track the number of times the device
 *              has sent out notifications, of the RX characteristic to its,
 *              peer devices. This value is transmitted to peer devices via
 *              the RX characteristic.
 */
static uint8_t rx_notification_count = 0;

/**
 * @brief       Button status tracker.
 * @details     This variable is used to track if the button is pressed or not.
 */
static uint8_t button_state = 0;

/**
 * @brief       Instances of the data structures for the custom services
 * @details     These data structures hold the data buffers which are used by
 *              custom service 0 and 1 to store the application data that is
 *              sent or received via Bluetooth Low Energy communication.
 */
static struct App_CS0Buffers_t app_cs0_data = {0};
static struct App_CS1Buffers_t app_cs1_data = {0};

/**
 * @brief       The attribute database for custom service 0
 * @details     An array of attribute descriptions (see the att_db_desc type
 *              definition in ble_gatt.h) that form the basis of the custom
 *              service. The first element is used for the UUID of the
 *              service itself, and from there each characteristic in the
 *              service has three dedicated elements:
 *                  - an attribute for its UUID,
 *                  - an attribute for its client characteristic configuration
 *                  - an attribute for its user description.
 *              The attributes are configured using the settings defined in
 *              the header file (e.g. UUIDs, permissions, data buffers, etc.).
 */
static const struct att_db_desc app_cs_svc0_att_db[] =
{
    /**** Service 0 ****/
    CS_SERVICE_UUID_128(CS0_SERVICE_IDX, CS_SVC_UUID),

    /**** From the Bluetooth transfer ****/
    /* Add IDs, permissions, data buffer, & callback to database */
    CS_CHAR_UUID_128(
        CS0_TX_VALUE_CHAR_IDX,                  /* Characteristic's ID (attidx_char) */
        CS0_TX_VALUE_VAL_IDX,                   /* Characteristic's Value ID (attidx_val) */
        CS_CHAR_TX_UUID,                        /* Characteristic's UUID */
        CS_TX_PERMISSIONS,                      /* Characteristic's Permissions */
        sizeof(app_cs0_data.from_air_buffer),   /* Characteristic's Data Length */
        app_cs0_data.from_air_buffer,           /* Pointer to Characteristic's Data */
        App_BLE_CUSSReadWriteRequestCallback    /* Pointer to Callback Function */
    ),
    /* Add Client Characteristic Configuration (CCC) descriptor to database */
    CS_CHAR_CCC(
        CS0_TX_VALUE_CCC_IDX,                   /* CCC's ID */
        app_cs0_data.from_air_cccd_value,       /* Pointer to CCC's Data */
        NULL                                    /* Pointer to CCC's Callback Function */
    ),
    /* Add Characteristic User Description descriptor to database */
    CS_CHAR_USER_DESC(
        CS0_TX_VALUE_USR_DSCP_IDX,              /* User Description's ID */
        sizeof(CS_CHAR_TX_NAME) - 1,            /* User Description's Length */
        CS_CHAR_TX_NAME,                        /* Pointer to Description String */
        NULL                                    /* Pointer to Callback Function */
    ),

    /**** To the Bluetooth transfer ****/
    CS_CHAR_UUID_128(
        CS0_RX_VALUE_CHAR_IDX,
        CS0_RX_VALUE_VAL_IDX,
        CS_CHAR_RX_UUID,
        CS_RX_PERMISSIONS,
        sizeof(app_cs0_data.to_air_buffer),
        app_cs0_data.to_air_buffer,
        NULL
    ),
    CS_CHAR_CCC(
        CS0_RX_VALUE_CCC_IDX,
        app_cs0_data.to_air_cccd_value,
        App_BLE_CUSSReadWriteRequestCallback
    ),
    CS_CHAR_USER_DESC(
        CS0_RX_VALUE_USR_DSCP_IDX,
        sizeof(CS_CHAR_RX_NAME) - 1,
        CS_CHAR_RX_NAME,
        NULL
    ),

    /**** From the Bluetooth long transfer ****/
    CS_CHAR_UUID_128(
        CS0_TX_LONG_VALUE_CHAR_IDX,
        CS0_TX_LONG_VALUE_VAL_IDX,
        CS_CHAR_LONG_TX_UUID,
        CS_TX_LONG_PERMISSIONS,
        sizeof(app_cs0_data.from_air_buffer_long),
        app_cs0_data.from_air_buffer_long,
        App_BLE_CUSSReadWriteRequestCallback
    ),
    CS_CHAR_CCC(
        CS0_TX_LONG_VALUE_CCC_IDX,
        app_cs0_data.to_air_cccd_value_long,
        NULL
    ),
    CS_CHAR_USER_DESC(
        CS0_TX_LONG_VALUE_USR_DSCP_IDX,
        sizeof(CS_CHAR_LONG_TX_NAME) - 1,
        CS_CHAR_LONG_TX_NAME,
        NULL
    ),

    /**** To the Bluetooth long transfer ****/
    CS_CHAR_UUID_128(
        CS0_RX_LONG_VALUE_CHAR_IDX,
        CS0_RX_LONG_VALUE_VAL_IDX,
        CS_CHAR_LONG_RX_UUID,
        CS_RX_LONG_PERMISSIONS,
        sizeof(app_cs0_data.to_air_buffer_long),
        app_cs0_data.to_air_buffer_long,
        NULL
    ),
    CS_CHAR_CCC(
        CS0_RX_LONG_VALUE_CCC_IDX,
        app_cs0_data.to_air_cccd_value_long,
        App_BLE_CUSSReadWriteRequestCallback
    ),
    CS_CHAR_USER_DESC(
        CS0_RX_LONG_VALUE_USR_DSCP_IDX,
        sizeof(CS_CHAR_LONG_RX_NAME) - 1,
        CS_CHAR_LONG_RX_NAME,
        NULL
    ),
};

/**
 * @brief       The attribute database for custom service 1
 * @details     An array of attribute descriptions (see the att_db_desc type
 *              definition in ble_gatt.h) that form the basis of the custom
 *              service. The first element is used for the UUID of the
 *              service itself, and from there each characteristic in the
 *              service has three dedicated elements:
 *                  - an attribute for its UUID,
 *                  - an attribute for its client characteristic configuration
 *                  - an attribute for its user description.
 *              The attributes are configured using the settings defined in
 *              the header file (e.g. UUIDs, permissions, data buffers, etc.).
 */
static const struct att_db_desc app_cs_svc1_att_db[] =
{
    /**** Service 1 ****/
    CS_SERVICE_UUID_128(CS1_SERVICE_IDX, CS_BLT_SVC_UUID),

    /**** To the Bluetooth Button transfer ****/
    CS_CHAR_UUID_128(
        CS1_BUTTON_VALUE_CHAR_IDX,
        CS1_BUTTON_VALUE_VAL_IDX,
        CS_CHAR_BUTTON_UUID,
        CS_BUTTON_PERMISSIONS,
        sizeof(app_cs1_data.button_to_air_buffer),
        app_cs1_data.button_to_air_buffer,
        NULL
    ),
    CS_CHAR_CCC(
        CS1_BUTTON_VALUE_CCC_IDX,
        app_cs1_data.button_to_air_cccd_value,
        App_BLE_CUSSReadWriteRequestCallback
    ),
    CS_CHAR_USER_DESC(
        CS1_BUTTON_VALUE_USR_DSCP_IDX,
        sizeof(CS_CHAR_BUTTON_NAME) - 1,
        CS_CHAR_BUTTON_NAME,
        NULL
    ),

    /**** From the Bluetooth LED Transfer ****/
    CS_CHAR_UUID_128(
        CS1_LED_VALUE_CHAR_IDX,
        CS1_LED_VALUE_VAL_IDX,
        CS_CHAR_LED_UUID,
        CS_LED_PERMISSIONS,
        sizeof(app_cs1_data.led_from_air_buffer),
        app_cs1_data.led_from_air_buffer,
        App_BLE_CUSSReadWriteRequestCallback
    ),
    CS_CHAR_CCC(
        CS1_LED_VALUE_CCC_IDX,
        app_cs1_data.led_from_air_cccd_value,
        NULL
    ),
    CS_CHAR_USER_DESC(
        CS1_LED_VALUE_USR_DSCP_IDX,
        sizeof(CS_CHAR_LED_NAME) - 1,
        CS_CHAR_LED_NAME,
        NULL
    ),

#if CUSS_ENABLE_TEMPERATURE_CHAR
    /**** To the Bluetooth Temperature transfer ****/
    CS_CHAR_UUID_128(
        CS1_TEMP_VALUE_CHAR_IDX,
        CS1_TEMP_VALUE_VAL_IDX,
        CS_CHAR_TEMP_UUID,
        CS_TEMP_PERMISSIONS,
        sizeof(app_cs1_data.temp_to_air_buffer),
        app_cs1_data.temp_to_air_buffer,
        NULL
    ),
    CS_CHAR_CCC(
        CS1_TEMP_VALUE_CCC_IDX,
        app_cs1_data.temp_to_air_cccd_value,
        App_BLE_CUSSReadWriteRequestCallback
    ),
    CS_CHAR_USER_DESC(
        CS1_TEMP_VALUE_USR_DSCP_IDX,
        sizeof(CS_CHAR_TEMP_NAME) - 1,
        CS_CHAR_TEMP_NAME,
        NULL
    ),
#endif /* if CUSS_ENABLE_TEMPERATURE_CHAR */
};

/* ----------------------------------------------------------------------------
 * Private Function Prototypes
 * ------------------------------------------------------------------------- */

/**
 * @brief       Print large data via swmLogInfo
 * @details     Reduces UART overhead by printing data 10 bytes at a time, with
 *              remaining byte(s) being printed in string format. This avoids
 *              using swmLogInfo for printing individual bytes.
 *              All data is printed in hexadecimal format.
 * @param       const uint8_t *buffer
 *                  Data to be printed.
 *              uint16_t length
 *                  Length of the data.
 * @return      N/A
 */
static void PrintLargeBuffer(const uint8_t *buffer, uint16_t length);

/**
 * @brief       Initialize the custom services to send periodic notifications
 * @details     Sets a kernel timer for each connected peer device to send out
 *              the next notifications for the custom service server.
 * @param       uint32_t timeout
 *                  The time, in milliseconds, to wait before considering the
 *                  notification to be timed out. If this is set to 0, periodic
 *                  notifications are disabled.
 * @return      N/A
 */
static void App_BLE_CUSSInitNotifications(uint32_t timeout);

/**
 * @brief       Send a notification of the RX value
 * @details     Performs the notification event processing for the RX value.
 *              Updates the RX data buffer with the notification count and
 *              notifies the specified peer device of the new value. Then
 *              increments the notification counter.
 * @param       N/A
 * @return      N/A
 */
static void App_BLE_CUSSSendRXNotification(void);

/**
 * @brief       Send a notification of the RX Long value
 * @details     Performs the notification event processing for the RX Long
 *              value. Checks if the RX Long characteristic is set to
 *              notifications or indications and sends the appropriate message
 *              to the specified peer device.
 * @param       N/A
 * @return      N/A
 */
static void App_BLE_CUSSSendRXLongNotification(void);

/**
 * @brief       Send a notification of the temperature
 * @details     Performs the notification event processing for the internal
 *              temperature. The temperature is measured and recorded in the
 *              respective data buffer and then the specified peer device is
 *              notified of the new value.
 * @param       N/A
 * @return      N/A
 */
static void App_BLE_CUSSSendTempNotification(void);

/**
 * @brief       Send a notification of the button state
 * @details     Performs the notification event processing for the button state
 *              updates. The button's data buffer is updated with the latest
 *              button state value and then the specified peer device is
 *              notified of the new value.
 * @param       N/A
 * @return      N/A
 */
static void App_BLE_CUSSSendButtonNotification(void);

/* ----------------------------------------------------------------------------
 * Private Function Definitions
 * ------------------------------------------------------------------------- */

static void PrintLargeBuffer(const uint8_t *buffer, uint16_t length)
{
    /* Calculate the number of 10-byte blocks and remainder bytes */
    unsigned int num_of_blocks = (length / 10);
    unsigned int rem_bytes = ((num_of_blocks) ? (length % 10) : length);

    /* Print the 10-byte blocks */
    for (int i = 0; i < num_of_blocks; i++)
    {
        swmLogInfo(
            "%02x %02x %02x %02x %02x %02x %02x %02x %02x %02x ", buffer[(i * 10)],
            buffer[(i * 10) + 1], buffer[(i * 10) + 2], buffer[(i * 10) + 3],
            buffer[(i * 10) + 4], buffer[(i * 10) + 5], buffer[(i * 10) + 6],
            buffer[(i * 10) + 7], buffer[(i * 10) + 8], buffer[(i * 10) + 9]
        );
    }

    /* Print remaining bytes */
    if (rem_bytes)
    {
        /* Initialize starting index */
        uint8_t index = 0;

        /* Initialize a buffer for constructing the string.
         * The buffer needs to be large enough to hold 3 characters per byte
         * (2 for the value and 1 space) plus a Null character at the end
         * (i.e. 9 * 3 + 1 = 28) */
        char temp_string[28] = {0};

        /* Add each byte to the buffer */
        for (int i = (num_of_blocks * 10); i < length; i++)
        {
            (void)sprintf(&temp_string[index], "%02x", buffer[i]);
            index += 2;
            temp_string[index] = 0x20;  /* Space character */
            index += 1;
        }

        /* Print out the final buffer */
        swmLogInfo("%s ", temp_string);
    }

    /* Print the End of Line characters */
    swmLogInfo("\r\n");
}

static void App_BLE_CUSSInitNotifications(uint32_t timeout_ms)
{
    /* Initialize the client characteristic configurations to start
     * notifications. This is done for attributes that are transmitted to the
     * client devices (e.g. RX values, button state, temperature). */
    for (uint8_t i = 0; i < APP_MAX_NB_CON; i++)
    {
        app_cs0_data.to_air_cccd_value[i] = ATT_CCC_START_NTF;          /* RX */
        app_cs0_data.to_air_cccd_value_long[i] = ATT_CCC_START_NTF;     /* RX Long */
        app_cs1_data.button_to_air_cccd_value[i] = ATT_CCC_START_NTF;   /* Button */
#if CUSS_ENABLE_TEMPERATURE_CHAR
        app_cs1_data.temp_to_air_cccd_value[i] = ATT_CCC_START_NTF;     /* Temperature Sensor */
#endif /* if CUSS_ENABLE_TEMPERATURE_CHAR */
    }

    /* Set the time interval to send out notifications */
    notification_timeout_ms = timeout_ms;
}

static void App_BLE_CUSSSendRXNotification(void)
{
    /* Update the RX data buffer to be transmitted to the client */
    memset(
        &app_cs0_data.to_air_buffer[0],
        rx_notification_count,
        CS_VALUE_MAX_LENGTH
    );

    for (uint8_t i = 0; i < APP_MAX_NB_CON; i++)
    {
        /* Check if the peer device is connected */
        if (GAPC_IsConnectionActive(i))
        {
            /* Check if the peer device should be notified or indicated */
            if (app_cs0_data.to_air_cccd_value[i] == ATT_CCC_START_IND)
            {
                /* Send notification to peer device */
                GATTC_SendEvtCmd(
                    i,
                    GATTC_INDICATE,
                    0,
                    GATTM_GetHandle(CUSS_SVC0, CS0_RX_VALUE_VAL_IDX),
                    CS_VALUE_MAX_LENGTH,
                    app_cs0_data.to_air_buffer
                );
            }
            else if (app_cs0_data.to_air_cccd_value[i] == ATT_CCC_START_NTF)
            {
                /* Send notification to peer device */
                GATTC_SendEvtCmd(
                    i,
                    GATTC_NOTIFY,
                    0,
                    GATTM_GetHandle(CUSS_SVC0, CS0_RX_VALUE_VAL_IDX),
                    CS_VALUE_MAX_LENGTH,
                    app_cs0_data.to_air_buffer
                );
                rx_notification_count++;
                swmLogInfo("__CUSS notifying peer device %d\r\n",i);
            }
        }
    }
}

static void App_BLE_CUSSSendRXLongNotification(void)
{
    /* Note: the data in the RX Long buffer is updated when the TX value is
     * received from the client device so there is no need to update it
     * again here */

    for (uint8_t i = 0; i < APP_MAX_NB_CON; i++)
    {
        /* Check if the peer device is connected */
        if (GAPC_IsConnectionActive(i))
        {
            /* Check if the peer device should be notified or indicated */
            if (app_cs0_data.to_air_cccd_value_long[i] == ATT_CCC_START_IND)
            {
                /* Send indication to peer device */
                GATTC_SendEvtCmd(
                    i,
                    GATTC_INDICATE,
                    0,
                    GATTM_GetHandle(CUSS_SVC0, CS0_RX_LONG_VALUE_VAL_IDX),
                    CS_LONG_VALUE_MAX_LENGTH,
                    app_cs0_data.to_air_buffer_long
                );
            }
            else if (app_cs0_data.to_air_cccd_value_long[i] == ATT_CCC_START_NTF)
            {
                /* Send notification to peer device */
                GATTC_SendEvtCmd(
                    i,
                    GATTC_NOTIFY,
                    0,
                    GATTM_GetHandle(CUSS_SVC0, CS0_RX_LONG_VALUE_VAL_IDX),
                    CS_LONG_VALUE_MAX_LENGTH,
                    app_cs0_data.to_air_buffer_long
                );
            }
        }
    }
}

static void App_BLE_CUSSSendTempNotification(void)
{
#if CUSS_ENABLE_TEMPERATURE_CHAR
    /* Measure the temperature */
    uint32_t encoded_temp = App_TempSensor_Measure();

    /* Update the temperature data buffer with the new measurement */
    app_cs1_data.temp_to_air_buffer[0] = (uint8_t)((encoded_temp & 0x000000FF) >> 0);
    app_cs1_data.temp_to_air_buffer[1] = (uint8_t)((encoded_temp & 0x0000FF00) >> 8);
    app_cs1_data.temp_to_air_buffer[2] = (uint8_t)((encoded_temp & 0x00FF0000) >> 16);
    app_cs1_data.temp_to_air_buffer[3] = (uint8_t)((encoded_temp & 0xFF000000) >> 24);

    for (uint8_t i = 0; i < APP_MAX_NB_CON; i++)
    {
        /* Check if the peer device is connected */
        if (GAPC_IsConnectionActive(i))
        {
            /* Check if the peer device should be notified or indicated */
            if (app_cs1_data.temp_to_air_cccd_value[i] == ATT_CCC_START_IND)
            {
                /* Send notification to peer device */
                GATTC_SendEvtCmd(
                    i,
                    GATTC_INDICATE,
                    0,
                    GATTM_GetHandle(CUSS_SVC1, CS1_TEMP_VALUE_VAL_IDX),
                    CS_TEMPERATURE_MAX_LENGTH,
                    app_cs1_data.temp_to_air_buffer
                );
            }
            else if (app_cs1_data.temp_to_air_cccd_value[i] == ATT_CCC_START_NTF)
            {
                /* Send notification to peer device */
                GATTC_SendEvtCmd(
                    i,
                    GATTC_NOTIFY,
                    0,
                    GATTM_GetHandle(CUSS_SVC1, CS1_TEMP_VALUE_VAL_IDX),
                    CS_TEMPERATURE_MAX_LENGTH,
                    app_cs1_data.temp_to_air_buffer
                );
            }
        }
    }
#endif /* if CUSS_ENABLE_TEMPERATURE_CHAR */
}

static void App_BLE_CUSSSendButtonNotification(void)
{
    /* Update the button's data buffer */
    memset(
        &app_cs1_data.button_to_air_buffer[0],
        button_state,
        CS_BUTTON_MAX_LENGTH
    );

    for (uint8_t i = 0; i < APP_MAX_NB_CON; i++)
    {
        /* Check if the peer device is connected */
        if (GAPC_IsConnectionActive(i))
        {
            /* Check if the peer device should be notified or indicated */
            if (app_cs1_data.button_to_air_cccd_value[i] == ATT_CCC_START_IND)
            {
                /* Send notification to peer device */
                GATTC_SendEvtCmd(
                    i,
                    GATTC_INDICATE,
                    0,
                    GATTM_GetHandle(CUSS_SVC1, CS1_BUTTON_VALUE_VAL_IDX),
                    CS_BUTTON_MAX_LENGTH,
                    app_cs1_data.button_to_air_buffer
                );
            }
            else if (app_cs1_data.button_to_air_cccd_value[i] == ATT_CCC_START_NTF)
            {
                /* Send notification to peer device */
                GATTC_SendEvtCmd(
                    i,
                    GATTC_NOTIFY,
                    0,
                    GATTM_GetHandle(CUSS_SVC1, CS1_BUTTON_VALUE_VAL_IDX),
                    CS_BUTTON_MAX_LENGTH,
                    app_cs1_data.button_to_air_buffer
                );
            }
        }
    }
}

/* ----------------------------------------------------------------------------
 * Public Function Definitions
 * ------------------------------------------------------------------------- */

uint8_t App_BLE_CUSSReadWriteRequestCallback(uint8_t conidx, uint16_t attidx,
    uint16_t handle, uint8_t *dest_buffer, const uint8_t *src_buffer,
    uint16_t length, uint16_t operation, uint8_t hl_status,
    uint8_t *cfm_msg_instr)
{
    /* Initialize a variable to hold the return value */
    uint8_t status = hl_status;

    /* Instruct the abstraction layer to send a confirmation message */
    *cfm_msg_instr = CFM_MSG_INSTR_TO_SEND;

    /* Check that there are no high-layer errors */
    if (hl_status == GAP_ERR_NO_ERROR)
    {
        /* Process the attribute that this read/write callback relates to */
        switch (attidx)
        {
            /* Read or write request to TX characteristic */
            case CS0_TX_VALUE_VAL_IDX:
            {
                /* Copy the data into the destination buffer */
                memcpy(dest_buffer, src_buffer, length);

                /* Log the received data */
                swmLogInfo("TX R/W Callback (%d):(%d) ", conidx, length);
                PrintLargeBuffer(dest_buffer, length);
                break;
            }

            /* Read or write request to TX Long characteristic */
            case CS0_TX_LONG_VALUE_VAL_IDX:
            {
                /* Copy the data into the destination buffer */
                memcpy(dest_buffer, src_buffer, length);

                /* Log the received data */
                swmLogInfo("TX Long R/W Callback (%d):(%d) ", conidx, length);
                PrintLargeBuffer(dest_buffer, length);

                /* Update the RX Long characteristic with the inverted version
                 * of the TX Long characteristic just received from the client
                 * device */
                if (operation == GATTC_WRITE_REQ_IND)
                {
                    for (uint8_t i = 0; i < CS_LONG_VALUE_MAX_LENGTH; i++)
                    {
                        app_cs0_data.to_air_buffer_long[i] = 0xFF ^ app_cs0_data.from_air_buffer_long[i];
                    }
                }

                /* Log the inverted data (i.e. the RX buffer) */
                PrintLargeBuffer(app_cs0_data.to_air_buffer_long, length);
                break;
            }

            /* Read or write request to LED characteristic */
            case CS1_LED_VALUE_VAL_IDX:
            {
                /* Copy the data into the destination buffer */
                memcpy(dest_buffer, src_buffer, length);

                /* Update the state of the LED */
                if (app_cs1_data.led_from_air_buffer[0] == 0)
                {
                    Sys_GPIO_Set_High(USER_LED_GPIO);  /* Turn LED off */
                    swmLogInfo("LED R/W Callback: Received LED OFF\r\n");
                }
                else if (app_cs1_data.led_from_air_buffer[0] == 1)
                {
                    Sys_GPIO_Set_Low(USER_LED_GPIO);   /* Turn LED on */
                    swmLogInfo("LED R/W Callback: Received LED ON\r\n");
                }
                break;
            }

            case CS0_RX_VALUE_CCC_IDX:
            {
            	/* Copy the data into the destination buffer
                 * CCCD variables are of type uint16_t */
                if (operation == GATTC_WRITE_REQ_IND)
                {
                    app_cs0_data.to_air_cccd_value[conidx] = *src_buffer;
                }
                break;
            }

            case CS0_RX_LONG_VALUE_CCC_IDX:
            {
				/* Copy the data into the destination buffer
                 * CCCD variables are of type uint16_t */
                if (operation == GATTC_WRITE_REQ_IND)
                {
                    app_cs0_data.to_air_cccd_value_long[conidx] = *src_buffer;
                }
                break;
            }

            case CS1_TEMP_VALUE_CCC_IDX:
            {
				/* Copy the data into the destination buffer
                 * CCCD variables are of type uint16_t */
                if (operation == GATTC_WRITE_REQ_IND)
                {
                    app_cs1_data.temp_to_air_cccd_value[conidx] = *src_buffer;
                }
				break;
            }

            case CS1_BUTTON_VALUE_CCC_IDX:
            {
				/* Copy the data into the destination buffer
                 * CCCD variables are of type uint16_t */
                if (operation == GATTC_WRITE_REQ_IND)
                {
                    app_cs1_data.button_to_air_cccd_value[conidx] = *src_buffer;
                }
				break;
            }
        }

        /* Update the return status */
        status = ATT_ERR_NO_ERROR;
    }
    else
    {
        /* Log the error code */
        swmLogInfo(
            "R/W Request Callback (%d); attribute (%d); operation (%d); error (%d)\r\n",
            conidx, attidx, operation, hl_status
        );
    }

    return status;
}

void App_BLE_CUSSInit(uint32_t trim_error)
{
    /* Clear the data buffers */
    memset(&app_cs0_data, '\0', sizeof(struct App_CS0Buffers_t));   /* Custom Service 0 */
    memset(&app_cs1_data, '\0', sizeof(struct App_CS1Buffers_t));   /* Custom Service 1 */

    /* Set the RX Long buffer to the inverted value of the TX Long buffer */
    for (uint8_t i = 0; i < CS_LONG_VALUE_MAX_LENGTH; i++)
    {
        app_cs0_data.to_air_buffer_long[i] = 0xFF ^ app_cs0_data.from_air_buffer_long[i];
    }

#if CUSS_ENABLE_TEMPERATURE_CHAR
    /* Initialize the temperature sensor */
    App_TempSensor_Init(trim_error);
#endif /* CUSS_ENABLE_TEMPERATURE_CHAR */

    /* Configure the callback function for specific task types */
    MsgHandler_Add(GATTM_ADD_SVC_RSP, App_BLE_CUSSMsgHandler);              /* Service added event */
    MsgHandler_Add(APP_CUSS_NTF_TIMEOUT, App_BLE_CUSSMsgHandler);           /* Send notifications event */
    MsgHandler_Add(APP_CUSS_BUTTON_NTF, App_BLE_CUSSMsgHandler);            /* Button press event */

    /* Configure the timer to periodically notify connected peers of the
     * current custom service values */
    App_BLE_CUSSInitNotifications(
        TIMER_SETTING_S(CUSS_NOTIFICATION_INTERVAL_S)
    );
}

void App_BLE_CUSSProcessButton(uint8_t new_button_state)
{
    /* Check if the button state has changed */
    if (new_button_state != button_state)
    {
        /* Update the button state tracker */
        button_state = new_button_state;

        /* Send a notification to each connected device */
        for (unsigned int i = 0; i < APP_MAX_NB_CON; i++)
        {
            if (GAPC_IsConnectionActive(i))
            {
                ke_msg_send_basic(
                    APP_CUSS_BUTTON_NTF,
                    KE_BUILD_ID(TASK_APP, i),
                    KE_BUILD_ID(TASK_APP, i)
                );
            }
        }
    }
}

void App_BLE_CUSSAddToDatabaseCS0(void)
{
    GATTM_AddAttributeDatabase(app_cs_svc0_att_db, CS0_ATT_DB_SIZE);
}

void App_BLE_CUSSAddToDatabaseCS1(void)
{
    GATTM_AddAttributeDatabase(app_cs_svc1_att_db, CS1_ATT_DB_SIZE);
}

void App_BLE_CUSSMsgHandler(ke_msg_id_t const msg_id, void const *param,
    ke_task_id_t const dest_id, ke_task_id_t const src_id)
{
    /* Process the event that triggered the handler */
    switch (msg_id)
    {
        /* Event: a service has been added to the database, start notifications */
        case GATTM_ADD_SVC_RSP:
        {
            const struct gattm_add_svc_rsp *p = param;

            if (p->status == ATT_ERR_NO_ERROR && notification_timeout_ms)
            {
                ke_timer_set(APP_CUSS_NTF_TIMEOUT, TASK_APP, notification_timeout_ms);
            }

            break;
        }

        /* Event: notification timer has expired, send out new notifications */
        case APP_CUSS_NTF_TIMEOUT:
        {

            /* Update the RX data buffer and notify peer devices */
            App_BLE_CUSSSendRXNotification();

            /* Update the RX Long data buffer and notify peer devices */
            App_BLE_CUSSSendRXLongNotification();

            /* Update the Temperature data buffer and notify peer devices */
            App_BLE_CUSSSendTempNotification();

            /* Restart the notification timer if still enabled */
            if (notification_timeout_ms)
            {
                ke_timer_set(APP_CUSS_NTF_TIMEOUT, TASK_APP, notification_timeout_ms);
            }

            break;
        }

        /* Event: the button state has changed, notify peers of the change */
        case APP_CUSS_BUTTON_NTF:
        {
            /* Update the button's data buffer and notify peer devices */
            App_BLE_CUSSSendButtonNotification();

            break;
        }
    }
}

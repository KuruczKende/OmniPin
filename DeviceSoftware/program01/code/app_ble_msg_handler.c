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
 * @file    app_ble_msg_handler.c
 * @brief   Source file for the application's message handlers.
 *
 */

/* ----------------------------------------------------------------------------
 * Include Files
 * ------------------------------------------------------------------------- */

/* Device and library headers */
#include <ble_abstraction.h>
#include <ble_protocol_support.h>

/* Application headers */
#include "app_ble_init.h"
#include "app_ble_msg_handler.h"
#include "app_init.h"
#include "ble_protocol_config.h"
#include "app_ble_bass.h"
#include "app_ble_cuss.h"

/* ----------------------------------------------------------------------------
 * Private Symbolic Constants
 * ------------------------------------------------------------------------- */

/**
 * @brief       Number of available services
 * @details     Defines the number of available services for the service
 *              initialization queue. Any disabled services will not be 
 *              initialized.
 */
#define APP_NUM_AVAILABLE_SVC           (4)

/* ----------------------------------------------------------------------------
 * Private Macros
 * ------------------------------------------------------------------------- */


/* ----------------------------------------------------------------------------
 * Private Type Definitions
 * ------------------------------------------------------------------------- */

/**
 * @brief       Define a generic function pointer type
 * @details     This function pointer, with void parameters and return type,
 *              is used to construct a queue of functions that will be called
 *              to initialize all of the enabled BLE profiles and services.
 */
typedef void (*generic_func_pointer)(void);

/* ----------------------------------------------------------------------------
 * Global Variables
 * ------------------------------------------------------------------------- */

/**
 * @brief       Service/profile initialization queue
 * @details     This array and index define a queue of functions that need
 *              to be called to initialize all of the enabled BLE profiles and
 *              services for this application.
 *              The queue is processed by the App_BLE_AddNextService function.
 */
static uint8_t next_service_init_index = 0;
static generic_func_pointer service_init_queue[APP_NUM_AVAILABLE_SVC] = {0};

/**
 * @brief       Advertising and response data buffers
 * @details     These data buffers, and their associated length trackers, are
 *              used to store the advertising data and the scan response data
 *              that the application uses.
 */
uint8_t app_adv_data_len = 0;
uint8_t app_scan_rsp_data_len = 0;
#if APP_EXTENDED_ADV_ENABLE
uint8_t app_adv_data[EXT_ADV_DATA_MAX_LEN] = {0};
uint8_t app_scan_rsp_data[EXT_ADV_DATA_MAX_LEN] = {0};
#else /* if APP_EXTENDED_ADV_ENABLE */
uint8_t app_adv_data[ADV_DATA_LEN] = {0};
uint8_t app_scan_rsp_data[ADV_DATA_LEN] = {0};
#endif /* if APP_EXTENDED_ADV_ENABLE */

#if APP_NUM_CUST_SVC
/**
 * @brief       Discovered services tracker
 * @details     This array is used to track the number of services discovered
 *              for each connected peer device.
 */
uint16_t app_disc_svc_count[APP_MAX_NB_CON] = {0};

/**
 * @brief       Custom service database array
 * @details     This database array is used to store the descriptor of each
 *              service of the application.
 */
cust_svc_desc app_cust_svc_db[APP_NUM_CUST_SVC] = {0};
#endif /* if APP_NUM_CUST_SVC */

/**
 * @brief       Advertising activity tracker
 */
GAPM_ActivityStatus_t adv_activity_status = {0};

/**
 * @brief       Application BLE general configuration
 */
struct gapm_set_dev_config_cmd dev_config_cmd =
{
    .operation = GAPM_SET_DEV_CONFIG,
    .role = GAP_ROLE_ALL,
    .renew_dur = APP_BD_RENEW_DUR_S,
    .addr.addr = APP_BLE_PRIVATE_ADDR,
    .irk.key = APP_IRK,
#if SECURE_CONNECTION
    .pairing_mode = (GAPM_PAIRING_SEC_CON | GAPM_PAIRING_LEGACY),
#else /* if SECURE_CONNECTION */
    .pairing_mode = GAPM_PAIRING_LEGACY,
#endif /* if SECURE_CONNECTION */
    .privacy_cfg = (GAPM_PRIVACY_TYPE | GAPM_ADDRESS_TYPE),
    .gap_start_hdl = GAPM_DEFAULT_GAP_START_HDL,
    .gatt_start_hdl = GAPM_DEFAULT_GATT_START_HDL,
    .att_cfg = GAPM_DEFAULT_ATT_CFG,
    .sugg_max_tx_octets = GAPM_DEFAULT_TX_OCT_MAX,
    .sugg_max_tx_time = GAPM_DEFAULT_TX_TIME_MAX,
    .max_mtu = GAPM_DEFAULT_MTU_MAX,
    .max_mps = GAPM_DEFAULT_MPS_MAX,
    .max_nb_lecb = GAPM_DEFAULT_MAX_NB_LECB,
    .audio_cfg = GAPM_DEFAULT_AUDIO_CFG,
    .tx_pref_phy = GAP_PHY_ANY,
    .rx_pref_phy = GAP_PHY_ANY
};

/**
 * @brief       Application BLE advertising configuration
 */
struct gapm_adv_create_param advertising_parameters =
{
    .type = APP_ADV_TYPE,
    .disc_mode = APP_ADV_DISCOVERY_MODE,
    .prop = APP_ADV_PROPERTIES,
    .filter_pol = ADV_ALLOW_SCAN_ANY_CON_ANY,
    .max_tx_pwr = RF_TX_POWER_LEVEL_DBM,
    .prim_cfg = {
        .adv_intv_min = APP_ADV_INT_MIN,
        .adv_intv_max = APP_ADV_INT_MAX,
        .chnl_map = APP_ADV_CHMAP,
        .phy = GAPM_PHY_TYPE_LE_1M,
    },
#if APP_EXTENDED_ADV_ENABLE
    .second_cfg = {
        .phy = GAPM_PHY_TYPE_LE_1M,
        .max_skip = 0,
        .adv_sid = 0,
    },
#endif /* if APP_EXTENDED_ADV_ENABLE */
};

/**
 * @brief       Application BLE connection configuration
 */
union gapc_bond_cfm_data pairing_rsp =
{
    .pairing_feat =
    {
        .iocap = GAP_IO_CAP_NO_INPUT_NO_OUTPUT,
        .oob = GAP_OOB_AUTH_DATA_NOT_PRESENT,
        .key_size = KEY_LEN,
        .ikey_dist = (GAP_KDIST_IDKEY | GAP_KDIST_SIGNKEY),
        .rkey_dist = (GAP_KDIST_ENCKEY | GAP_KDIST_IDKEY | GAP_KDIST_SIGNKEY),
        .auth = GAP_AUTH_REQ_SEC_CON_BOND,
        .sec_req = GAP_SEC1_NOAUTH_PAIR_ENC,
    }
};

/**
 * @brief       Define a data buffer to store the the device name
 */
struct App_DeviceNameBuffer_t
{
    uint16_t length;                       /**< name length */
    uint8_t value[APP_DEVICE_NAME_LEN];    /**< name value */
};

/**
 * @brief       An instance of the device name data buffer
 */
const struct App_DeviceNameBuffer_t device_info_name =
{
    .length = APP_DEVICE_NAME_LEN,
    .value  = APP_DEVICE_NAME
};

/**
 * @brief       Application BLE appearance
 */
const union gapc_dev_info_val device_info_appearance =
{
    .appearance = APP_DEVICE_APPEARANCE
};

/**
 * @brief       Application peripheral-perferred configuration
 */
const union gapc_dev_info_val device_info_slave_parameters =
{
    .slv_pref_params = {
        APP_PREF_SLV_MIN_CON_INTERVAL,
        APP_PREF_SLV_MAX_CON_INTERVAL,
        APP_PREF_SLV_LATENCY,
        APP_PREF_SLV_SUP_TIMEOUT
    }
};

/**
 * @brief       Application BLE response info for peer devices
 */
const union gapc_dev_info_val* device_info[] =
{
    [GAPC_DEV_NAME] = (const union gapc_dev_info_val*) &device_info_name,
    [GAPC_DEV_APPEARANCE] = &device_info_appearance,
    [GAPC_DEV_SLV_PREF_PARAMS] = &device_info_slave_parameters
};

/* ----------------------------------------------------------------------------
 * Private Function Prototypes
 * ------------------------------------------------------------------------- */

/**
 * @brief       Send connection confirmation
 * @details     Prepare and sends a GAPC connection confirmation in response to
 *              a connection request.
 * @param       uint8_t conidx
 *                  The connection identifier.
 * @return      N/A
 */
static void App_BLE_SendConnectionCfm(uint8_t conidx);

/**
 * @brief       Initialize service queue
 * @details     Fills the service initialization queue array with the enabled 
 *              services.
 * @param       N/A
 * @return      N/A
 */
static void App_BLE_ServiceInitQueue(void);

/**
 * @brief       Process the next item in the service initialization queue
 * @details     Calls the next function in the service_init_queue which will
 *              add the next BLE profile or service to the application.
 * @param       void const *param
 *                  The message parameter.
 * @return      N/A
 */
static void App_BLE_AddNextService(void);

/* ----------------------------------------------------------------------------
 * Private Function Definitions
 * ------------------------------------------------------------------------- */

static void App_BLE_SendConnectionCfm(uint8_t conidx)
{
    struct gapc_connection_cfm cfm = {0};

    if (GAPC_IsBonded(conidx))
    {
        cfm.ltk_present = true;
        memcpy(&cfm.rcsrk.key, GAPC_GetBondInfo(conidx)->csrk, KEY_LEN);
        cfm.lsign_counter = 0xFFFFFFFF;
        cfm.rsign_counter = 0;
        cfm.pairing_lvl = GAPC_GetBondInfo(conidx)->pairing_lvl;
    }
    swmLogInfo("  connectionCfm->ltk_present = %d\r\n", cfm.ltk_present);
    swmLogInfo("  connectionCfm->pairing_lvl = %d\r\n", cfm.pairing_lvl);

    /* Send connection confirmation */
    GAPC_ConnectionCfm(conidx, &cfm); /* STEP 19 (b) */

#if APP_PHY_UPDATE_REQUEST_ENABLED
    GAPC_SetPhyCmd(
        conidx,
        APP_PREFERRED_PHY_RX,
        APP_PREFERRED_PHY_TX,
        APP_PREFERRED_CODED_PHY_RATE
    );
#endif /* if APP_PHY_UPDATE_REQUEST_ENABLED */

    /* Get Task IDs for each added profile/s */
    uint16_t added_profile_task_id[APP_MAX_NB_PROFILES];
    memcpy(added_profile_task_id, GAP_GetProfileAddedTaskId(), APP_MAX_NB_PROFILES);

    /* Enable standard profile services using task IDs */
    for (uint8_t i = 0; i < APP_MAX_NB_PROFILES; i++)
    {
        if (added_profile_task_id[i] == TASK_ID_BASS)
        {
            /* Enable BASS */
            BASS_EnableReq(conidx);
            swmLogInfo("  Enabling BASS...\n");
            break;
        }
    }

#ifdef MTU_EXCHANGE
    /* Start MTU exchange */
    GATTC_MtuExchange(conidx);
#endif /* ifdef MTU_EXCHANGE */
}

static void App_BLE_ServiceInitQueue(void)
{
    uint8_t service_init_index = 0;
    #if APP_BLE_BASS_ENABLE
        service_init_queue[service_init_index] = (generic_func_pointer)BASS_ProfileTaskAddCmd; /* STEP 5 */
        service_init_index++;
    #endif /* APP_BLE_BASS_ENABLE */

    #if APP_BLE_DISS_ENABLE
        service_init_queue[service_init_index] = (generic_func_pointer)DISS_ProfileTaskAddCmd; /* STEP 7 */
        service_init_index++;
    #endif /* APP_BLE_DISS_ENABLE */

    #if APP_BLE_CUSS_ENABLE
        service_init_queue[service_init_index] = (generic_func_pointer)App_BLE_CUSSAddToDatabaseCS0; /* STEP 9 */
        service_init_index++;
        service_init_queue[service_init_index] = (generic_func_pointer)App_BLE_CUSSAddToDatabaseCS1; /* STEP 11 */
        service_init_index++;
    #endif /* APP_BLE_CUSS_ENABLE */
}

static void App_BLE_AddNextService(void)
{
    static bool is_initialized = false;

    if (!is_initialized)
    {
        App_BLE_ServiceInitQueue();
        is_initialized = true;
    }

    /* Check if the queue index is valid */
    if (next_service_init_index < (APP_NUM_STD_PRF + APP_NUM_CUST_SVC))
    {
        /* Call the next function in the service/profile initialization queue.
         * The function will request the stack to add the profile or service and
         * upon completion the stack will send back a GAPM_PROFILE_ADDED_IND or
         * GATTM_ADD_SVC_RSP event. */
        service_init_queue[next_service_init_index]();
        swmLogInfo("    Adding next BLE profile or service...\r\n");

        /* Increment the index so the next service/profile will be initialized
         * the next time this function is called. */
        next_service_init_index++;
    }
}

/* ----------------------------------------------------------------------------
 * Public Function Definitions
 * ------------------------------------------------------------------------- */

void App_BLE_ConfigHandler(ke_msg_id_t const msg_id, void const *param,
    ke_task_id_t const dest_id, ke_task_id_t const src_id)
{
    switch (msg_id)
    {
        /* Event: a general "Command Complete" event
         * Next Action: configure the device or add the first profile/service */
        case GAPM_CMP_EVT:
        {
            const struct gapm_cmp_evt *p = param;

            if (p->operation == GAPM_RESET) /* STEP 2 */
            {
                swmLogInfo("__GAPM_RESET completed. Setting BLE device configuration...\r\n");

                /* Check privacy_cfg bit 0 to identify address type, public if not set */
                if (dev_config_cmd.privacy_cfg & GAPM_CFG_ADDR_PRIVATE)
                {
                    swmLogInfo("    dev_config_cmd address to set static private random\r\n");
                }
                else
                {
                    /* Read Device BLE Public Address */
                    uint8_t ble_dev_addr_len = GAP_BD_ADDR_LEN;
                    uint8_t ble_dev_addr_buf[GAP_BD_ADDR_LEN] = {0};

                    /* Make sure proper BLE public address has been read and
                     * saved into ble_public_addr using
                     * Device_BLE_Public_Address_Read() before calling
                     * Device_BLE_Param_Get() */
                    Device_BLE_Param_Get(
                        PARAM_ID_BD_ADDRESS,
                        &ble_dev_addr_len,
                        ble_dev_addr_buf
                     );

                    swmLogInfo("    Device BLE public address read: ");
                    for (int i = 0; i < GAP_BD_ADDR_LEN; i++)
                    {
                        swmLogInfo("0x%02x ", ble_dev_addr_buf[i]);
                    }
                    swmLogInfo("\r\n");

                    swmLogInfo("    dev_config_cmd address set to public\r\n");
                    memcpy(dev_config_cmd.addr.addr, ble_dev_addr_buf, GAP_BD_ADDR_LEN);
                }

                /* Send a device configuration request to the BLE stack.
                 * The stack sends back a GAPM_CMP_EVT / GAPM_SET_DEV_CONFIG
                 * upon completion. */
                GAPM_SetDevConfigCmd(&dev_config_cmd); /* STEP 3 */

#if APP_NUM_CUST_SVC
                /* Set discSvcCount, custom service database and maximum number
                 * of custom services in GATT environment at GAPM_RESET */
                GATT_SetEnvData(app_disc_svc_count, app_cust_svc_db, APP_NUM_CUST_SVC);
#endif /* if APP_NUM_CUST_SVC */

                /* Reset the queue used to initialize the profiles and
                 * services. This will allow for re-initialization. */
                next_service_init_index = 0;
            }
            else if (p->operation == GAPM_SET_DEV_CONFIG && p->status == GAP_ERR_NO_ERROR) /* STEP 4 */
            {
                swmLogInfo("__GAPM_SET_DEV_CONFIG completed.\r\n");

                if (GAPM_GetProfileAddedCount() < APP_NUM_STD_PRF
                    || GATTM_GetServiceAddedCount() < APP_NUM_CUST_SVC)
                {
                    /* Add first BLE profile or service */
                    App_BLE_AddNextService(); /* STEP 5 */
                }
                else
                {
                    /* Request the stack to create an advertising activity.
                     * The stack sends back a GAPM_ACTIVITY_CREATED_IND. See
                     * ActivityHandler for next steps. */
                    swmLogInfo("    Creating Advertising activity...\r\n");
                    GAPM_ActivityCreateAdvCmd(
                        &adv_activity_status,
                        GAPM_OWN_ADDR_TYPE,
                        &advertising_parameters
                    );
                }
            }
            break;
        }

        /* Event: a profile has been added
         * Next Action: add next profile/service or start advertising activity */
        case GAPM_PROFILE_ADDED_IND: /* STEP 6 & STEP 8 */
        {
            swmLogInfo(
                "__GAPM_PROFILE_ADDED_IND - profile added count=%d\r\n",
                GAPM_GetProfileAddedCount()
            );

            const struct gapm_profile_added_ind *p = param;

            /* Check if the add profile is the BASS */
            if (p->prf_task_id == TASK_ID_BASS)
            {
                /* Start the timer for reading VBAT from the LSAD */
                ke_timer_set(
                    APP_BASS_LEVEL_READ_TIMEOUT,
                    TASK_APP,
                    TIMER_SETTING_MS(LSAD_READ_INTERVAL_MS)
                );
            }

            if (GAPM_GetProfileAddedCount() < APP_NUM_STD_PRF
                || GATTM_GetServiceAddedCount() < APP_NUM_CUST_SVC)
            {
                /* Add next profile/service */
                App_BLE_AddNextService(); /* STEP 7 & STEP 9 */
            }
            else
            {
                /* Request the stack to create an advertising activity.
                 * The stack sends back a GAPM_ACTIVITY_CREATED_IND. See
                 * ActivityHandler for next steps. */
                swmLogInfo("    Creating Advertising activity...\r\n");
                GAPM_ActivityCreateAdvCmd(
                    &adv_activity_status,
                    GAPM_OWN_ADDR_TYPE,
                    &advertising_parameters
                );
            }
            break;
        }

        /* Event: a service has been added
         * Next Action: add next profile/service or start advertising activity */
        case GATTM_ADD_SVC_RSP: /* STEP 10 & STEP 12 */
        {
            swmLogInfo(
                "__GATTM_ADD_SVC_RSP - custom service added count=%d\r\n",
                GATTM_GetServiceAddedCount()
            );

            if (GAPM_GetProfileAddedCount() < APP_NUM_STD_PRF
                || GATTM_GetServiceAddedCount() < APP_NUM_CUST_SVC)
            {
                /* Add next profile/service */
                App_BLE_AddNextService(); /* STEP 11 */
            }
            else
            {
                /* STEP 13 */
                /* Request the stack to create an advertising activity.
                 * The stack sends back a GAPM_ACTIVITY_CREATED_IND. See
                 * ActivityHandler for next steps. */
                swmLogInfo("    Creating Advertising activity...\r\n");
                GAPM_ActivityCreateAdvCmd(
                    &adv_activity_status,
                    GAPM_OWN_ADDR_TYPE,
                    &advertising_parameters
                );
#if BUTTON_SECURE_ATTRIBUTE
                uint8_t result = attm_att_update_perm(
                    GATTM_GetHandle(CUSS_SVC1, CS1_BUTTON_VALUE_VAL_IDX),
                    PERM_MASK_NP, PERM_RIGHT_UNAUTH
                );
                if (result != ATT_ERR_NO_ERROR)
                {
                    if (result == ATT_ERR_INVALID_HANDLE)
                    {
                        swmLogInfo("ERROR: Failed to update attribute permissions, handle doesn't exist in database...\r\n");
                    }
                    else if (result == ATT_ERR_REQUEST_NOT_SUPPORTED)
                    {
                        swmLogInfo("ERROR: Failed to update attribute permissions, attribute permission is fixed...\r\n");
                    }
                }
#endif
            }
            break;
        }
    }
}

void App_BLE_ActivityHandler(ke_msg_id_t const msg_id, void const *param,
    ke_task_id_t const dest_id, ke_task_id_t const src_id)
{
    switch (msg_id)
    {
        case GAPM_CMP_EVT:
        {
            const struct gapm_cmp_evt *p = param;
            if (p->operation == GAPM_SET_ADV_DATA) /* STEP 16 */
            {
                swmLogInfo(
                    "__GAPM_SET_ADV_DATA status = %d. Start advertising activity...\r\n",
                    p->status
                );
                GAPM_AdvActivityStart(adv_activity_status.actv_idx, 0, 0); /* STEP 17 */

                /* Start LED blinking */
                ke_timer_set(BLE_STATES_TIMEOUT, TASK_APP, TIMER_SETTING_S(2));

                /* From now on, this device is advertising. Any peer device can
                 * connect, discover services, pair/bond/encrypt, etc.
                 * When a peer device tries to connect, the stack sends back to the
                 * application a GAPC_CONNECTION_REQ_IND. See ConnectionHandler
                 * for more details. */
            }
            break;
        }

        case GAPM_ACTIVITY_CREATED_IND: /* STEP 14 */
        {
            swmLogInfo(
                "__GAPM_ACTIVITY_CREATED_IND actv_idx = %d. Setting adv and scan data...\r\n",
                adv_activity_status.actv_idx
            );

            /* STEP 15 */
            /* Request the stack to set the advertising and scan response data.
             * The stack sends back a GAPM_CMP_EVT: operation = GAPM_SET_ADV_DATA. */
#if !APP_EXTENDED_ADV_ENABLE
            GAPM_SetAdvDataCmd(
                GAPM_SET_SCAN_RSP_DATA,
                adv_activity_status.actv_idx,
                app_scan_rsp_data_len,
                app_scan_rsp_data
            );
#endif /* if !APP_EXTENDED_ADV_ENABLE */
            GAPM_SetAdvDataCmd(
                GAPM_SET_ADV_DATA,
                adv_activity_status.actv_idx,
                app_adv_data_len,
                app_adv_data
            );
            break;
        }

        case GAPM_ACTIVITY_STOPPED_IND:
        {
            /* The advertising activity is stopped upon receiving
             * connection request. Restart advertising if not connected to
             * maximum number of peers configured for this application */
            if ((GAPC_ConnectionCount() < APP_MAX_NB_CON))
            {
                swmLogInfo("__GAPM_ACTIVITY_STOPPED_IND. Restarting advertising...\r\n");
                if (adv_activity_status.state == ACTIVITY_STATE_NOT_STARTED)
                {
                    GAPM_AdvActivityStart(adv_activity_status.actv_idx, 0, 0);
                }
            }
            break;
        }
    }
}

void App_BLE_ConnectionHandler(ke_msg_id_t const msg_id, void const *param,
    ke_task_id_t const dest_id, ke_task_id_t const src_id)
{
    uint8_t conidx = KE_IDX_GET(src_id);
    switch (msg_id)
    {
        case GAPC_CONNECTION_REQ_IND: /* STEP 18 */
        {
            const struct gapc_connection_req_ind* p = param;

            swmLogInfo("__GAPC_CONNECTION_REQ_IND conidx=%d\r\n", conidx);

            /* If the peer device address is private resolvable and bond list is not empty */
            if (GAP_IsAddrPrivateResolvable(p->peer_addr.addr, p->peer_addr_type) &&
               BondList_Size() > 0)
            {
                /* Ask the stack to resolve the address with the IRKs we have
                 * in our bond list.
                 * In case of success, the stack returns GAPM_ADDR_SOLVED_IND.
                 * If not successful (not bonded previously) the stack returns
                 * GAPM_CMP_EVT  GAPM_RESOLV_ADDR with status GAP_ERR_NOT_FOUND
                 * (see below). */
                GAPM_ResolvAddrCmd(conidx, p->peer_addr.addr); /* STEP 19 (a) */
            }
            else
            {
                /* Address is not private resolvable or bondlist empty.
                 * Confirms connection right away. If the record was previously
                 * bonded, the LTK is included. */
                App_BLE_SendConnectionCfm(conidx); /* STEP 19 (b) */
            }
            break;
        }

        case GAPC_DISCONNECT_IND: /* STEP 37 */
        {
            swmLogInfo("__GAPC_DISCONNECT_IND: reason = %d\r\n",
                    ((struct gapc_disconnect_ind*)param)->reason);

            /* If record is bonded and disconnection is due to MIC failure, it's likely
             *  that we tried to encrypt with outdated bond information. So, let's
             *  remove it. */
            if (GAPC_IsBonded(conidx)
                    && (((struct gapc_disconnect_ind *)param)->reason
                            == CO_ERROR_TERMINATED_MIC_FAILURE))
            {
                BondList_Remove(GAPC_GetBondInfo(conidx)->state);
            }
            GAPC_ConnectionHandle_Invalidate(conidx);

            /* If advertising activity is stopped, restart advertising while
             * not connected to maximum number of peers for this application */
            if (GAPC_ConnectionCount() == (APP_MAX_NB_CON - 1))
            {
                swmLogInfo("    Restarting advertising...\r\n");
                GAPM_AdvActivityStart(adv_activity_status.actv_idx, 0, 0); /* STEP 38 */
            }
            break;
        }

        case GAPM_ADDR_SOLVED_IND: /* STEP 19 (a) (I) */
        {
            /* Private address resolution was successful */
            swmLogInfo("__GAPM_ADDR_SOLVED_IND\r\n");
            conidx = KE_IDX_GET(dest_id);

            /* Send confirmation */
            App_BLE_SendConnectionCfm(conidx); /* STEP 19 (b) */
            break;
        }

        case GAPM_CMP_EVT: /* STEP 19 (a) (II) */
        {
            /* Private address resolution couldn't find an IRK that resolves
             * this address (i.e. peer device not previously bonded).
             * Confirm connection without LTK. */
            const struct gapm_cmp_evt* p = param;
            if ((p->operation == GAPM_RESOLV_ADDR) &&
                (p->status == GAP_ERR_NOT_FOUND))
            {
                conidx = KE_IDX_GET(dest_id);
                App_BLE_SendConnectionCfm(conidx); /* STEP 19 (b) */
            }
            break;
        }

        case GAPC_PARAM_UPDATE_REQ_IND: /* STEP 20 */
        {
            /* Peer device requested update in connection params. Accept it. */
            GAPC_ParamUpdateCfm(conidx, true, 0xFFFF, 0xFFFF);  /* STEP 21 */
            swmLogInfo("GAPC_PARAM_UPDATE_REQ_IND\r\n");
            break;
        }

        case GAPC_GET_DEV_INFO_REQ_IND: /* STEP 22 */
        {
            /* Peer device requested information about the device (such as name,
             * appearance, slv pref. params). See device_info for details.  */
            const struct gapc_get_dev_info_req_ind* p = param;
            GAPC_GetDevInfoCfm(conidx, p->req, device_info[p->req]); /* STEP 23 */
            swmLogInfo("GAPC_GET_DEV_INFO_REQ_IND: req = %d\r\n", p->req);
            break;
        }
    }
}

void App_BLE_PairingHandler(ke_msg_id_t const msg_id, void const *param,
    ke_task_id_t const dest_id, ke_task_id_t const src_id)
{
    uint8_t conidx = KE_IDX_GET(src_id);
    static bool is_bond_bit_set[APP_MAX_NB_CON] = {false};
    switch (msg_id)
    {
        /* Event: a peer device wants to pair
         * Next Action: exchange keys */
        case GAPC_BOND_REQ_IND:
        {
            const struct gapc_bond_req_ind* p = param;
            switch (p->request)
            {
                case GAPC_PAIRING_REQ: /* STEP 24 */
                {
                    /* Remove old information from BondList (if bonded before) */
                    if (GAPC_IsBonded(conidx))
                    {
                        BondList_Remove(GAPC_GetBondInfo(conidx)->state);
                    }
                    swmLogInfo("Invalidate...\r\n");
                    GAPC_BondInfoStatus_Invalidate(conidx);
                    GAPC_SaveBondInfo(conidx);
                    /*
                     * Check if bond authentication (bond bit field in the pairing request from peer). Used later to check 
                     * if record should be added to the bond list.
                     */
                    is_bond_bit_set[conidx] = p->data.auth_req & GAP_AUTH_BOND;
    
                    bool accept = BondList_Size() < BONDLIST_MAX_SIZE;
#if SECURE_CONNECTION
                    if (p->data.auth_req & GAP_AUTH_SEC_CON)
                    {
                        pairing_rsp.pairing_feat.auth = GAP_AUTH_REQ_SEC_CON_BOND;
                        pairing_rsp.pairing_feat.sec_req = GAP_SEC1_NOAUTH_PAIR_ENC;
                        pairing_rsp.pairing_feat.iocap = GAP_IO_CAP_DISPLAY_YES_NO;
                    }
                    else
#endif /* if SECURE_CONNECTION */
                    {
                        pairing_rsp.pairing_feat.auth = GAP_AUTH_REQ_NO_MITM_BOND;
                        pairing_rsp.pairing_feat.sec_req = GAP_NO_SEC;
                    }
                    swmLogInfo(
                        "__GAPC_BOND_REQ_IND / GAPC_PAIRING_REQ: accept = %d conidx=%d\r\n",
                        accept,
                        conidx
                    );
                    GAPC_BondCfm(conidx, GAPC_PAIRING_RSP, accept, &pairing_rsp); /* STEP 25 */
                    break;
                }

                case GAPC_NC_EXCH:
                {
                    swmLogInfo(
                        "__GAPC_BOND_REQ_IND / GAPC_NC_EXCH: accept = %d conidx=%d\r\n",
                        true,
                        conidx
                    );

                    /* Print GAPC_NC_EXCH key */
                    uint32_t ncExch = p->data.nc_data.value[3] << 24;
                    ncExch |= p->data.nc_data.value[2] << 16;
                    ncExch |= p->data.nc_data.value[1] << 8;
                    ncExch |= p->data.nc_data.value[0];

                    swmLogInfo(
                        "__GAPC_BOND_REQ_IND / GAPC_NC_EXCH: key = %d\r\n",
                        ncExch
                    );

                    /* For now we set accept=true for GAPC_NC_EXCH request in
                     * order to accept request and complete pairing
                     * successfully. */

                    /* Send confirmation */
                    GAPC_BondCfm(conidx, GAPC_NC_EXCH, true, &pairing_rsp);
                    break;
                }

                case GAPC_LTK_EXCH: /* STEP 26 */
                {
                    /* Prepare and send random LTK (legacy only) */
                    swmLogInfo("__GAPC_BOND_REQ_IND / GAPC_LTK_EXCH\r\n");
                    union gapc_bond_cfm_data ltkExch = {0};
                    ltkExch.ltk.ediv = co_rand_hword();
                    for (uint8_t i = 0, i2 = GAP_RAND_NB_LEN; i < GAP_RAND_NB_LEN; i++, i2++)
                    {
                        ltkExch.ltk.randnb.nb[i] = co_rand_byte();
                        ltkExch.ltk.ltk.key[i] = co_rand_byte();
                        ltkExch.ltk.ltk.key[i2] = co_rand_byte();
                    }
                    /* Send confirmation */
                    GAPC_BondCfm(conidx, GAPC_LTK_EXCH, true, &ltkExch); /* STEP 27 */
                    break;
                }

                case GAPC_TK_EXCH: /* Prepare and send TK */
                {
                    swmLogInfo("__GAPC_BOND_REQ_IND / GAPC_TK_EXCH\r\n");
                    /* IO Capabilities are set to GAP_IO_CAP_NO_INPUT_NO_OUTPUT
                     * in this application. Therefore TK exchange is NOT
                     * performed. It is always set to 0 (Just Works algorithm). */
                    break;
                }

                case GAPC_IRK_EXCH: /* STEP 28 */
                {
                    swmLogInfo("__GAPC_BOND_REQ_IND / GAPC_IRK_EXCH\r\n");
                    union gapc_bond_cfm_data irkExch = {0};
                    memcpy(
                        irkExch.irk.addr.addr.addr,
                        GAPM_GetDeviceConfig()->addr.addr,
                        GAP_BD_ADDR_LEN
                    );
                    irkExch.irk.addr.addr_type = GAPM_GetDeviceConfig()->privacy_cfg;
                    memcpy(
                        irkExch.irk.irk.key,
                        GAPM_GetDeviceConfig()->irk.key,
                        GAP_KEY_LEN
                    );
                    /* Send confirmation */
                    GAPC_BondCfm(conidx, GAPC_IRK_EXCH, true, &irkExch); /* STEP 29 */
                    break;
                }

                case GAPC_CSRK_EXCH: /* STEP 30 */
                {
                    swmLogInfo("__GAPC_BOND_REQ_IND / GAPC_CSRK_EXCH\r\n");
                    union gapc_bond_cfm_data csrkExch;

                    /* Populate with application-provided CSRK */
                    const uint8_t csrk[GAP_KEY_LEN] = APP_CSRK;
                    for (uint8_t i = 0; i < GAP_KEY_LEN; i++)
                    {
                        csrkExch.csrk.key[i] = csrk[i];
                    }
                    
                    /* Send confirmation */
                    GAPC_BondCfm(conidx, GAPC_CSRK_EXCH, true, &csrkExch); /* STEP 31 */
                    break;
                }
            }
            break;
        }

        /* Event: pairing finished */
        case GAPC_BOND_IND: /* STEP 32 */
        {
            const struct gapc_bond_ind* p = param;
            if (p->info == GAPC_PAIRING_SUCCEED)
            {
                swmLogInfo("__GAPC_BOND_IND / GAPC_PAIRING_SUCCEED\r\n");
                if (is_bond_bit_set[conidx])
                {
                    GAPC_AddRecordToBondList(conidx);
                    swmLogInfo("__GAPC_BOND_IND: used bonds = %d/%d\r\n",
                    BondList_Size(),
                     BONDLIST_MAX_SIZE);
                }
            }
            else if (p->info == GAPC_PAIRING_FAILED)
            {
                swmLogError(
                    "__GAPC_BOND_IND / GAPC_PAIRING_FAILED reason=%d\r\n",
                    p->data.reason
                );
            }
            break;
        }

        case GAPC_ENCRYPT_REQ_IND: /* STEP 34 */
        {
            /* Peer device was bonded previously and wants to encrypt the link.
             * Accept request if the bond information is valid & EDIV/RAND match */
            const struct gapc_encrypt_req_ind* p = param;
            bool found = (
                GAPC_IsBonded(conidx)
                && p->ediv == GAPC_GetBondInfo(conidx)->ediv
                && !memcmp(p->rand_nb.nb, GAPC_GetBondInfo(conidx)->rand, GAP_RAND_NB_LEN)
            );

            swmLogInfo(
                "__GAPC_ENCRYPT_REQ_IND: bond information %s\r\n",
                (found ? "FOUND" : "NOT FOUND")
            );
            GAPC_EncryptCfm(conidx, found, GAPC_GetBondInfo(conidx)->ltk, GAP_KEY_LEN); /* STEP 35 */
            break;
        }

        case GAPC_ENCRYPT_IND: /* STEP 36 */
        {
            swmLogInfo("__GAPC_ENCRYPT_IND: Link encryption is ON\r\n");
            break;
        }
    }
}

void App_BLE_LEDHandler(ke_msg_id_t const msg_id, void const *param,
    ke_task_id_t const dest_id, ke_task_id_t const src_id)
{
    static uint8_t toggle_cnt = 0;
    uint8_t connectionCount = GAPC_ConnectionCount();

    /* Blink LED according to the number of connections */
    switch (connectionCount)
    {
        /* If no connections, toggle BLE_CONN_STATE_LED_GPIO every 200ms */
        case 0:
        {
            ke_timer_set(BLE_STATES_TIMEOUT, TASK_APP, TIMER_SETTING_MS(200));
            Sys_GPIO_Toggle(BLE_CONN_STATE_LED_GPIO);
            toggle_cnt = 0;
            break;
        }

        /* If max connections, set BLE_CONN_STATE_LED_GPIO steady low (ON) */
        case APP_MAX_NB_CON:
        {
            ke_timer_set(BLE_STATES_TIMEOUT, TASK_APP, TIMER_SETTING_MS(200));
            Sys_GPIO_Set_Low(BLE_CONN_STATE_LED_GPIO);
            toggle_cnt = 0;
            break;
        }

        /* If connectionCount is between 1 and APP_NB_PEERS (exclusive),
         * toggle LED on and off connectionCount times then set steady on until
         * the next blinking period */
        default:
        {
            if (toggle_cnt >= connectionCount * 2)
            {
                toggle_cnt = 0;

                /* Toggling cycle complete, set LED on for a long 2s break */
                ke_timer_set(BLE_STATES_TIMEOUT, TASK_APP, TIMER_SETTING_S(2));

                /* BLE_STATES_GPIO steady low until next 2s blinking period */
                Sys_GPIO_Set_Low(BLE_CONN_STATE_LED_GPIO);
            }
            else
            {
                /* Continue toggling for next connection count */
                ke_timer_set(BLE_STATES_TIMEOUT, TASK_APP, TIMER_SETTING_MS(200));
                Sys_GPIO_Toggle(BLE_CONN_STATE_LED_GPIO);
                toggle_cnt++;
            }
            break;
        }
    }
}

void App_BLE_PrepareAdvScanData(void)
{
    uint8_t company_id[] = APP_COMPANY_ID;
    uint8_t device_name[] = APP_DEVICE_NAME;

    /* Assemble advertising data as device name + company ID and
     * copy into app_adv_data */
    app_adv_data_len = 0;
    GAP_AddAdvData(
        APP_EXTENDED_ADV_ENABLE,
        APP_DEVICE_NAME_LEN + 1,
        GAP_AD_TYPE_COMPLETE_NAME,
        device_name,
        app_adv_data,
        &app_adv_data_len
    );
    GAP_AddAdvData(
        APP_EXTENDED_ADV_ENABLE,
        APP_COMPANY_ID_LEN + 1,
        GAP_AD_TYPE_MANU_SPECIFIC_DATA,
        company_id,
        app_adv_data,
        &app_adv_data_len
    );

    /* Set scan response data as company ID */
    app_scan_rsp_data_len = 0;
    GAP_AddAdvData(
        APP_EXTENDED_ADV_ENABLE,
        APP_COMPANY_ID_LEN + 1,
        GAP_AD_TYPE_MANU_SPECIFIC_DATA,
        company_id,
        app_scan_rsp_data,
        &app_scan_rsp_data_len
    );
}

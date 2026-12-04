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
 * @file    app_ble_init.c
 * @brief   Source file for initialization of the application-specific
 *          BLE settings.
 *
 */

/* ----------------------------------------------------------------------------
 * Include Files
 * ------------------------------------------------------------------------- */

/* Device and library headers */
#include <ble_abstraction.h>
#include <ble_protocol_support.h>
#include <hw.h>

/* Application headers */
#include "app_ble_init.h"
#include "app_ble_msg_handler.h"
#include "app_init.h"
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


/* ----------------------------------------------------------------------------
 * Private Function Prototypes
 * ------------------------------------------------------------------------- */

/**
 * @brief       Re-order the priority of non-BLE interrupts
 * @details     Lowers the priority of all non-BLE interrupts by 1, preserving
 *              their order. Resets all BLE-related interrupts to 0 (the
 *              default level) to ensure BLE interrupts have precedence and
 *              ensure BLE stability.
 * @param       N/A
 * @return      N/A
 */
void App_BLE_IRQPriorityInit(void);

/* ----------------------------------------------------------------------------
 * Private Function Definitions
 * ------------------------------------------------------------------------- */

void App_BLE_IRQPriorityInit(void)
{
    /* Iterate through all external interrupts */
    for (uint8_t interrupt = WAKEUP_IRQn; interrupt <= NVIC_LAST_VECTOR; ++interrupt)
    {
        /* Check if the interrupt is non-BLE related */
        if (interrupt < BLE_SW_IRQn || interrupt > BLE_ERROR_IRQn)
        {
            /* Retrieve the current interrupt priority level */
            uint32_t priority = NVIC_GetPriority((IRQn_Type)interrupt);

            /* Lower the priority by 1 */
            NVIC_SetPriority((IRQn_Type)interrupt, (priority + 1));
        }
        else
        {
            /* Interrupt is BLE-related, reset the priority to 0 (default) */
            NVIC_SetPriority((IRQn_Type)interrupt, 0);
        }
    }
}

/* ----------------------------------------------------------------------------
 * Public Function Definitions
 * ------------------------------------------------------------------------- */

void App_BLE_StackInit(void)
{
    uint8_t param_ptr = 0;

    BLE_Initialize(&param_ptr);

    /* BLE_Initialize() initialized a number of trim registers
     * using default values from the BLE stack,
     * SYS_TRIM_LOAD_CUSTOM() ensures custom trim values are used. */
    uint32_t custom_trim_error __attribute__((unused)) = SYS_TRIM_LOAD_CUSTOM();

    ke_task_create(TASK_APP, MsgHandler_GetTaskAppDesc());
    Device_BLE_Public_Address_Read((uint32_t)APP_BLE_PUBLIC_ADDR_LOC);

    App_BLE_IRQPriorityInit();
}

void App_BLE_SystemInit(void)
{
    /* Set radio output power of RF */
    int tx_power_status = Sys_RFFE_SetTXPower(
        RF_TX_POWER_LEVEL_DBM,
        RF_TX_POWER_FUNC_LSAD_CHAN,
        VDDPA_EN
    );
    int8_t tx_power_level_dbm = Sys_RFFE_GetTXPower(RF_TX_POWER_FUNC_LSAD_CHAN);

    /* If the actual set TX power is not within the accepted range
     * (i.e., the desired value +/- 1 dBm), hold the application here and prevent
     * it from executing further. */
    if ((tx_power_level_dbm < RF_TX_POWER_LEVEL_DBM - 1)
        || (tx_power_level_dbm > RF_TX_POWER_LEVEL_DBM + 1))
    {
        while (1)
        {
            __WFI();
        }
    }

    /* Check if VCC was too low to achieve the target TX power */
    if (tx_power_status != ERRNO_NO_ERROR)
    {
        while (1)
        {
            /* Wait for watchdog reset! */
            __WFI();
        }
    }

    /* Configure Baseband Controller Interface */
    BBIF->CTRL = (BB_CLK_ENABLE | BBCLK_DIVIDER_8);

    /* Set BB timer not reset bit */
    Sys_ACS_WriteRegister(&ACS->BB_TIMER_CTRL, BB_TIMER_NRESET);

    /* Initialize BLE stack */
    App_BLE_StackInit();
}

void App_BLE_MsgHandlersInit(void)
{
    /* BLE database setup handler */
    MsgHandler_Add(GAPM_CMP_EVT, App_BLE_ConfigHandler);
    MsgHandler_Add(GAPM_PROFILE_ADDED_IND, App_BLE_ConfigHandler);
    MsgHandler_Add(GATTM_ADD_SVC_RSP, App_BLE_ConfigHandler);

    /* BLE activity handler (responsible for air operations) */
    MsgHandler_Add(GAPM_CMP_EVT, App_BLE_ActivityHandler);
    MsgHandler_Add(GAPM_ACTIVITY_CREATED_IND, App_BLE_ActivityHandler);
    MsgHandler_Add(GAPM_ACTIVITY_STOPPED_IND, App_BLE_ActivityHandler);

    /* BLE connection handler */
    MsgHandler_Add(GAPM_CMP_EVT, App_BLE_ConnectionHandler);
    MsgHandler_Add(GAPC_CONNECTION_REQ_IND, App_BLE_ConnectionHandler);
    MsgHandler_Add(GAPC_DISCONNECT_IND, App_BLE_ConnectionHandler);
    MsgHandler_Add(GAPM_ADDR_SOLVED_IND, App_BLE_ConnectionHandler);
    MsgHandler_Add(GAPC_GET_DEV_INFO_REQ_IND, App_BLE_ConnectionHandler);
    MsgHandler_Add(GAPC_PARAM_UPDATE_REQ_IND, App_BLE_ConnectionHandler);

    /* BLE pairing / bonding  handler */
    MsgHandler_Add(GAPC_BOND_REQ_IND, App_BLE_PairingHandler);
    MsgHandler_Add(GAPC_BOND_IND, App_BLE_PairingHandler);
    MsgHandler_Add(GAPC_ENCRYPT_REQ_IND, App_BLE_PairingHandler);
    MsgHandler_Add(GAPC_ENCRYPT_IND, App_BLE_PairingHandler);

    /* LED Blink handler (control the LED blinking frequency
     * according to number of connected peer devices) */
    MsgHandler_Add(BLE_STATES_TIMEOUT, App_BLE_LEDHandler);
}

void App_BLE_EnableInterrupts(void)
{
    NVIC_ClearPendingIRQ(BLE_HSLOT_IRQn);
    NVIC_ClearPendingIRQ(BLE_SLP_IRQn);
    NVIC_ClearPendingIRQ(BLE_FIFO_IRQn);
    NVIC_ClearPendingIRQ(BLE_CRYPT_IRQn);
    NVIC_ClearPendingIRQ(BLE_ERROR_IRQn);
    NVIC_ClearPendingIRQ(BLE_TIMESTAMP_TGT1_IRQn);
    NVIC_ClearPendingIRQ(BLE_FINETGT_IRQn);
    NVIC_ClearPendingIRQ(BLE_TIMESTAMP_TGT2_IRQn);
    NVIC_ClearPendingIRQ(BLE_SW_IRQn);

    NVIC_EnableIRQ(BLE_HSLOT_IRQn);
    NVIC_EnableIRQ(BLE_SLP_IRQn);
    NVIC_EnableIRQ(BLE_FIFO_IRQn);
    NVIC_EnableIRQ(BLE_CRYPT_IRQn);
    NVIC_EnableIRQ(BLE_ERROR_IRQn);
    NVIC_EnableIRQ(BLE_TIMESTAMP_TGT1_IRQn);
    NVIC_EnableIRQ(BLE_FINETGT_IRQn);
    NVIC_EnableIRQ(BLE_TIMESTAMP_TGT2_IRQn);
    NVIC_EnableIRQ(BLE_SW_IRQn);
}

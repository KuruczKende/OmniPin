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
 * @file    app_ble_bass.c
 * @brief   Source file for the application-specific Bluetooth Battery
 *          Service Server (BASS).
 *
 */

/* ----------------------------------------------------------------------------
 * Include Files
 * ------------------------------------------------------------------------- */

/* Device and library headers */
#include <ble_abstraction.h>
#include <hw.h>

/* Application headers */
#include "app_ble_bass.h"
#include "app_ble_msg_handler.h"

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

/* Initialize a container for calculating the battery level */
static struct App_BatteryReading_t app_batt_read = {0};

/* Initialize a structure for LSAD gain and offset values from TRIM sector */
static struct F_LSAD_TRIM lsad_gain_offset = {0};

/* ----------------------------------------------------------------------------
 * Private Function Prototypes
 * ------------------------------------------------------------------------- */

/**
 * @brief       Initializes LSAD input channels used for the BASS
 * @detail      Configures the LSAD channel used to measure the VBAT values
 *              needed for the BLE battery service server, and configures
 *              the LSAD interrupt for the channel.
 * @param       N/A
 * @return      N/A
 */
static void App_BLE_BASSInitLSAD(void);

/**
 * @brief       Take a measurement of the BASS.
 * @detail      Reads a measurement from the configured LSAD channel and
 *              converts it to a voltage value, taking the gain and offset
 *              into account.
 *              The resulting voltage value is added to the battery data
 *              structure and the measurement count is incremented.
 * @param       N/A
 * @return      N/A
 */
static void App_BLE_BASSMeasurement(void);

/* ----------------------------------------------------------------------------
 * Private Function Definitions
 * ------------------------------------------------------------------------- */

static void App_BLE_BASSInitLSAD(void)
{
    /* Disable the LSAD and connect all inputs to default values */
    LSAD->CFG = LSAD_DISABLE;

    /* Configure the input channel in single ended mode with the LSAD negative
     * input connected to ground and the LSAD positive input to VBAT */
#if RSL15_CID == 202
    Sys_LSAD_InputConfig(LSAD_VBAT_CHANNEL, LSAD_VBAT_DIV2_CFG, LSAD_GROUND_CFG);
#else /* if RSL15_CID == 202 */
    Sys_LSAD_InputConfig(LSAD_VBAT_CHANNEL, LSAD_VBAT_CFG, LSAD_GROUND_CFG);
#endif /* if RSL15_CID == 202 */

    /* Configure the sampling mode and rate for the LSAD */
#if RSL15_CID == 202
    LSAD->CFG = LSAD_NORMAL             /* Normal mode, sample all 8 channels */
              | LSAD_PRESCALE_1280H;    /* Sample rate is SLOWCLK/1280 */
#else /* if RSL15_CID == 202 */
    LSAD->CFG = VBAT_DIV2_ENABLE        /* Enable VBAT voltage divider */
              | LSAD_NORMAL             /* Normal mode, sample all 8 channels */
              | LSAD_PRESCALE_1280H;    /* Sample rate is SLOWCLK/1280 */
#endif /* if RSL15_CID == 202 */
}

static void App_BLE_BASSMeasurement(void)
{
    /* Compute the battery voltage in milliVolts, including the
     * compensation factor since VBAT is voltage divided */
    uint32_t voltage = CONVERT(
        (LSAD->DATA_TRIM_CH[LSAD_VBAT_CHANNEL] * LSAD_VBAT_DIVIDER_COMPENSATION)
    );

    /* Check if we have a valid gain & offset to apply */
    if (lsad_gain_offset.hf_gain != 0)
    {
        /* Apply the offset and gain compensation to the calculated
         * voltage value. Note that the offset needs to be scaled up to
         * match the VBAT voltage scale and converted into milliVolts
         * before it is applied.
         */
        voltage = (uint32_t)(
            (voltage - (lsad_gain_offset.hf_offset * LSAD_VBAT_DIVIDER_COMPENSATION * V_TO_MV)) /
            lsad_gain_offset.hf_gain
        );
    }

    /* Add the measured voltage to the summation */
    app_batt_read.lsad_sum_mV += voltage;

    /* Increment the measurement counter */
    app_batt_read.read_cnt++;
}

/* ----------------------------------------------------------------------------
 * Public Function Definitions
 * ------------------------------------------------------------------------- */

void App_BLE_BASSInit(uint32_t trim_error)
{
    /* Configure the LSAD input channels */
    App_BLE_BASSInitLSAD();

    /* Check for trim errors */
    if (!(trim_error & ERROR_LSAD_INVALID))
    {
        /* Initialize a pointer to the default trim value sector */
        TRIM_Type *trims = TRIM;

        /* The LSAD gain and/or offset are invalid. Use high-frequency trims
         * since we are using a high-speed pre-scale value */
        Sys_LSAD_Gain_Offset(&(trims->lsad_trim), &lsad_gain_offset);
    }

    /* Set the battery instance and function to retrieve the battery level */
    BASS_Initialize(APP_BAS_NB, App_BLE_BASSGetBatteryLevel);

    /* Battery level read handler */
    MsgHandler_Add(APP_BASS_LEVEL_READ_TIMEOUT, App_BLE_BASSReadLSADHandler);

    /* Initialize the battery data structure for the first measurement */
    App_BLE_BASSMeasurement();
    app_batt_read.lsad_sum_mV = app_batt_read.lsad_sum_mV * LSAD_READS_NUM;
    app_batt_read.read_cnt = LSAD_READS_NUM;

    /* Configure the timer to periodically notify connected peers of the
     * current battery level */
    BASS_NotifyOnTimeout(TIMER_SETTING_MS(BATT_UPDATE_INTERVAL_MS));
}

uint8_t App_BLE_BASSGetBatteryLevel(uint8_t bas_nb)
{
    /* Initialize the local battery level variable */
    uint8_t batt_lvl_percent = 0;

    /* If the system has performed sufficient VBAT measurements, update and
     * return the new battery level.
     * Otherwise return the previous battery level.
     */
    if (app_batt_read.read_cnt == LSAD_READS_NUM)
    {
        /* Average the summed LSAD reads */
        uint32_t batt_lvl_mV = (uint32_t)(app_batt_read.lsad_sum_mV / LSAD_READS_NUM);

        /* Boundary condition check for the battery voltage */
        if (batt_lvl_mV < MIN_VOLTAGE_MV)
        {
            /* The measured voltage is less than the set minimum, set the
             * battery percent to 0 */
            batt_lvl_percent = 0;
        }
        else if (batt_lvl_mV > MAX_VOLTAGE_MV)
        {
            /* The measured voltage exceeds the set maximum, set the battery
             * percent to 100 */
            batt_lvl_percent = 100;
        }
        else
        {
            /* Calculating bat_lvl_percent using average voltage measured.
             * The voltage is scaled from [MIN_VOLTAGE_MV, MAX_VOLTAGE_MV]
             * to [0, 100] */
            batt_lvl_percent = (uint8_t)(
                ((batt_lvl_mV - MIN_VOLTAGE_MV) * 100) / (MAX_VOLTAGE_MV - MIN_VOLTAGE_MV)
            );
        }

        /* Update the tracker for the last computed battery level */
        app_batt_read.prev_batt_lvl_percent = batt_lvl_percent;

        /* Reset the LSAD measurement summation to 0 */
        app_batt_read.lsad_sum_mV = 0;

        /* Reset the LSAD measurement count to 0 */
        app_batt_read.read_cnt = 0;

    }
    else
    {
        /* Assign the last battery level calculated */
        batt_lvl_percent = app_batt_read.prev_batt_lvl_percent;
    }

    return batt_lvl_percent;
}

void App_BLE_BASSReadLSADHandler(ke_msg_id_t const msg_id, void const *param,
    ke_task_id_t const dest_id, ke_task_id_t const src_id)
{
    /* Reset the timer for the callback for the next LSAD measurement */
    ke_timer_set(APP_BASS_LEVEL_READ_TIMEOUT,
                 TASK_APP,
                 TIMER_SETTING_MS(LSAD_READ_INTERVAL_MS));

    /* Check if more measurements are required to compute the next
     * battery level */
    if (app_batt_read.read_cnt < LSAD_READS_NUM)
    {
        /* Take and record a measurement of the battery */
        App_BLE_BASSMeasurement();
    }
}

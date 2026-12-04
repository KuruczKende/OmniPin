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
 * @file    app_temperature_sensor.c
 * @brief   Source file for the internal temperature sensor interface.
 *
 */

/* ----------------------------------------------------------------------------
 * Include Files
 * ------------------------------------------------------------------------- */

/* Device and library headers */
#include <hw.h>

/* Application headers */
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

/* Initialize a structure for LSAD gain and offset values from TRIM sector */
static struct F_LSAD_TRIM lsad_gain_offset = {0};

/* Temperature sensor scale */
static float temperature_scale = 0;

/* Temperature sensor offset */
static float temperature_offset = 0;

/* ----------------------------------------------------------------------------
 * Private Function Prototypes
 * ------------------------------------------------------------------------- */

/**
 * @brief       Initialize the temperature offset and scaler factors
 * @details     Computes an offset and scaler factor to be used to convert LSAD
 *              measurements into temperature readings. If there are any trim
 *              errors, the user-defined default values are used.
 * @param       uint32_t trim_error
 *                  A code indicating if any trim errors occurred during
 *                  initialization.
 * @return      N/A
 */
static void App_TempSensor_InitOffset(uint32_t trim_error);

/**
 * @brief       Initializes LSAD input channels used for the temperature sensor
 * @detail      Configures the LSAD channel used to measure the internal
 *              temperature sensor, and configures the LSAD interrupt.
 * @param       N/A
 * @return      N/A
 */
static void App_TempSensor_InitLSAD(void);

/* ----------------------------------------------------------------------------
 * Private Function Definitions
 * ------------------------------------------------------------------------- */

static void App_TempSensor_InitOffset(uint32_t trim_error)
{
    /* Initialize a pointer to the default trim value sector */
    TRIM_Type *trims = TRIM;

    /* Check for trim errors */
    if (!(trim_error & ERROR_TEMPERATURE_INVALID))
    {
        /* The temperature sensor gain and/or offset are invalid. Use
         * high-frequency trims since we are using a high-speed pre-scaler */
        Sys_LSAD_TempSensor_Gain_Offset(&(trims->temp_sensor), &lsad_gain_offset);
    }

    /* Check for invalid trim values */
    if (trims->measured.temp_sensor_high == 0xFFFF || trims->measured.temp_sensor_30C == 0xFFFF)
    {
        /* Set scaler and offset to user-define default values */
        temperature_scale = APP_DEFAULT_TEMPERATURE_GAIN;
        temperature_offset = APP_DEFAULT_TEMPERATURE_OFFSET;
    }
    else
    {
        /* Compute gain and offset from trim values */
        uint16_t temp_sensor_high = trims->measured.temp_sensor_high;
        uint16_t temp_sensor_30C = trims->measured.temp_sensor_30C;
#ifdef RSL15_CID
        temperature_scale = (float)(temp_sensor_high  - temp_sensor_30C) / 60.0f;
#else /* ifdef RSL15_CID */
        temperature_scale = (float)(temp_sensor_high  - temp_sensor_30C) / 20.0f;
#endif /* ifdef RSL15_CID */
        temperature_offset = (temp_sensor_30C / temperature_scale) - 30.0f;
    }
}

static void App_TempSensor_InitLSAD(void)
{
    /* Configure the input channel in single ended mode with LSAD positive
     * connected to the temperature sensor and LSAD negative to ground */
    Sys_LSAD_InputConfig(
        TEMPERATURE_SENSOR_CHANNEL,
        LSAD_TEMP_CFG,
        LSAD_GROUND_CFG
    );

    /*Configure the sampling mode and rate for the LSAD */
#if RSL15_CID == 202
    LSAD->CFG = LSAD_NORMAL             /* Normal mode, sample all 8 channels */
              | LSAD_PRESCALE_1280H;    /* Sample rate is SLOWCLK/1280 */
#else /* if RSL15_CID == 202 */
    LSAD->CFG = VBAT_DIV2_ENABLE        /* Enable VBAT voltage divider */
              | LSAD_NORMAL             /* Normal mode, sample all 8 channels */
              | LSAD_PRESCALE_1280H;    /* Sample rate is SLOWCLK/1280 */
#endif /* if RSL15_CID == 202 */

    /* Enable the internal temperature sensor */
    uint32_t sensor_cfg_register = LSAD_TEMP_SENS_DUTY | TEMP_SENS_ENABLE;
    Sys_ACS_WriteRegister(&ACS->TEMP_SENSOR_CFG, sensor_cfg_register);
}

/* ----------------------------------------------------------------------------
 * Public Function Definitions
 * ------------------------------------------------------------------------- */

void App_TempSensor_Init(uint32_t trim_error)
{
    /* Initialize the gain and offset used for measurement conversion */
    App_TempSensor_InitOffset(trim_error);

    /* Initialize the LSAD channel and interrupt */
    App_TempSensor_InitLSAD();
}

uint32_t App_TempSensor_Measure(void)
{
    /* Retrieve the LSAD measurement */
    uint32_t lsad_value = LSAD->DATA_TRIM_CH[TEMPERATURE_SENSOR_CHANNEL];

    /* Compute the temperature from the LSAD measurement. The value is scaled
     * up two decimal places to increase accuracy. */
    uint32_t mantissa = (uint32_t)(
        ((lsad_value / temperature_scale) - temperature_offset) * 100
    );

    /* Set the exponent value to -2 to compensate for the up-scaling */
    uint8_t exponent = 0xFE;

    /* Store the temperature encoded as an IEEE-11073 32-bit floating point */
    uint32_t temperature = (
        ((exponent << 24) & 0xFF000000) | ((mantissa << 0) & 0x00FFFFFF)
    );

    return temperature;
}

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
 * @file    app_ble_bass.h
 * @brief   Header file for the application-specific Bluetooth Battery
 *          Service Server (BASS).
 *
 */

#ifndef APP_BLE_BASS_H
#define APP_BLE_BASS_H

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

/* ----- Define general BASS settings -------------------------------------- */

/**
 * @brief       The battery instance number used for the battery service server
 * @details     In general, the device is capable of handling two battery
 *              instances that the user may choose from (i.e. this value may be
 *              set to 1 or 2).
 * @note        This sample code is only designed to work with this value set
 *              to 1.
 */
#define APP_BAS_NB                          (1)

/**
 * @brief       The time interval between battery level notifications
 * @details     This value is passed to BASS_NotifiyOnTimeout to set a kernel
 *              timer for the BASS_BATT_LEVEL_NTF_TIMEOUT event. This event
 *              sends a battery level update request regardless of whether the
 *              previous battery level was the same.
 * @note        This value should exceed the time required to update the LSAD
 *              reading with the set number of samples (i.e. should be greater
 *              than LSAD_READS_NUM * LSAD_READ_INTERVAL_MS).
 */
#define BATT_UPDATE_INTERVAL_MS             (20000)    /* 20 seconds */

/**
 * @brief       The battery voltage corresponding with 100% battery level
 * @details     This value is used to scale the battery voltage reading (in
 *              millivolts) into a percentage scale. This maximum voltage value
 *              is considered the battery's voltage when at 100% battery level.
 *              The value may be updated to reflect the operating voltage
 *              range of the battery used to power the device.
 * @note        The LSAD has an input range of 0 V to 2 V, however the internal
 *              VBAT signal is divided so that the LSAD may measure the full
 *              range of VBAT values.
 *              The VBAT has a maximum allowed operating voltage of 3.6 V.
 */
#define MAX_VOLTAGE_MV                      (3000)  /* 3 volts */

/**
 * @brief       The battery voltage corresponding with 0% battery level
 * @details     This value is used to scale the battery voltage reading (in
 *              millivolts) into a percentage scale. This minimum voltage value
 *              is considered the battery's voltage when at 0% battery level.
 *              The value may be updated to reflect the operating voltage
 *              range of the battery used to power the device.
 * @note        The VBAT has a minimum required operating voltage of 1.2 V.
 */
#define MIN_VOLTAGE_MV                      (1800)  /* 1.8 volts */

/* ----- Define LSAD settings used by the BASS ----------------------------- */

/**
 * @brief       The LSAD channel used for measuring VBAT
 * @details     This channel is used by the battery service to retrieve LSAD
 *              measurements of the battery (VBAT).
 */
#define LSAD_VBAT_CHANNEL                   (LSAD_INPUT_CH3)

/**
 * @brief       The number of LSAD reads to average per battery reading
 * @details     This value dictates the number of times the LSAD is read and
 *              averaged to get a battery level value.
 */
#define LSAD_READS_NUM                      (8)

/**
 * @brief       The time interval between LSAD reads
 * @details     This value must be set such that there is enough time for the
 *              LSAD to sample all of the channels. This minimum value is
 *              determined by the frequency of the SLOWCLK used by the LSAD.
 *              The sample rate of the LSAD is given by
 *                  f = SLOWCLK / 1280
 *              or
 *                  f_ch = SLOWCLK / 1280 / 8
 *              for the sampling rate per channel. The sampling timer per
 *              channel is then
 *                  t_ch = 1 / f_ch
 *              and since we must provide enough time for all 8 channels to be
 *              sampled we get
 *                  t = 8 * t_ch
 *                    = 8 * 8 * 1280 / SLOWCLK
 *              If SLOWCLK = 1 MHz, then t = 81.92 ms so we must set this value
 *              to exceed 82 ms for sufficient LSAD sampling time.
 */
#define LSAD_READ_INTERVAL_MS               (2000)  /* 2 seconds */

/**
 * @brief       The compensation factor for the VBAT readings
 * @details     The LSAD divides the internal VBAT voltage by 2 so that it can
 *              safely measure the voltage up to 3.6 V. When converting an LSAD
 *              measurement back into a VBAT value we need to use this
 *              compensation factor to account for the internal voltage
 *              divider.
 */
#define LSAD_VBAT_DIVIDER_COMPENSATION      (2)

/* ----------------------------------------------------------------------------
 * Macros
 * ------------------------------------------------------------------------- */


/* ----------------------------------------------------------------------------
 * Type Definitions
 * ------------------------------------------------------------------------- */

/**
 * @brief       Define a data structure for battery level calculations
 * @details     The structure holds intermediate values used in the process
 *              of retrieving the battery level.
 */
struct App_BatteryReading_t
{
    uint32_t lsad_sum_mV;
    uint8_t prev_batt_lvl_percent;
    uint8_t read_cnt;
};

/* ----------------------------------------------------------------------------
 * Global Variables
 * ------------------------------------------------------------------------- */


/* ----------------------------------------------------------------------------
 * Function Prototypes
 * ------------------------------------------------------------------------- */

/**
 * @brief       Initialize the BLE battery service server
 * @details     Configures the battery service server and sets up process to
 *              notify peer devices of the battery level on the desired
 *              schedule.
 * @param       uint32_t trim_error
 *                  A code indicating if any trim errors occurred during
 *                  initialization.
 * @return      N/A
 */
void App_BLE_BASSInit(uint32_t trim_error);

/**
 * @brief       Retrieve the remaining battery percentage
 * @details     Calculates the current battery level in a scale of [0,100],
 *              where 0% = MIN_VOLTAGE_MV and 100% = MAX_VOLTAGE_MV. The LSAD
 *              measurements are averaged 8 times with a 2 s delay in between.
 * @param       uint8_t bas_nb
 *                  The battery instance to be read {0,1}.
 * @return      uint8_t
 *                  An integer in the [0,100] range.
 * @note        The battery instance is hard-coded; regardless of what is
 *              passed for bas_nb, the same battery value is returned.
 */
uint8_t App_BLE_BASSGetBatteryLevel(uint8_t bas_nb);

/**
 * @brief       Reads the LSAD and stores the corresponding voltage value
 * @details     This function is called whenever an APP_BASS_LEVEL_READ_TIMEOUT
 *              event occurs and resets the timer for the event.
 *              The value in the configured LSAD channel is read, converted
 *              into a milliVolt value and added to the running summation.
 * @param       ke_msg_id_t msg_id
 *                  Kernel message ID number
 *              void *param
 *                  Message parameter
 *              ke_task_id_t dest_id
 *                  Destination task ID number
 *              ke_task_id_t src_id
 *                  Source task ID number
 * @return      N/A
 */
void App_BLE_BASSReadLSADHandler(ke_msg_id_t const msg_id, void const *param,
    ke_task_id_t const dest_id, ke_task_id_t const src_id);

/* ----------------------------------------------------------------------------
 * Close the 'extern "C"' block
 * ------------------------------------------------------------------------- */
#ifdef __cplusplus
}
#endif /* ifdef __cplusplus */

#endif /* APP_BLE_BASS_H */

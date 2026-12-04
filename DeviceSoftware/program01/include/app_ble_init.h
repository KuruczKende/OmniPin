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
 * @file    app_ble_init.h
 * @brief   Header file for initialization of the application-specific
 *          BLE settings.
 *
 */

#ifndef APP_BLE_INIT_H
#define APP_BLE_INIT_H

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
#include <hw.h>

/* Application headers */

/* ----------------------------------------------------------------------------
 * Symbolic Constants
 * ------------------------------------------------------------------------- */

/* ----- Application address & privacy configuration ----------------------- */

/**
 * @brief       Enable the Battery Service Server
 * @details     This setting can be used to enable or disable the BASS used in
 *              the BLE module of this application.
 *              Set this to:
 *                  => 0 to disable the BASS
 *                  => 1 to enable the BASS
 * @note        Requires the BASS Bluetooth profile to be enabled in the
 *              RTEConfig file.
 */
#define APP_BLE_BASS_ENABLE                 (1)

/**
 * @brief       Enable the Device Information Service Server
 * @details     This setting can be used to enable or disable the DISS used in
 *              the BLE module of this application.
 *              Set this to:
 *                  => 0 to disable the DISS
 *                  => 1 to enable the DISS
 * @note        Requires the DISS Bluetooth profile to be enabled in the
 *              RTEConfig file.
 */
#define APP_BLE_DISS_ENABLE                 (1)

/**
 * @brief       Enable the Custom Service Server
 * @details     This setting can be used to enable or disable the CUSS used in
 *              the BLE module of this application.
 *              Set this to:
 *                  => 0 to disable the CUSS
 *                  => 1 to enable the CUSS
 */
#define APP_BLE_CUSS_ENABLE                 (1)

/* ----- Application address & privacy configuration ----------------------- */

/**
 * @brief       BLE address type setting
 * @details     BLE supports two address types. The public address is typically
 *              a fixed address that does not change over the device's
 *              lifecycle. The private address may be one of several subtypes
 *              (static, resolvable, non-resolvable) and may change over the
 *              device's lifecycle, at each runtime, or even during runtime.
 *              Set this to:
 *                  => GAPM_CFG_ADDR_PUBLIC to use a public address
 *                  => GAPM_CFG_ADDR_PRIVATE to use a private address
 */
#define GAPM_ADDRESS_TYPE                   (GAPM_CFG_ADDR_PUBLIC)

/**
 * @brief       BLE address regeneration setting
 * @details     BLE support three levels of address generation.
 *              A static address, such as a public address or a static private
 *              address, remains unchanged during runtime.
 *              A generated resolvable address is a private address type that
 *              is regenerated during runtime and may be resolved using a key
 *              by trusted peers.
 *              A generated non-resolvable address is a private address type
 *              that is regenerated during runtime but may not be resolved by
 *              any peers.
 *              Set this to:
 *                  => GAPM_STATIC_ADDR to use the public or private static
 *                     address based on the device configuration
 *                  => GAPM_GEN_RSLV_ADDR to use a generated resolvable private
 *                     random address
 *                  => GAPM_GEN_NON_RSLV_ADDR to use a generated non-resolvable
 *                     private random address
 */
#define GAPM_OWN_ADDR_TYPE                  (GAPM_STATIC_ADDR)

/**
 * @brief       Location of BLE public address
 * @details     BLE public addresses are unique addresses that typically fixed
 *              to the device and don't change during its lifecycle. The flash
 *              MNVR is the default location of the device's public address.
 *              Any other valid location can be used as needed.
 */
#define APP_BLE_PUBLIC_ADDR_LOC             (FLASH0_MNVR_BASE)

/**
 * @brief       BLE private static address
 * @details     The 48-bit customizable private address used by the local
 *              device.
 */
#define APP_BLE_PRIVATE_ADDR                { 0x94, 0x11, 0x55, 0xff, 0xbb, 0xd5 }

/**
 * @brief       Address privacy manager
 * @details     BLE address privacy may be handled by two subsystems.
 *              Host-based privacy makes the host responsible for privacy
 *              features such as generating new addresses and resolving private
 *              addresses.
 *              Controller-based privacy allows the low-level controller to
 *              take care of the privacy features.
 *              Set this to:
 *                  => GAPM_CFG_HOST_PRIVACY to select host-based privacy
 *                  => GAPM_CFG_CONTROLLER_PRIVACY to select
 *                     controller-based privacy
 */
#define GAPM_PRIVACY_TYPE                   (GAPM_CFG_HOST_PRIVACY)

/**
 * @brief       BLE address regeneration timeout (in seconds)
 * @details     When address privacy is enabled, the private address will be
 *              regenerated on the frequency specified here.
 *              Set this to:
 *                  => GAPM_DEFAULT_RENEW_DUR to use the default duration (60s)
 *                  => any value in the range (0x00, 0xFFFF)
 */
#define APP_BD_RENEW_DUR_S                  (150)

/**
 * @brief       Enable BLE secure device pairing
 * @details     This application features pairing mode with client devices and
 *              is design to handle secure connection pairing or legacy pairing.
 *              Set this to:
 *                  => 0 to disable secure pairing and use legacy pairing
 *                  => 1 to enable secure connection pairing
 */
#define SECURE_CONNECTION                   (1)


/* ----- Application advertising configuration ----------------------------- */

/**
 * @brief       Enable extended advertising
 * @details     Set this to:
 *                  => 0 to disable extended advertising
 *                  => 1 to enable extended advertising
 */
#define APP_EXTENDED_ADV_ENABLE             (0)

/**
 * @brief       Enable connectable BLE advertisements
 * @details     Use this setting to configure if the BLE advertisements
 *              are run in connectable or non-connectable mode.
 *              Set this to:
 *                  => 0 to disable connectable mode (use non-connectable mode)
 *                  => 1 to enable connectable advertisement mode
 */
#define APP_ADV_CONNECTABLE_ENABLE          (1)

/**
 * @brief       Advertising data (device name and company identification)
 * @details     The advertising data composed for this application uses the
 *              device name and company ID specified here.
 * @note        APP_DEVICE_NAME should not exceed 22 bytes to ensure that both
 *              device name and company ID are included in advertising.
 */
#define APP_DEVICE_NAME                     "ble_periph_server"
#define APP_DEVICE_NAME_LEN                 (sizeof(APP_DEVICE_NAME) - 1)
#define APP_COMPANY_ID                      { 0x62, 0x03 }
#define APP_COMPANY_ID_LEN                  (2)

/**
 * @brief       BLE advertising channel map
 * @details     BLE is capable of advertising 3 of its 40 RF channels (channel
 *              37, 38, and 39). Setting the channel map allows the device
 *              to use any combination of the three to perform its advertising.
 *              Set this to:
 *                  => ADV_CHNL_37_EN to use channel 37
 *                  => ADV_CHNL_38_EN to use channel 38
 *                  => ADV_CHNL_39_EN to use channel 39
 *                  => ADV_ALL_CHNLS_EN to use all channels (37, 38, & 39)
 */
#define APP_ADV_CHMAP                       (ADV_ALL_CHNLS_EN)

/**
 * @brief       BLE advertising type selection
 * @details     In addition to the legacy advertising, BLE is capable of using
 *              extended or periodic advertising types that use data channels
 *              (0 to 36) to extended the advertising capabilities.
 *              channels to
 *              Set this to:
 *                  => GAPM_ADV_TYPE_LEGACY to select legacy advertising
 *                  => GAPM_ADV_TYPE_EXTENDED to select extended advertising
 *                  => GAPM_ADV_TYPE_PERIODIC to select periodic advertising
 */
#if APP_EXTENDED_ADV_ENABLE
    #define APP_ADV_TYPE                    (GAPM_ADV_TYPE_EXTENDED)
#else /* if APP_EXTENDED_ADV_ENABLE */
    #define APP_ADV_TYPE                    (GAPM_ADV_TYPE_LEGACY)
#endif /* if APP_EXTENDED_ADV_ENABLE */

/**
 * @brief       BLE advertisement parameters
 * @details     The parameters used to configure the BLE advertising for the
 *              application, including the advertisement interval, discovery
 *              mode, and additional properties.
 *              Set this to:
 *                  => GAPM_ADV_PROP_NON_CONN_NON_SCAN_MASK to use
 *                     non-connectable and non-scannable advertising
 *                  => GAPM_ADV_PROP_BROADCAST_NON_SCAN_MASK to use
 *                     non-scannable broadcast advertising
 *                  => GAPM_ADV_PROP_NON_CONN_SCAN_MASK to use non-connectable
 *                     and scannable advertising
 *                  => GAPM_ADV_PROP_BROADCAST_SCAN_MASK to use scannable
 *                     broadcast advertising
 *                  => GAPM_ADV_PROP_UNDIR_CONN_MASK to use undirected
 *                     connectable advertising
 *                  => GAPM_ADV_PROP_DIR_CONN_MASK to use directed connectable
 *                     advertising
 *                  => GAPM_ADV_PROP_DIR_CONN_LDC_MASK to use directed
 *                     connectable advertising with low duty cycle
 *                  => GAPM_ADV_PROP_DIR_CONN_HDC_MASK to use directed
 *                     connectable advertising with high duty cycle
 *                  => GAPM_EXT_ADV_PROP_NON_CONN_NON_SCAN_MASK to use
 *                     non-connectable and non-scannable extended advertising
 *                  => GAPM_EXT_ADV_PROP_NON_CONN_SCAN_MASK to use
 *                     non-connectable and scannable extended advertising
 *                  => GAPM_EXT_ADV_PROP_NON_CONN_SCAN_DIR_MASK to use
 *                     non-connectable scannable directed extended advertising
 *                  => GAPM_EXT_ADV_PROP_ANONYM_DIR_MASK to use non-connectable
 *                     anonymous directed extended advertising
 *                  => GAPM_EXT_ADV_PROP_UNDIR_CONN_MASK to use undirected
 *                     connectable extended advertising
 *                  => GAPM_EXT_ADV_PROP_DIR_CONN_MASK to use directed
 *                     connectable extended advertising
 * @note        Broadcast advertising requires that non-discoverable mode has
 *              been selected.
 */
#if (APP_EXTENDED_ADV_ENABLE && APP_ADV_CONNECTABLE_ENABLE)
    #define APP_ADV_PROPERTIES              (GAPM_EXT_ADV_PROP_UNDIR_CONN_MASK)
#elif APP_EXTENDED_ADV_ENABLE
    #define APP_ADV_PROPERTIES              (GAPM_EXT_ADV_PROP_NON_CONN_NON_SCAN_MASK)
#elif APP_ADV_CONNECTABLE_ENABLE
    #define APP_ADV_PROPERTIES              (GAPM_ADV_PROP_UNDIR_CONN_MASK)
#else /* if (APP_EXTENDED_ADV_ENABLE && APP_ADV_CONNECTABLE_ENABLE) */
    #define APP_ADV_PROPERTIES              (GAPM_ADV_PROP_NON_CONN_NON_SCAN_MASK)
#endif /* if (APP_EXTENDED_ADV_ENABLE && APP_ADV_CONNECTABLE_ENABLE) */

/**
 * @brief       BLE advertisement intervals
 * @details     The advertisement intervals for different BLE and application
 *              configurations (e.g. connectable mode, non-connectable mode,
 *              and reduced RAM).
 *              The advertisement interval is measured in units of 625us and
 *              the interval can range from 20ms to 10.24s (e.g. a set value
 *              of 64 correspond to 64 * 0.625ms = 40.0ms).
 * @note        The minimum interval for non-connectable advertising should be
 *              100ms.
 */
#define APP_ADV_INT_MIN                     (GAPM_DEFAULT_ADV_INTV_MIN) /* 40ms */
#define APP_ADV_INT_MAX                     (GAPM_DEFAULT_ADV_INTV_MAX) /* 40ms */

/**
 * @brief       BLE discover mode
 * @details     The device can be configure to different levels of
 *              discoverability for its BLE advertising to suit the application.
 *              Set this to:
 *                  => GAPM_ADV_MODE_NON_DISC to use the non-discoverable mode
 *                  => GAPM_ADV_MODE_GEN_DISC to use the general discoverable mode
 *                  => GAPM_ADV_MODE_LIM_DISC to use the limited discoverable mode
 *                  => GAPM_ADV_MODE_BEACON to use broadcast mode
 * @note        Broadcast advertising requires that non-discoverable mode has
 *              been selected.
 */
#if APP_ADV_CONNECTABLE_ENABLE
    #define APP_ADV_DISCOVERY_MODE          (GAPM_ADV_MODE_GEN_DISC)
#else
    #define APP_ADV_DISCOVERY_MODE          (GAPM_ADV_MODE_NON_DISC)
#endif /* if APP_ADV_CONNECTABLE_ENABLE */

/* ----- Application BLE connection configurations ------------------------- */

/**
 * @brief       The appearance of the device to other Bluetooth devices
 * @details     The Bluetooth standard defines a range of values that a device
 *              may have to help peer devices identify the type of the device
 *              (e.g. phone, computer, media player, etc.). By default, this
 *              application is set to appear as an unknown device (0x00).
 *              Refer to Bluetooth documentation for a full set of values:
 *              https://www.bluetooth.com/specifications/assigned-numbers/
 */
#define APP_DEVICE_APPEARANCE               (0)

/**
 * @brief       The peripheral-preferred connection settings
 * @details     The BLE peripheral device needs to specify a series of
 *              connection parameters it requires from the BLE client to
 *              maintain the connection.
 *              Set connection intervals to:
 *                  a value in the range of (0, 0xFFFF) in units of 1.25ms
 *              Set the latency to:
 *                  a value in the range of (0, 0xFFFF) for the  number of
 *                  events that can be missed while maintaining a connection
 *              Set the supervision timeout to:
 *                  a value in the range of (0, 0xFFFF) in units of 10ms
 */
#define APP_PREF_SLV_MIN_CON_INTERVAL       (12)    /* 15.0ms = (12 * 1.25ms) */
#define APP_PREF_SLV_MAX_CON_INTERVAL       (24)    /* 30.0ms = (24 * 1.25ms) */
#define APP_PREF_SLV_LATENCY                (0)     /* 0 missed events */
#define APP_PREF_SLV_SUP_TIMEOUT            (200)   /* 2s = (200 * 10ms) */

/**
 * @brief       Application-provided Identity Resolving Key(IRK)
 * @details     The IRK is shared with trusted bonded devices and used to
                resolve the BLE private address which may be changed
                periodically for security purposes.
 */
#define APP_IRK                             { 0x01, 0x23, 0x45, 0x68, 0x78, \
                                              0x9a, 0xbc, 0xde, 0x01, 0x23, \
                                              0x45, 0x68, 0x78, 0x9a, 0xbc, \
                                              0xde }

/**
 * @brief       Application-provided Certificate Signing Request Key (CSRK)
 * @details     When a connection is not encrypted, the CSRK is used to sign
 *              and verify data transferred between the device and a peer.
 */
#define APP_CSRK                            { 0x01, 0x23, 0x45, 0x68, 0x78, \
                                              0x9a, 0xbc, 0xde, 0x01, 0x23, \
                                              0x45, 0x68, 0x78, 0x9a, 0xbc, \
                                              0xde }


/* ----- Other application configurations ---------------------------------- */

/**
 * @brief       Standard profile and custom service count
 * @details     The number of standard profiles and custom services added and
 *              used by this application. This number will be affected by
 *              which services are enabled/disabled in the application.
 *              The standard profiles are the BASS and the DISS.
 *              The custom services are CS0 and CS1 from the CUSS.
 */
#define APP_NUM_STD_PRF                     (APP_BLE_BASS_ENABLE + APP_BLE_DISS_ENABLE)
#define APP_NUM_CUST_SVC                    (2 * APP_BLE_CUSS_ENABLE)

/**
 * @brief       Enable the PHY update request
 * @details     This setting can be used to enable or disable the physical data
 *              rate update request. When enabled, the application will
 *              communicate its preferred RX, TX, and CODED operations.
 *              Set this to:
 *                  => 0 to disable the PHY update request
 *                  => 1 to enable the PHY update request
 */
#define APP_PHY_UPDATE_REQUEST_ENABLED      (0)

/**
 * @brief       Preferred PHY rates for RX and TX operations
 * @details     Set this to:
 *                  => GAP_PHY_ANY to specify no preferred PHY
 *                  => GAP_PHY_LE_1MBPS to request LE 1M PHY
 *                  => GAP_PHY_LE_2MBPS to request LE 2M PHY
 *                  => GAP_PHY_LE_CODED to request LE Coded PHY
 */
#define APP_PREFERRED_PHY_RX                (GAP_PHY_LE_CODED)
#define APP_PREFERRED_PHY_TX                (GAP_PHY_LE_CODED)

/**
 * @brief       Preferred PHY rate for LE Coded operations
 * @details     Set this to:
 *                  => GAPC_PHY_OPT_LE_CODED_ALL_RATES for no preference
 *                  => GAPC_PHY_OPT_LE_CODED_500K_RATE for 500kbps preferred rate
 *                  => GAPC_PHY_OPT_LE_CODED_125K_RATE for 125kbps preferred rate
 */
#define APP_PREFERRED_CODED_PHY_RATE        (GAPC_PHY_OPT_LE_CODED_125K_RATE)

/**
 * @brief       Default TX power setting (in decibel-milliwatts)
 * @details     This power setting is a target transmission power used for RF
 *              communication. This can be set to a range of -17 to +6 dBm,
 *              in 1 dBm increments.
 */
#define RF_TX_POWER_LEVEL_DBM               (0)

/**
 * @brief       Default LSAD channel used for setting the TX power level
 * @details     The LSAD channel that is used to measure the power
 *              rail if required.
 */
#define RF_TX_POWER_FUNC_LSAD_CHAN          (1)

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
 * @brief       Initialize the BLE stack
 * @details     Initializes the event kernel and Bluetooth baseband for use in
 *              the application, loads custom trim values, and creates the
 *              application kernel task.
 * @param       N/A
 * @return      N/A
 */
void App_BLE_StackInit(void);

/**
 * @brief       Initialize the BLE subsystem
 * @details     Configures the BLE subsystem by setting the RF power used for
 *              BLE communication, configures the baseband controller clock,
 *              and initializes the BLE stack.
 * @param       N/A
 * @return      N/A
 */
void App_BLE_SystemInit(void);

/**
 * @brief       Initialize application related message handlers
 * @details     Initializes the application's message handlers as callback
 *              functions for specific BLE events.
 * @param       N/A
 * @return      N/A
 */
void App_BLE_MsgHandlersInit(void);

/**
 * @brief       Enable BLE interrupts
 * @details     Clear all pending BLE interrupt requests and enables all BLE
 *              interrupts.
 * @param       N/A
 * @return      N/A
 */
void App_BLE_EnableInterrupts(void);

/* ----------------------------------------------------------------------------
 * Close the 'extern "C"' block
 * ------------------------------------------------------------------------- */
#ifdef __cplusplus
}
#endif /* ifdef __cplusplus */

#endif /* APP_BLE_INIT_H */

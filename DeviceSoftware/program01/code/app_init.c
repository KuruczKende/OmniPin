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
 * @file    app_init.c
 * @brief   Source file for application general initialization.
 *
 */

/* ----------------------------------------------------------------------------
 * Include Files
 * ------------------------------------------------------------------------- */

/* Device and library headers */
#include <hw.h>
#include <lowpower_clock.h>
#include <power_modes.h>

/* Application headers */
#include "app_init.h"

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
static bool gpio3_interrupt_enabled = false;
static bool gpio3_interrupt_restore_pending = false;


/* ----------------------------------------------------------------------------
 * Private Function Prototypes
 * ------------------------------------------------------------------------- */

/**
 * @brief       Initialize the system clocks
 * @details     Configures the system clock to use the XTAL oscillator and sets
 *              the RF clock as the system clock.
 * @param       N/A
 * @return      N/A
 */
static void App_ClockConfig(void);
static void App_GPIO3InterruptConfigure(void);

/* ----------------------------------------------------------------------------
 * Private Function Definitions
 * ------------------------------------------------------------------------- */

static void App_ClockConfig(void)
{
    /*
     * Configure the 48 MHz XTAL oscillator and set the RFCLK frequency to
     * the desired system clock frequency defined in SYSTEM_CLK_HZ.
     * Check if actual RFCLK frequency does not equal SYSTEM_CLK_HZ
     */
    if (Sys_Clocks_XTALFreqConfig(SYSTEM_CLK_HZ) != SYSTEM_CLK_HZ)
    {
        /* Wait for watchdog reset! */
        __WFI();
    }

    /* Switch to (divided 48 MHz) oscillator clock, and update the
     * SystemCoreClock global variable. */
    Sys_Clocks_SystemClkConfig(SYSCLK_CLKSRC_RFCLK);

    /* Configure clock dividers */
    Sys_Clocks_DividerConfig(UART_CLK_HZ, SENSOR_CLK_HZ, USER_CLK_HZ);

    /* Configure the low-power clock used by BLE sleep scheduling */
    Sys_LPClock_Init();
}

/* ----------------------------------------------------------------------------
 * Public Function Definitions
 * ------------------------------------------------------------------------- */

void App_DisableInterrupts(void)
{
    __set_PRIMASK(PRIMASK_DISABLE_INTERRUPTS);
    __set_FAULTMASK(FAULTMASK_DISABLE_INTERRUPTS);
    Sys_NVIC_DisableAllInt();
    Sys_NVIC_ClearAllPendingInt();
}

void App_EnableInterrupts(void)
{
    NVIC_ClearPendingIRQ(WAKEUP_IRQn);
    NVIC_EnableIRQ(WAKEUP_IRQn);

    __set_PRIMASK(PRIMASK_ENABLE_INTERRUPTS);
    __set_FAULTMASK(FAULTMASK_ENABLE_INTERRUPTS);
}

void App_GPIO3InterruptEnable(void)
{
    App_GPIO3InterruptConfigure();
    NVIC_ClearPendingIRQ(GPIO3_IRQn);
    NVIC_EnableIRQ(GPIO3_IRQn);
    gpio3_interrupt_enabled = true;
    gpio3_interrupt_restore_pending = false;
}

void App_GPIO3InterruptDisable(void)
{
    gpio3_interrupt_restore_pending =
        gpio3_interrupt_restore_pending || gpio3_interrupt_enabled;
    NVIC_DisableIRQ(GPIO3_IRQn);
    NVIC_ClearPendingIRQ(GPIO3_IRQn);
    Sys_GPIO_IntConfig(
        BUTTON_GPIO,
        GPIO_EVENT_NONE,
        GPIO_DEBOUNCE_SLOWCLK_DIV1024,
        BUTTON_DEBOUNCE_COUNT
    );
    gpio3_interrupt_enabled = false;
}

void App_GPIO3InterruptRestore(void)
{
    if (gpio3_interrupt_restore_pending)
    {
        App_GPIO3InterruptEnable();
    }
}

uint32_t App_DeviceInit(void)
{
    /* Debug Catch Mode
     * If DEBUG_CATCH_GPIO is low, enter Debug Catch Mode which holds the
     * program execution in a while loop to make it easier to connect to the
     * debugger. We suggest retaining this feature during development. */
    SYS_GPIO_CONFIG(
        DEBUG_CATCH_GPIO,
        (GPIO_MODE_GPIO_IN | GPIO_LPF_DISABLE | GPIO_STRONG_PULL_UP | GPIO_6X_DRIVE)
    );

    while ((Sys_GPIO_Read(DEBUG_CATCH_GPIO)) == 0)
    {
        SYS_WATCHDOG_REFRESH();
    }

    /* Load default trim values. */
    uint32_t trim_error = SYS_TRIM_LOAD_DEFAULT();

    if ((trim_error & ERROR_INVALID_CRC) ||
        (trim_error & ERROR_BG_INVALID))
    {
        while(1)
        {
            /* Critical trim errors detected, halt program, put
             * core in low power state to conserve power. */
            __WFI();
        }
    }

    /* Set the VCC voltage regulator to buck converter or LDO mode */
    Sys_Power_SetVCCRegulator(VCC_BUCK_ENABLE);

#if VCC_BUCK_ENABLE
    /* Set the inductor charge current (ICH_TRIM) for optimum RF performance */
    Sys_ACS_WriteRegister(
        &ACS->VCC_CTRL,
        ((ACS->VCC_CTRL & (~ACS_VCC_CTRL_ICH_TRIM_Mask)) | VCC_ICHTRIM_DEFAULT)
    );
#endif /* if VCC_BUCK_ENABLE */

    /* Configure and initialize system clock */
    App_ClockConfig();

    /* Load custom trim values */
    uint32_t custom_trim_error __attribute__((unused)) = SYS_TRIM_LOAD_CUSTOM();

    /* Clear reset flags */
    RESET->DIG_STATUS = DIG_STATUS_CLEAR_FLAGS;
    Sys_ACS_WriteRegister(&ACS->RESET_STATUS, RESET_STATUS_CLEAR_FLAGS);

    /* Return the trim error code */
    return trim_error;
}

void App_GPIOInit(void)
{
    /* Reset the GPIOs to the default state to minimize the leakage current
     * from GPIO pins */
    for (uint8_t i = 0; i < GPIO_PAD_COUNT; i++)
    {
        SYS_GPIO_CONFIG(i, (GPIO_MODE_DISABLE | GPIO_WEAK_PULL_UP
                           | GPIO_LPF_DISABLE | GPIO_6X_DRIVE));
    }

    /* Disable JTAG TDI, TDO, and TRST connections to GPIO 2, 3, and 4.
     * Disabling these frees up those GPIOs to be used by the application for
     * other purposes. */
    GPIO->JTAG_SW_PAD_CFG &= ~(CM33_JTAG_DATA_ENABLED | CM33_JTAG_TRST_ENABLED);

    /* Configure the GPIO used for the LED indicating the application state */
    SYS_GPIO_CONFIG(BLE_CONN_STATE_LED_GPIO, GPIO_MODE_GPIO_OUT | GPIO_6X_DRIVE);
    Sys_GPIO_Set_Low(BLE_CONN_STATE_LED_GPIO);
    SYS_GPIO_CONFIG(USER_LED_GPIO, GPIO_MODE_GPIO_OUT | GPIO_6X_DRIVE);
    Sys_GPIO_Set_High(USER_LED_GPIO);
    SYS_GPIO_CONFIG(V_SEL_GPIO, GPIO_MODE_GPIO_OUT | GPIO_6X_DRIVE);
    Sys_GPIO_Set_Low(V_SEL_GPIO);


    /* Configure the interrupt for the button */
    SYS_GPIO_CONFIG(BUTTON_GPIO, GPIO_STRONG_PULL_UP | GPIO_MODE_GPIO_IN);
    App_GPIO3InterruptEnable();
}

static void App_GPIO3InterruptConfigure(void)
{
    Sys_GPIO_IntConfig(
        BUTTON_GPIO,
        BUTTON_INTERRUPT_SRC | GPIO_DEBOUNCE_ENABLE | GPIO_EVENT_TRANSITION,
        GPIO_DEBOUNCE_SLOWCLK_DIV1024,
        BUTTON_DEBOUNCE_COUNT
    );
}

void App_SWMTraceInit(void)
{
#if SWMTRACE_ENABLE
    /* Set the desired swmTrace configuration */
    uint32_t traceOptions[] = {
        SWM_LOG_LEVEL_INFO,                 /* In all cases log info messages */
        SWM_UART_RX_PIN | SWM_UART_RX_GPIO, /* Set RX pin for cases when using UART */
        SWM_UART_TX_PIN | SWM_UART_TX_GPIO, /* Set TX pin for cases when using UART */
        SWM_UART_RX_ENABLE,                 /* Enable the UART RX Interrupts */
        SWM_UART_BAUD_RATE | SWM_UART_BAUD  /* Set Baud rate */
    };

    swmTrace_init(traceOptions, (sizeof(traceOptions) / sizeof(traceOptions[0])));
#endif /* if SWMTRACE_ENABLE */
}

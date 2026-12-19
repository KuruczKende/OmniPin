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
 * @brief   Power Mode Test Application Initialization Source Code
 *
 */

#include "app.h"
#include <lowpower_clock.h>


/**
 * @brief      Configures GPIOs to be used for test
 */
void App_GPIO_Config(void)
{
    /* Disable JTAG TDI, TDO, and TRST connections to GPIO 2, 3, and 4 */
    GPIO->JTAG_SW_PAD_CFG &= ~(CM33_JTAG_DATA_ENABLED | CM33_JTAG_TRST_ENABLED);

    /* Configure POWER_MODE_GPIO */
    SYS_GPIO_CONFIG(POWER_MODE_GPIO, (GPIO_6X_DRIVE | GPIO_LPF_DISABLE |
                                      GPIO_WEAK_PULL_UP | GPIO_MODE_GPIO_OUT));

    /* Clear power mode GPIO to indicate run mode */
    Sys_GPIO_Set_Low(POWER_MODE_GPIO);


    /* Configure VSW_EN_GPIO */
    SYS_GPIO_CONFIG(VSEL_GPIO, (GPIO_6X_DRIVE | GPIO_LPF_DISABLE |
                                  GPIO_NO_PULL | GPIO_MODE_GPIO_OUT));

    /* Enable peripheria voltage to indicate run mode */
    Sys_GPIO_Set_High(VSEL_GPIO);
    //Sys_GPIO_Set_Low(VSEL_GPIO);

    /* Configure VSW_EN_GPIO */
    SYS_GPIO_CONFIG(VSW_EN_GPIO, (GPIO_6X_DRIVE | GPIO_LPF_DISABLE |
                                  GPIO_NO_PULL | GPIO_MODE_GPIO_OUT));

    /* Enable peripheria voltage to indicate run mode */
    Sys_GPIO_Set_High(VSW_EN_GPIO);
    //Sys_GPIO_Set_Low(VSW_EN_GPIO);

    /* Configure WAKEUP_ACTIVITY_GPIO */
    SYS_GPIO_CONFIG(WAKEUP_ACTIVITY_GPIO, (GPIO_6X_DRIVE | GPIO_LPF_DISABLE |
                                           GPIO_WEAK_PULL_UP | GPIO_MODE_GPIO_OUT));

    /* Configure WAKEUP_ACTIVITY_RTC ALARM */
    SYS_GPIO_CONFIG(WAKEUP_ACTIVITY_RTC, (GPIO_6X_DRIVE | GPIO_LPF_DISABLE |
                                          GPIO_WEAK_PULL_UP | GPIO_MODE_GPIO_OUT));

}

void DeviceInit(void)
{
	/* Debug Catch Mode
	 * If DEBUG_CATCH_GPIO is low, enter Debug Catch Mode which holds the program execution in a
	 * while loop to make it easier to connect to the debugger.
	 * We suggest retaining this feature during development.
	 */
    SYS_GPIO_CONFIG(DEBUG_CATCH_GPIO, (GPIO_MODE_GPIO_IN | GPIO_LPF_DISABLE |
                                       GPIO_NO_PULL  | GPIO_6X_DRIVE));
    SYS_GPIO_CONFIG(0, (GPIO_MODE_GPIO_IN | GPIO_LPF_DISABLE |
                                       GPIO_STRONG_PULL_UP  | GPIO_6X_DRIVE));

    while(((Sys_GPIO_Read(DEBUG_CATCH_GPIO)) == 1)||((Sys_GPIO_Read(0)) == 0))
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

    /* Reset the GPIOs to the default state to minimize the leakage current
     * from GPIO pins */
    for (uint8_t i = 0; i < GPIO_PAD_COUNT; i++)
    {
        SYS_GPIO_CONFIG(i, (GPIO_MODE_DISABLE | GPIO_WEAK_PULL_UP
                           | GPIO_LPF_DISABLE | GPIO_6X_DRIVE));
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
    App_Clock_Config();

    /* Load custom trim values */
    uint32_t custom_trim_error __attribute__((unused)) = SYS_TRIM_LOAD_CUSTOM();

#if DEBUG_SLEEP_GPIO
    /* Configure GPIOs */
    App_GPIO_Config();
#endif


#ifdef VOLTAGES_VERIFY

    /* Hold here to verify voltages */
    while (true)
    {
        SYS_WATCHDOG_REFRESH();
    }
#endif    /* ifdef VOLTAGES_VERIFY */

#if (CHARGE_PUMP_CFG == CHARGE_PUMP_ENABLE)
    Sys_ACS_WriteRegister(&ACS->VDDCP_CTRL, VDDCP_CPCLK_4KHZ | VDDCP_PTRIM_4MA | VDDCP_READY | VDDCP_COMP_ENABLED);
    Sys_ACS_WriteRegister(&ACS->SLEEP_MODE_CFG, ACS->SLEEP_MODE_CFG & ~VDDCP_ENABLE_IN_SLEEP);
#endif
#if (CHARGE_PUMP_CFG == CHARGE_PUMP_ALWAYS_ENABLE)
    Sys_ACS_WriteRegister(&ACS->VDDCP_CTRL, VDDCP_CPCLK_4KHZ | VDDCP_PTRIM_4MA | VDDCP_READY | VDDCP_COMP_ENABLED);
    Sys_ACS_WriteRegister(&ACS->SLEEP_MODE_CFG, VCC_ENABLE_IN_SLEEP | VDDCP_ENABLE_IN_SLEEP);
#endif

    /* If applicable, power down the following blocks to lower the power    */
    /* consumption. For details, see the Power Reduction Defines in app.h.  */
#if SENSOR_POWER_DISABLE
    Sys_Sensor_Disable();
#endif  /* if SENSOR_POWER_DISABLE */
#if CC312_POWER_DISABLE
    Sys_Power_CC312_Disable();
#endif  /* if CC312_POWER_DISABLE */
#if (ACS_PWM_ENABLE == 1)
    if (RTC_CLK_SRC == RTC_CLK_SRC_STANDBY_CLK)
    {
        /* Configure the ACS-PWM and it runs on 32,768 Hz*/
        ACS_PWM_Init();
    }
#endif /* ACS_PWM_ENABLE */

    /* Enable the wakeup source configuration */
    Wakeup_Source_Config();

    /* Sleep Initialization for Power Mode */
    App_Sleep_Initialization();

    /* Clear reset flags */
    RESET->DIG_STATUS = ACS_RESET_FLAG_CLEAR |
                        CM33_SW_RESET_FLAG_CLEAR |
                        WATCHDOG_RESET_FLAG_CLEAR |
                        LOCKUP_FLAG_CLEAR |
                        DEU_RESET_FLAG_CLEAR;
    Sys_ACS_WriteRegister(&ACS->RESET_STATUS,
                            POR_RESET_FLAG_CLEAR |
                            PAD_RESET_FLAG_CLEAR |
                            BG_VREF_RESET_FLAG_CLEAR |
                            VDDC_RESET_FLAG_CLEAR |
                            VDDM_RESET_FLAG_CLEAR |
                            VDDFLASH_RESET_FLAG_CLEAR |
                            CLK_DET_RESET_FLAG_CLEAR |
                            TIMEOUT_RESET_FLAG_CLEAR |
                            WRONG_STATE_RESET_FLAG_CLEAR |
                            CCAO_REBOOT_RESET_FLAG_CLEAR);
}


void DisableAppInterrupts(void)
{
    __set_PRIMASK(PRIMASK_DISABLE_INTERRUPTS);
    __set_FAULTMASK(FAULTMASK_DISABLE_INTERRUPTS);
    Sys_NVIC_DisableAllInt();
    Sys_NVIC_ClearAllPendingInt();
}

void EnableAppInterrupts(void)
{
    __set_FAULTMASK(FAULTMASK_ENABLE_INTERRUPTS);
    __set_PRIMASK(PRIMASK_ENABLE_INTERRUPTS);
}

/**
 * @brief Initializes System Clock
 */
void App_Clock_Config(void)
{
    /*
     * Configure the 48 MHz XTAL oscillator and set the RFCLK frequency to
     * the desired system clock frequency defined in SYSTEM_CLK.
     * Check if actual RFCLK frequency does not equal SYSTEM_CLK
     */
    if (Sys_Clocks_XTALFreqConfig(SYSTEM_CLK) != SYSTEM_CLK)
    {
        /* Wait for watchdog reset! */
        __WFI();
    }

    /* Switch to (divided 48 MHz) oscillator clock, and update the
     * SystemCoreClock global variable. */
    Sys_Clocks_SystemClkConfig(SYSCLK_CLKSRC_RFCLK);

    /* Configure clock dividers */
    Sys_Clocks_DividerConfig(UART_CLK, SENSOR_CLK, USER_CLK);

    /* Enable standby clock that will be used as a clock source for RTC,
     * or BB Lower Power Timer, or Sensor Interface */
#if (WAKEUP_SRC_RTC_ALARM_EN || WAKEUP_SRC_BB_EN || WAKEUP_SRC_PC_FIFO_EN || \
     WAKEUP_SRC_PC_THRESHOLD_EN || WAKEUP_SRC_SAR_ADC_FIFO_EN || WAKEUP_SRC_SAR_ADC_THRESHOLD_EN )

    /* Configure and initialize the system low-power clock */
    Sys_LPClock_Init();

#endif
}

void App_Sleep_Initialization(void)
{
    /* Note: app_lowpower_mode_cfg is defined in the PowerModes library and
     * made available for applications to modify and use as required. */

    /* Set the power mode & retention level used for the application */
#if SLEEP_MODE_TEST == SLEEP_MODE_TEST_CORE_RETENTION
    app_lowpower_mode_cfg.power_mode = SLEEP_MODE;
    app_lowpower_mode_cfg.retention_type = CORE_RETENTION;
    app_lowpower_mode_cfg.vddret_ctrl.vddc_ret_en = VDDC_RETENTION_ENABLE;
#elif SLEEP_MODE_TEST == SLEEP_MODE_TEST_MEMORY_RETENTION
    app_lowpower_mode_cfg.power_mode = SLEEP_MODE;
    app_lowpower_mode_cfg.retention_type = MEMORY_RETENTION;
    app_lowpower_mode_cfg.vddret_ctrl.vddc_ret_en = VDDC_RETENTION_DISABLE;
#elif SLEEP_MODE_TEST == SLEEP_MODE_TEST_NO_RETENTION
    app_lowpower_mode_cfg.power_mode = SLEEP_MODE;
    app_lowpower_mode_cfg.retention_type = NO_RETENTION;
    app_lowpower_mode_cfg.vddret_ctrl.vddc_ret_en = VDDC_RETENTION_DISABLE;
#endif

#if DEBUG_SLEEP_GPIO
    app_lowpower_mode_cfg.p_restore_peripherals = App_GPIO_Config;
#else
    app_lowpower_mode_cfg.p_restore_peripherals = NULL;
#endif


    /* Wakeup Configuration */
    app_lowpower_mode_cfg.wakeup_cfg = WAKEUP_DELAY_2
#if (WAKEUP_SRC_SAR_ADC_FIFO_EN || WAKEUP_SRC_PC_FIFO_EN)
                                     | WAKEUP_FIFO_ENABLE
#endif
#if GPIO_WAKEUP_PIN == 0
                                     | WAKEUP_GPIO0_ENABLE
                                     | WAKEUP_GPIO0_RISING;
#elif GPIO_WAKEUP_PIN == 1
                                     | WAKEUP_GPIO1_ENABLE
                                     | WAKEUP_GPIO1_RISING;
#elif GPIO_WAKEUP_PIN == 2
                                     | WAKEUP_GPIO2_ENABLE
                                     | WAKEUP_GPIO2_RISING;
#else
                                     | WAKEUP_GPIO3_ENABLE
                                     | WAKEUP_GPIO3_RISING;
#endif


    /* Clock Configuration for Run Mode */
    app_lowpower_mode_cfg.clock_cfg.sensorclk_freq = SENSOR_CLK;
    app_lowpower_mode_cfg.clock_cfg.systemclk_freq = SYSTEM_CLK;
    app_lowpower_mode_cfg.clock_cfg.uartclk_freq = UART_CLK;
    app_lowpower_mode_cfg.clock_cfg.userclk_freq = USER_CLK;

#if WAKEUP_SRC_BB_EN
    /* Enable VDDT Baseband Timer if BLE is Present */
    app_lowpower_mode_cfg.vddret_ctrl.vddt_ret = VDDTRETENTION_ENABLE;
#else
    app_lowpower_mode_cfg.vddret_ctrl.vddt_ret = VDDTRETENTION_DISABLE;
#endif

    /* Ble functionality is present in this application */
    app_lowpower_mode_cfg.ble_present_flag = POWER_MODES_BLE_NOT_PRESENT;

    /* Boot Configuration */
#if SLEEP_MODE_TEST == SLEEP_MODE_TEST_MEMORY_RETENTION

    app_lowpower_mode_cfg.boot_cfg = BOOT_CUSTOM
                                   | BOOT_PWR_CAL_BYPASS_ENABLE
                                   | BOOT_ROT_BYPASS_ENABLE;

    /* Application will resume from this address after wakeup from BOOT_CUSTOM
     * with memory retention */
    app_lowpower_mode_cfg.p_app_resume = Main_Loop;

#elif SLEEP_MODE_TEST == SLEEP_MODE_TEST_CORE_RETENTION
    app_lowpower_mode_cfg.boot_cfg = BOOT_FLASH_XTAL_DEFAULT_TRIM
                                   | BOOT_PWR_CAL_BYPASS_ENABLE
                                   | BOOT_ROT_BYPASS_ENABLE;

#elif SLEEP_MODE_TEST == SLEEP_MODE_TEST_NO_RETENTION
    app_lowpower_mode_cfg.boot_cfg = BOOT_FLASH_XTAL_DEFAULT_TRIM
                                   | BOOT_PWR_CAL_BYPASS_ENABLE
                                   | BOOT_ROT_BYPASS_ENABLE;
#endif

    /* Initialize the wakeup configuration */
    Sys_PowerModes_SetWakeupConfig(app_lowpower_mode_cfg.wakeup_cfg);
}

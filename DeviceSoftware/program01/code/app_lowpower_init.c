#include <hw.h>

#include "app_init.h"
#include "app_lowpower_init.h"

void App_LowPower_Init(
    AppResumeAddress_t p_app_addr,
    AppPeripheralFunc_t p_save_peripherals,
    AppPeripheralFunc_t p_restore_peripherals
)
{
    app_lowpower_mode_cfg.power_mode = SLEEP_MODE;
    app_lowpower_mode_cfg.retention_type = MEMORY_RETENTION;
    app_lowpower_mode_cfg.vddret_ctrl.vddc_ret_en = VDDC_RETENTION_DISABLE;
    app_lowpower_mode_cfg.p_save_peripherals = p_save_peripherals;
    app_lowpower_mode_cfg.p_restore_peripherals = p_restore_peripherals;
    app_lowpower_mode_cfg.dma_channel_rf = 0;
    app_lowpower_mode_cfg.wakeup_cfg = WAKEUP_DELAY_2;

    app_lowpower_mode_cfg.clock_cfg.sensorclk_freq = SENSOR_CLK_HZ;
    app_lowpower_mode_cfg.clock_cfg.systemclk_freq = SYSTEM_CLK_HZ;
    app_lowpower_mode_cfg.clock_cfg.uartclk_freq = UART_CLK_HZ;
    app_lowpower_mode_cfg.clock_cfg.userclk_freq = USER_CLK_HZ;

    app_lowpower_mode_cfg.vddret_ctrl.vddt_ret = VDDTRETENTION_ENABLE;
    app_lowpower_mode_cfg.ble_present_flag = POWER_MODES_BLE_PRESENT;
    app_lowpower_mode_cfg.p_app_resume = p_app_addr;
    app_lowpower_mode_cfg.boot_cfg = BOOT_CUSTOM;

    Sys_PowerModes_SetWakeupConfig(app_lowpower_mode_cfg.wakeup_cfg);
}

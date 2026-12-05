#include <ble_abstraction.h>
#include <hw.h>
#include <lowpower_clock.h>

#include "app.h"
#include "app_init.h"
#include "app_lowpower_handler.h"
#include "app_lowpower_init.h"

static uint32_t gpio_cfg[GPIO_PAD_COUNT];
static uint32_t gpio_output;
static uint32_t gpio_jtag_sw_pad_cfg;
static uint32_t lsad_cfg;
static uint32_t lsad_input_sel[LSAD_CH_NUM];

void App_LowPower_SavePeripheralStates(void)
{
    App_GPIO3InterruptDisable();

    for (uint8_t i = 0; i < GPIO_PAD_COUNT; i++)
    {
        gpio_cfg[i] = GPIO->CFG[i];
    }
    gpio_output = GPIO->OUTPUT_DATA;
    gpio_jtag_sw_pad_cfg = GPIO->JTAG_SW_PAD_CFG;

    for (uint8_t i = 0; i < LSAD_CH_NUM; i++)
    {
        lsad_input_sel[i] = LSAD->INPUT_SEL[i];
    }
    lsad_cfg = LSAD->CFG;
}

void App_LowPower_RestorePeripheralStates(void)
{
    for (uint8_t i = 0; i < GPIO_PAD_COUNT; i++)
    {
        GPIO->CFG[i] = gpio_cfg[i];
    }
    GPIO->OUTPUT_DATA = gpio_output;
    GPIO->JTAG_SW_PAD_CFG = gpio_jtag_sw_pad_cfg;

    for (uint8_t i = 0; i < LSAD_CH_NUM; i++)
    {
        LSAD->INPUT_SEL[i] = lsad_input_sel[i];
    }
    LSAD->CFG = lsad_cfg;

    App_GPIO3InterruptRestore();
    App_SWMTraceInit();
}

void App_LowPower_SleepCheck(void)
{
    struct ble_sleep_api_param_tag sleep_params =
    {
        .app_sleep_request = 1,
        .max_sleep_duration = APP_MAX_SLEEP_DURATION,
        .min_sleep_duration = APP_MIN_SLEEP_DURATION
    };

    if (!swmTrace_txInProgress() && LPClock_state == LPCLOCK_READY)
    {
        GLOBAL_INT_DISABLE();

        switch (BLE_Baseband_Sleep(&sleep_params))
        {
            case RWIP_DEEP_SLEEP:
                Sys_PowerModes_EnterPowerMode(&app_lowpower_mode_cfg);
                break;

            case RWIP_CPU_SLEEP:
                __WFI();
                break;

            case RWIP_ACTIVE:
            default:
                break;
        }

        GLOBAL_INT_RESTORE();
    }
    else
    {
        __WFI();
    }
}

void WAKEUP_IRQHandler(void)
{
    SYS_WATCHDOG_REFRESH();

#if (LPCLOCK_SRC == LPCLOCK_SRC_RC32K) && (LPCLOCK_DYNAMIC_UPDATE_ENABLED)
    Sys_LPClock_StartRecalibration(LPCLOCK_TIMED_RECALIBRATION);
#endif

    if (ACS->WAKEUP_CTRL & WAKEUP_BB_TIMER_EVENT_SET)
    {
        WAKEUP_BB_TIMER_FLAG_CLEAR();
    }
}

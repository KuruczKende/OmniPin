#ifndef APP_LOWPOWER_INIT_H
#define APP_LOWPOWER_INIT_H

#include <power_modes.h>

#ifdef __cplusplus
extern "C"
{
#endif

void App_LowPower_Init(
    AppResumeAddress_t p_app_addr,
    AppPeripheralFunc_t p_save_peripherals,
    AppPeripheralFunc_t p_restore_peripherals
);

#ifdef __cplusplus
}
#endif

#endif

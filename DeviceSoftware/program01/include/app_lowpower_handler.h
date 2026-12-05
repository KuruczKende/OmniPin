#ifndef APP_LOWPOWER_HANDLER_H
#define APP_LOWPOWER_HANDLER_H

#ifdef __cplusplus
extern "C"
{
#endif

void App_LowPower_SavePeripheralStates(void);
void App_LowPower_RestorePeripheralStates(void);
void App_LowPower_SleepCheck(void);

#ifdef __cplusplus
}
#endif

#endif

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
 * @file    wakeup_source_config.c
 * @brief   Wakeup source configuration file
 *
 */

#include "app.h"
#include "wakeup_source_config.h"
#include "rtc.h"
#include "sensor.h"
#include <lowpower_clock.h>

/*
 * Multiplication factor for calculating voltage from SAR-ADC. The value
 * calculated from the weight gain compensation register is stored here.
 *
 * Call to Sys_Calibrate_SARADC initializes the value of gain_correction.
 * If Sys_Calibrate_SARADC isn't called before gain_correction is used,
 * the voltage value reported by function like SAR_Pre_Select_GPIO would be
 * an uncalibrated value.
 */
static float gain_correction = 1.0f/16384;

/**
 * @brief    Configure selected wake up source and enable associated interrupts
 */
void Wakeup_Source_Config(void)
{
    if ((WAKEUP_SRC_FLAG_BIT_SET << WAKEUP_SRC_RTC_ALARM) & WAKEUP_SRC_EN_MSK)
    {
        /* Configure and enable RTC ALARM */
        RTC_ALARM_Init(RTC_ALARM_DURATION);
    }

    if ((WAKEUP_SRC_FLAG_BIT_SET << WAKEUP_SRC_BB) & WAKEUP_SRC_EN_MSK)
    {
        /* Configure and enable BB Timer wakeup source */
        BB_Timer_Init();
    }

    if ((WAKEUP_SRC_FLAG_BIT_SET << WAKEUP_SRC_PC_FIFO) & WAKEUP_SRC_EN_MSK)
    {
        /* Configure and enable Pulse Counter accumulation in Smart Sense
         * mode, wakeup when FIFO full. */
        PC_FIFO_Init();
    }

    if ((WAKEUP_SRC_FLAG_BIT_SET << WAKEUP_SRC_PC_THRESHOLD) & WAKEUP_SRC_EN_MSK)
    {
        /* Configure and enable Pulse Counter threshold wakeup source in
         * Smart Sense mode. */
        PC_Threshold_Init();
    }

    if ((WAKEUP_SRC_FLAG_BIT_SET << WAKEUP_SRC_SAR_ADC_FIFO) & WAKEUP_SRC_EN_MSK)
    {
        /* Configure and enable ADC FIFO in Smart Sense mode.
         * Wakeup when FIFO is full. */
        SAR_ADC_FIFO_Init();
    }

    if ((WAKEUP_SRC_FLAG_BIT_SET << WAKEUP_SRC_SAR_ADC_THRESHOLD) & WAKEUP_SRC_EN_MSK)
    {
        /* Configure and enable ADC in Smart Sense mode.
         * Wakeup when ADC threshold limit is reached. */
        SAR_ADC_Threshold_Init();
    }

    if ((WAKEUP_SRC_FLAG_BIT_SET << WAKEUP_SRC_GPIO) & WAKEUP_SRC_EN_MSK)
    {
        /* Configure and enable GPIO wakeup source */
        GPIO_Wakeup_Init();
    }

    /* Clear all wakeup flags */
    WAKEUP_ALL_FLAGS_CLEAR();

    /* Clear NVIC WAKEUP_IRQn interrupt */
    NVIC_ClearPendingIRQ(WAKEUP_IRQn);

    /* Enable the Wakeup interrupt */
    NVIC_EnableIRQ(WAKEUP_IRQn);
}

/**
 * @brief       Configure and enable RTC ALARM event
 */
void RTC_ALARM_Init(uint32_t alarm_duration)
{
    /* Configure and enable clock source for RTC */
    RTC_ClockSource_Init();

    /* Disable RTC, RTC ALARM event, RTC CLOCK event */
    Sys_RTC_Config(RTC_CLK_SRC, (RTC_DISABLE | RTC_DISABLE_ALARM_EVENT |
                                 RTC_DISABLE_CLOCK_EVENT));

    /* Reset the RTC Timer (prescale and counter) */
    Sys_RTC_Config(RTC_CLK_SRC, RTC_RESET);

    /* Set RTC ALARM counter threshold */
    Sys_RTC_Count_Threshold(alarm_duration);

    /* Set RTC clock source
     * Enable RTC, enable RTC ALARM event, disable RTC CLOCK event */
    Sys_RTC_Config(RTC_CLK_SRC, (RTC_ENABLE | RTC_ENABLE_ALARM_EVENT |
                                 RTC_DISABLE_CLOCK_EVENT));

    /* Clear sticky wakeup RTC alarm flag */
    WAKEUP_RTC_ALARM_FLAG_CLEAR();
}

/**
 * @brief Configure and enable clock source for RTC
 */
void RTC_ClockSource_Init(void)
{
    if (RTC_CLK_SRC == RTC_CLK_SRC_STANDBY_CLK)
    {
        /* Configure and initialize the system low-power clock */
        Sys_LPClock_Init();
    }
    else if (RTC_CLK_SRC == RTC_CLK_SRC_GPIO3)
    {
        /* Configure GPIO3 as an input pin */
        SYS_GPIO_CONFIG(GPIO3, GPIO_MODE_INPUT);
    }
}

/**
 * @brief Configure BB Timer before enabling BLE sleep mode interrupt.
 */
void BB_Timer_Init(void)
{
    /* Enable the baseband controller clocks generation
     * Configure the internal baseband controller clock divider */
    BBIF->CTRL = BB_CLK_ENABLE | BBCLK_DIVIDER_8;

    /* Set BB timer reset bit */
    Sys_ACS_WriteRegister(&ACS->BB_TIMER_CTRL, BB_TIMER_RESET);

    /* Reset the complete system at 0 */
    BB->RWBBCNTL = MASTER_SOFT_RST_1 | MASTER_TGSOFT_RST_1 | RADIOCNTL_SOFT_RST_1;

    /* Set BB timer not reset bit */
    Sys_ACS_WriteRegister(&ACS->BB_TIMER_CTRL, BB_TIMER_NRESET);

    /* Wait a few low power clocks to have BB timer reset and ready */
    Sys_Delay(SystemCoreClock / 10000);

    /* BB sleep time (number of low power clock cycles)
     * Notes:
     *   - Low power clock frequency = 32768 Hz
     *   - 0xFFFF => 2* 32768 => 2s */
    BB->DEEPSLWKUP = BB_DEEP_SLEEP_TIME;

    /* Define the time in low power clock cycles allowed for stabilization */
    BB->ENBPRESET = (TWOSC_VALUE << BB_ENBPRESET_TWOSC_Pos) | (TWRM_VALUE << BB_ENBPRESET_TWRM_Pos);

    /* Configure BB sleep control register
     * Allow to disable high frequency crystal oscillator
     * Request RW-BLE core to switch in sleep mode
     * Allow to disable radio */
    BB->DEEPSLCNTL = OSC_SLEEP_EN_1 | DEEP_SLEEP_ON_1 | RADIO_SLEEP_EN_1;

    /* Wait until the status bits OSC_EN and RADIO_EN of the BBIF_STATUS
     * register are reset, so indicating that the baseband low power timer is
     * in sleep mode and properly isolated.*/
    while ((BBIF->STATUS & OSC_ENABLED) != OSC_DISABLED);
    while ((BBIF->STATUS & RF_ENABLED) != RF_DISABLED);

    /* Delay for timer NRESET to be effective */
    while ((BBIF->STATUS & LOW_POWER_CLK) != LOW_POWER_CLK);

    NVIC_EnableIRQ(BLE_SLP_IRQn);
}

/**
 * @brief Configure PC FIFO Interrupts
 */
void PC_FIFO_Init(void)
{
    /* Enable Sensor Interface */
    Sys_Sensor_Enable();

    /* Reset the Sensor interface (SAR and Pulse Counter) */
    Sys_Sensor_TimerReset();

    /* Configure sensor pulse count state */
    Sys_Sensor_PulseCountConfig((PULSE_COUNTER_SRC_SEL |
                                 ((uint32_t)(0x1U << SENSOR_PC_CFG_COUNT_INT_Pos))),
                                SENSOR_CLK_STANDBY);

    /* Configure sensor delay clocks and length */
    Sys_Sensor_DelayConfig(((uint16_t)(0x3FFU << SENSOR_CFG_DLY_SHORT_Pos)) |
                           DLY_DIV_ENABLED_SHORT |
                           DLY_USED_SHORT);

    /* Configure data storage settings */
    Sys_Sensor_StorageConfig(SENSOR_SUMMATION_ENABLED,
                             ((uint32_t)(0x4U << SENSOR_PROCESSING_NBR_SAMPLES_Pos)),
                             SENSOR_THRESHOLD_MIN_DISABLED,
                             SENSOR_THRESHOLD_MAX_DISABLED,
                             SENSOR_FIFO_STORE_ENABLED,
                             SENSOR_FIFO_SIZE1,
                             (FIFO_RX_DMA_DISABLED | FIFO_RX_INT_ENABLED));

    /* Read FIFO ADC data to reset the FIFO */
    SensorFIFO_Reset((uint8_t)SENSOR_FIFO_SIZE1);

    /* Clear sticky wake up FIFO FULL flag */
    WAKEUP_FIFO_FULL_FLAG_CLEAR();

    /* Enable wakeup on FIFO FULL */
    Sys_ACS_WriteRegister(&ACS->WAKEUP_CFG, ACS->WAKEUP_CFG | (WAKEUP_DELAY_2 | WAKEUP_FIFO_ENABLE));

    /* Enable the sensor */
    Sys_Sensor_Enable();
}

/**
 * @brief    Configure PC Threshold Interrupts
 */
void PC_Threshold_Init(void)
{
    uint32_t threshold_max = 0;
    uint32_t threshold_min = 0;

    /* Enable Sensor Interface */
    Sys_Sensor_Enable();

    /* Reset the Sensor interface (SAR and Pulse Counter) */
    Sys_Sensor_TimerReset();

    /* Configure sensor pulse count state */
    Sys_Sensor_PulseCountConfig((PULSE_COUNTER_SRC_SEL |
                                 ((uint32_t)(0x1FU << SENSOR_PC_CFG_COUNT_INT_Pos))),
                                SENSOR_CLK_STANDBY);

    /* Configure sensor delay clocks and length */
    Sys_Sensor_DelayConfig(((uint16_t)(0x7FU << SENSOR_CFG_DLY_SHORT_Pos)) |
                           DLY_DIV_ENABLED_SHORT |
                           DLY_USED_SHORT);

    /* Set Threshold */
    if (PC_THRESHOLD_VALUE == TEST_SENSOR_THRESHOLD_MIN)
    {
        threshold_max &= ~SENSOR_THRESHOLD_MAX_ENABLED;
        threshold_min = SENSOR_THRESHOLD_MIN_ENABLED |
                        ((uint32_t)(0xFFU << SENSOR_THRESHOLD_MIN_THRESHOLD_MIN_Pos));
    }
    else if (PC_THRESHOLD_VALUE == TEST_SENSOR_THRESHOLD_MAX)
    {
        threshold_min &= ~SENSOR_THRESHOLD_MIN_ENABLED;
        threshold_max = SENSOR_THRESHOLD_MAX_ENABLED |
                        ((uint32_t)(0xFFU << SENSOR_THRESHOLD_MAX_THRESHOLD_MAX_Pos));
    }

    /* Configure data storage settings */
    Sys_Sensor_StorageConfig(SENSOR_SUMMATION_DISABLED,
                             NBR_SAMPLES_VALUE,
                             threshold_min,
                             threshold_max,
                             SENSOR_FIFO_STORE_ENABLED,
                             FIFO_SIZE_VALUE,
                             (FIFO_RX_DMA_DISABLED | FIFO_RX_INT_DISABLED));

    /* Read FIFO ADC data to reset the FIFO */
    SensorFIFO_Reset((uint8_t)FIFO_SIZE_VALUE);

    /* Clear sticky wake up THRESHOLD FULL flag */
    WAKEUP_THRESHOLD_FULL_FLAG_CLEAR();

    /* Enable wakeup on Threshold */
    Sys_ACS_WriteRegister(&ACS->WAKEUP_CFG, ACS->WAKEUP_CFG | WAKEUP_DELAY_2);

    /* Enable the sensor */
    Sys_Sensor_Enable();
}

/**
 * @brief        Pre selection of GPIO as SAR ADC source.
 */
float SAR_Pre_Select_GPIO(void)
{
    uint32_t sar_cfg = 0;
    uint32_t sar_ctrl = 0;
    uint32_t clk_cfg = 0;
    uint32_t data = 0;
    float volts = 0;
    float adc_scale = 0;

    /* Pre selection of GPIO to input signal */
    sar_cfg = SAR_IN_P_SRC_SAR_SUPPLY         |
              SAR_IN_N_SRC_VSSA               |
              SAR_DATA_OUT_RX_DMA_DISABLED    |
              SAR_DATA_OUT_UPDATE_AUTO        |
              SAR_SUPPLY_AUTO                 |
              SAR_SUPPLY_BY_VBAT;

    /* Run conversion */
    sar_ctrl = SAR_STOP_CONTINUOUS            |
               SAR_CONV_14BIT                 |
               SAR_NSAMPLING_CYCLE_1          |
               SAR_SEL_GATED_UNSIGNED_COMPENSATED;

    /* Set sensor interface clock source*/
    clk_cfg = SENSOR_CLK_STANDBY_BYTE;

    /* Configure the SAR-ADC interface */
    Sys_Sensor_SARConfig(sar_cfg, sar_ctrl, clk_cfg);

    /* Start single conversion */
    SENSOR->SAR_CTRL |= SAR_START_SINGLE;

    /* Wait for conversion to complete */
    while (((SENSOR->SAR_CTRL) & SAR_BUSY) == SAR_BUSY);

    data = SENSOR->SAR_DATA;

    /* As gain_correction returned by Sys_Calibrate_SARADC is
     * a multiplication factor, it is multiplied by ADC_LEVEL_FACTOR and
     * ADC_VREF_VOLT to get the ADC scale value.
     */
    adc_scale = gain_correction * (ADC_LEVEL_FACTOR * ADC_VREF_VOLT);
    volts = (data - SAR_ADC_OFFSET) * adc_scale;
    return volts;
}

/**
 * @brief    Configure SAR-ADC FIFO Interrupts
 */
void SAR_ADC_FIFO_Init(void)
{
    uint32_t sar_adc_offset = 0;

    /* Enable Sensor Interface */
    Sys_Sensor_Enable();

    /* Reset the Sensor interface (SAR and Pulse Counter) */
    Sys_Sensor_TimerReset();

    /* Disable the sensor */
    SENSOR_CTRL->ENABLE_BYTE = SENSOR_DISABLE_BYTE;

    /* SAR-ADC Calibration */
    Sys_Calibrate_SARADC(
        SAR_ADC_SUPPLY_VOLTAGE_MV,
        SAR_SUPPLY_BY_VBAT,
        &sar_adc_offset,
        &gain_correction
    );

    /* Pre selection of GPIO */
    SAR_Pre_Select_GPIO();

    /* Set the number of clk cycles */
    SENSOR->SAR_CTRL &= ~SENSOR_SAR_CTRL_NUM_SAMPLE_Mask;
    SENSOR->SAR_CTRL |= SAR_NSAMPLING_CYCLE_1;

    /* Set conversion mode */
    SENSOR->SAR_CTRL &= ~SENSOR_SAR_CTRL_MODE_Mask;
    SENSOR->SAR_CTRL |= SAR_CONV_14BIT;

    /* Configure sensor delay clocks and length */
    Sys_Sensor_DelayConfig(((uint16_t)(0x0BU << SENSOR_CFG_DLY_SHORT_Pos)) |
                           DLY_DIV_DISABLED_SHORT |
                           DLY_USED_SHORT);

    /* Configure data storage settings */
    Sys_Sensor_StorageConfig(SENSOR_SUMMATION_ENABLED,
                             NBR_SAMPLES_VALUE,
                             SENSOR_THRESHOLD_MIN_DISABLED,
                             SENSOR_THRESHOLD_MAX_DISABLED,
                             SENSOR_FIFO_STORE_ENABLED,
                             FIFO_SIZE_VALUE,
                             (FIFO_RX_DMA_DISABLED | FIFO_RX_INT_ENABLED));

    /* Read FIFO ADC data to reset the FIFO */
    SensorFIFO_Reset((uint8_t)FIFO_SIZE_VALUE);

    /* Clear sticky wake up FIFO FULL flag */
    WAKEUP_FIFO_FULL_FLAG_CLEAR();

    /* Enable wakeup on FIFO FULL */
    Sys_ACS_WriteRegister(&ACS->WAKEUP_CFG, ACS->WAKEUP_CFG | (WAKEUP_DELAY_2 | WAKEUP_FIFO_ENABLE));

    /* Enable the sensor */
    Sys_Sensor_Enable();
}

/**
 * @brief    Configure SAR-ADC Threshold Interrupts
 */
void SAR_ADC_Threshold_Init(void)
{
    uint32_t threshold_max = 0;
    uint32_t threshold_min = 0;
    uint32_t sar_adc_offset = 0;

    /* Enable Sensor Interface */
    Sys_Sensor_Enable();

    /* Reset the Sensor interface (SAR and Pulse Counter) */
    Sys_Sensor_TimerReset();

    /* Disable the sensor */
    SENSOR_CTRL->ENABLE_BYTE = SENSOR_DISABLE_BYTE;

    /* SAR-ADC Calibration */
    Sys_Calibrate_SARADC(
        SAR_ADC_SUPPLY_VOLTAGE_MV,
        SAR_SUPPLY_BY_VBAT,
        &sar_adc_offset,
        &gain_correction
    );

    /* Pre selection of GPIO */
    SAR_Pre_Select_GPIO();

    /* Set the number of clk cycles for SAR DATA sampling */
    SENSOR->SAR_CTRL &= ~SENSOR_SAR_CTRL_NUM_SAMPLE_Mask;
    SENSOR->SAR_CTRL |= SAR_NSAMPLING_CYCLE_1;

    /* Set conversion mode */
    SENSOR->SAR_CTRL &= ~SENSOR_SAR_CTRL_MODE_Mask;
    SENSOR->SAR_CTRL |= SAR_CONV_14BIT;

    /* Configure sensor delay clocks and length */
    Sys_Sensor_DelayConfig(((uint16_t)(0x0BU << SENSOR_CFG_DLY_SHORT_Pos)) |
                           DLY_DIV_DISABLED_SHORT |
                           DLY_USED_SHORT);

    /* Set Threshold */
    if (ADC_THRESHOLD_VALUE == TEST_SENSOR_THRESHOLD_MIN)
    {
        threshold_max &= ~SENSOR_THRESHOLD_MAX_ENABLED;

        /* 0x2AAA is 1.0 V */
        threshold_min = SENSOR_THRESHOLD_MIN_ENABLED |
                        ((uint32_t)(0x2AAAU << SENSOR_THRESHOLD_MIN_THRESHOLD_MIN_Pos));
    }
    else if (ADC_THRESHOLD_VALUE == TEST_SENSOR_THRESHOLD_MAX)
    {
        threshold_min &= ~SENSOR_THRESHOLD_MIN_ENABLED;

        /* 0x2555 is 0.5 V */
        threshold_max = SENSOR_THRESHOLD_MAX_ENABLED |
                        ((uint32_t)(0x2555U << SENSOR_THRESHOLD_MAX_THRESHOLD_MAX_Pos));
    }

    /* Configure data storage settings */
    Sys_Sensor_StorageConfig(SENSOR_SUMMATION_ENABLED,
                             ((uint32_t)(0x3U << SENSOR_PROCESSING_NBR_SAMPLES_Pos)),
                             threshold_min,
                             threshold_max,
                             SENSOR_FIFO_STORE_DISABLED,
                             FIFO_SIZE_VALUE,
                             (FIFO_RX_DMA_DISABLED | FIFO_RX_INT_DISABLED));

    /* Read FIFO ADC data to reset the FIFO */
    SensorFIFO_Reset((uint8_t)FIFO_SIZE_VALUE);

    /* Clear sticky wake up THRESHOLD FULL flag */
    WAKEUP_THRESHOLD_FULL_FLAG_CLEAR();

    /* Enable wakeup on Threshold */
    Sys_ACS_WriteRegister(&ACS->WAKEUP_CFG, ACS->WAKEUP_CFG | WAKEUP_DELAY_2);

    /* Enable the sensor */
    Sys_Sensor_Enable();
}

/**
 * @brief Reset FIFO by reading and emptying it.
 */
void SensorFIFO_Reset(uint8_t fifo_level)
{
    uint8_t i = 0;

    do
    {
        (void)SENSOR->FIFO_DATA[i];
        i++;
    }
    while(i<=fifo_level);
}

/* Configure GPIO input */
void GPIO_Wakeup_Init(void)
{
    SYS_GPIO_CONFIG(GPIO_WAKEUP_PIN, (GPIO_MODE_DISABLE | GPIO_LPF_DISABLE |
                                      GPIO_WEAK_PULL_UP  | GPIO_6X_DRIVE));
}

/**
 * @brief Configure ACS-PWM
 */
void ACS_PWM_Init(void)
{
    /* Disconnect GPIO4 from digital circuitry for ACS-PWM */
    SYS_GPIO_CONFIG(ACS_PWM_GPIO, (GPIO_MODE_DISABLE | GPIO_NO_PULL));

    /* Configure and enable clock source for RTC */
    RTC_ClockSource_Init();

    /* Set length of PWM period and # high cycles */
    Sys_ACS_WriteRegister(&ACS->PWM_AO_CFG, (((ACS_PWM_HIGH_CYCLES << ACS_PWM_AO_CFG_HIGH_Pos) &
                        ACS_PWM_AO_CFG_HIGH_Mask) |
                       ((ACS_PWM_PERIOD_LENGTH << ACS_PWM_AO_CFG_PERIOD_Pos) &
                        ACS_PWM_AO_CFG_PERIOD_Mask)));

    /* Enable the ACS-PWM */
    Sys_ACS_WriteRegister(&ACS->PWM_AO_CTRL, PWM_ENABLE);
}


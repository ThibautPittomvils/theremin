#include <stdio.h>
#include "ADC.h"
#include "driver/gpio.h"
#include "driver/adc.h"

#define ADC_CHANNEL ADC1_CHANNEL_6 

void setup_adc(void)
{
    adc1_config_width(ADC_WIDTH_BIT_12);
    adc1_config_channel_atten(ADC_CHANNEL, ADC_ATTEN_DB_11);
}

int get_adc_value(void)
{
    return adc1_get_raw(ADC_CHANNEL);
}

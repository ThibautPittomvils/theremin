#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/adc.h"
#include "driver/ledc.h"
#include "ADC.h"
#include "PWM.h"

int adcHigh = 0;
int adcLow = 4095;


void app_main(void)
{
    setup_adc();
    setup_pwm();

    while (xTaskGetTickCount() < 5000) {
        int adc_value = get_adc_value();
        if(adc_value > adcHigh) {
            adcHigh = adc_value;
        }
        if(adc_value < adcLow) {
            adcLow = adc_value;
        }
    } 

    while (1)
    {
        int adc_value = get_adc_value();

        int freq = 20 + (adc_value - adcLow) * (20000 - 20) / (adcHigh - adcLow); // Map ADC value to frequency range

        // update frequentie
        update_pwm_freq(freq);

        printf("ADC: %d | Freq: %d Hz\n", adc_value, freq);

        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
#include <stdio.h>
#include "driver/ledc.h"
#include "PWM.h"

#define PWM_CHANNEL LEDC_CHANNEL_0
#define PWM_TIMER   LEDC_TIMER_0
#define PWM_GPIO    25

void setup_pwm(void)
{
    ledc_timer_config_t timer = {
        .speed_mode = LEDC_HIGH_SPEED_MODE,
        .timer_num = PWM_TIMER,
        .duty_resolution = LEDC_TIMER_10_BIT,
        .freq_hz = 1000,
        .clk_cfg = LEDC_AUTO_CLK
    };
    ledc_timer_config(&timer);

    ledc_channel_config_t channel = {
        .gpio_num = PWM_GPIO,
        .speed_mode = LEDC_HIGH_SPEED_MODE,
        .channel = PWM_CHANNEL,
        .intr_type = LEDC_INTR_DISABLE,
        .timer_sel = PWM_TIMER,
        .duty = 512, // 50% duty
        .hpoint = 0
    };
    ledc_channel_config(&channel);
}

void update_pwm_freq(int freq)
{
    ledc_set_freq(LEDC_HIGH_SPEED_MODE, PWM_TIMER, freq);
}

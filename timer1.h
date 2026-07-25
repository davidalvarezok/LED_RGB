#ifndef TIMER1_H
#define TIMER1_H

#include <stdint.h>

void timer1_init();
void set_PWM_blue(uint8_t duty_cycle);
void set_PWM_green(uint8_t duty_cycle);

#endif /* TIMER1_H_ */ 
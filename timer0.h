#ifndef TIMER0_H
#define TIMER0_H

#include <stdint.h>

void timer0_init(void);
void set_PWM_red(uint8_t duty_cycle);

#endif /* TIMER0_H_ */
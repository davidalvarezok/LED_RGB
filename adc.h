#ifndef ADC_H
#define ADC_H
#include <stdint.h>

void adc_init(void);
//Recibe el numero de canal (0-7) y devuelve el resultado en 10 bits
uint16_t adc_read(uint8_t channel);

#endif /* ADC_H */
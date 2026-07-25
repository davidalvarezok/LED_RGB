#include <avr/io.h>

void adc_init(void) {
    //Conf. la tension de referencia AVCC 
    //REFS0 = 1; REFS1 = 0; 
    ADMUX |= (1 << REFS0);

    //Por defecto el ADLAR = 0, tenemos el resultado en 10 bits
    //Habilito el ADC y ponemos un prescaler de 128
    //F_cpu = 16Mhz, 16Mhz/128 = 125Khz. El ADCLK < 200kHz
    ADCSRA |= (1<<ADEN);
    ADCSRA |= (1<<ADPS2) | (1<<ADPS1) | (1<<ADPS0);
}

uint16_t adc_read(uint8_t channel) {
    //Validamos si el canal esta entre 0 y 7.
    channel &= 0b00000111;
    
    //Seleccionamos el canal
    ADMUX &= 0b11111000; //limpiamos lo anterior
    ADMUX |= channel;
    
    //Inicio la conversion
    ADCSRA |= (1 << ADSC);
    
    //Espero a que termine la conversion
    //Cuando el bit flag ADIF se ponga en 1, significa que termino la conversion
    while((ADCSRA & (1<<ADIF)) == 0);
    
    ADCSRA |= (1<<ADIF); //borramos el flag para la proxima conversion
    
    //Resultado de 10 bits
    return ADC;
}
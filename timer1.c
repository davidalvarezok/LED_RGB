#include <avr/io.h>
#include "timer1.h"

void timer1_init() {
    //Iniciamos en modo FAST PWM de 8 bits (WGM10 y WGM12 en 1)    
    TCCR1A |= (1 << WGM10);
    TCCR1B |= (1 << WGM12);
    //Configuramos los pines de salida, en Modo Invertido
    //Set OC1A/OC1B on Compare Match, clear at BOTTOM
    TCCR1A |= (1 << COM1A1) | (1 << COM1A0) | (1 << COM1B1) | (1 << COM1B0);
    //Configuramos el prescaler en 256
    TCCR1B |= (1 << CS12); 
    //Inicializar los registros de comparación en 0 (LEDs apagados)
    OCR1A = 0;
    OCR1B = 0;
}

void set_PWM_blue(uint8_t duty_cycle){
    OCR1A = duty_cycle;
}

void set_PWM_green(uint8_t duty_cycle){
    OCR1B = duty_cycle;
}
/*
 * Entregable4_CDyM.c
 *
 * Created: 24/7/2026 17:53:55
 * Author : Juan
 */ 

#include <avr/io.h>
#include <avr/interrupt.h>
#include "timer0.h"
#include "timer1.h"
#include "adc.h"

extern volatile uint8_t red_strength;


int main(void)
{
    /* Inicializamos */
    DDRB |= (1 << PORTB1) | (1 << PORTB2) | (1 << PORTB5); //Salidas
    PORTB |= (1 << PORTB1) | (1 << PORTB2) | (1 << PORTB5); //Inicio en ALTO
    timer1_init(); // PWM de Blue y Green
    timer0_init(); // PWM de Red
    adc_init(); // ADC
    sei(); // Habilito interrupciones globales
    
    while (1) 
    {
        //Aca debemos meter la logica para variar la intensidad
        //(parpadeo de los leds RGB) dependiendo de la lectura del sensor de luz
    }
}


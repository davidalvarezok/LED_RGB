#include <avr/io.h>
#include <avr/interrupt.h>
#include "timer0.h"

volatile uint8_t red_strength = 0;
//variable para generar un flag cada 10ms
volatile uint8_t flag_10ms = 0;

void timer0_init() {
    //Iniciamos en modo Normal
    TCCR0A &= ~(1 << WGM01 | 1 << WGM00); 
    TCCR0B &= ~(1 << WGM02); 
    //Prescalador en 1
    TCCR0B |= (1 << CS00);
    //Habilito la interrupcion de Overflow
    TIMSK0 |= (1 << TOIE0);
}

void set_PWM_red(uint8_t duty_cycle) {
    red_strength = duty_cycle;
}   

//Interrupcion de Overflow, se ejecuta a 62.5kHz / 16us
/* Como tenemos un contador interno de 8 bits, al llegar 
a 255 se reinicia a 0, generando un periodo de 256 ciclos. 
Por lo tanto, la frecuencia de parpadeo es de 62.5kHz / 256 
= 244.14 Hz.
Usaremos esta interrupcion para generar un flag cada 10ms
10ms/16us = 625. Generaremos un flag cada 625 interrupciones.
*/ 
ISR(TIMER0_OVF_vect) {
   static uint8_t count = 0;
   static uint16_t ticks = 0;
    
   ticks++;
   if (ticks >= 625) {
      flag_10ms = 1;
      ticks = 0;
   }
   // Logica de Anodo comun (0 enciende, 1 apaga) 
   if (red_strength == 0) {
      PORTB |= (1 << PORTB5);
   }
   else if (count < red_strength) { 
      //Encendemos el led
      PORTB &= ~(1 << PORTB5);
   }
   else {
      //Apagamos el led
      PORTB |= (1 << PORTB5);
   }
   //Al llegar a 255 volvera a 0 automaticamente
   count++; 
}
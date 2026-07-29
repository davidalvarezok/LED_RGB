/*
 * Entregable4_CDyM.c
 *
 * Created: 24/7/2026 17:53:55
 * Author : Juan
 */ 

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdio.h>
#include "timer0.h"
#include "timer1.h"
#include "adc.h"
#include "uart.h"

extern volatile uint8_t flag_10ms;
// Variables de color global (0 a 255)
volatile uint8_t red_target = 255; //Iniciamos en valor maximo
volatile uint8_t green_target = 255;
volatile uint8_t blue_target = 255;
typedef enum {
    SUBIDA,
    BAJADA,
    ALTO,
    BAJO
} estados;

// Funcion para procesar comandos recibidos por UART
void procesar_comando_uart(char *cmd) {
	int r, g, b;
	// Evalua si coincide con la estructura SET_COLOR=R,G,B
	if (sscanf(cmd, "SET_COLOR=%d,%d,%d", &r, &g, &b) == 3) {
		// Asignacion con limites entre 0 y 255
		red_target = (uint8_t)(r > 255 ? 255 : (r < 0 ? 0 : r));
		green_target = (uint8_t)(g > 255 ? 255 : (g < 0 ? 0 : g));
		blue_target = (uint8_t)(b > 255 ? 255 : (b < 0 ? 0 : b));
		
		uart_print("OK: Color actualizado\r\n");
		} else {
		uart_print("Error: Formato invalido. Uso: SET_COLOR=R,G,B\r\n");
	}
}

void MEF(uint16_t total_ticks) {
    static estados estado = SUBIDA;
    static uint16_t ticks_fase = 0;
    uint16_t porcentaje_intensidad = 0;

    ticks_fase++;
    switch (estado) {
        case SUBIDA: 
           porcentaje_intensidad = ticks_fase;
           if (ticks_fase >= 100) { //100 ticks en fase = 1 seg 
              ticks_fase = 0;
              estado = ALTO;
           } 
           break;
        case BAJADA: 
           porcentaje_intensidad = 100 - ticks_fase;
           if (ticks_fase >= 100) { //100 ticks en fase = 1 seg 
              ticks_fase = 0;
              estado = BAJO;
           }  
           break;
        case ALTO: 
           porcentaje_intensidad = 100; //maximo
           if (ticks_fase >= 100) { //100 ticks en fase = 1 seg 
              ticks_fase = 0;
              estado = BAJADA;
           }
           break;
        case BAJO: 
           porcentaje_intensidad = 0; //minimo
           if (ticks_fase >= (total_ticks - 300)){
              ticks_fase = 0;
              estado = SUBIDA;
           }   
           break;
    }
    set_PWM_red((uint8_t)(((uint16_t)red_target * porcentaje_intensidad) / 100));
    set_PWM_green((uint8_t)(((uint16_t)green_target * porcentaje_intensidad) / 100));
    set_PWM_blue((uint8_t)(((uint16_t)blue_target * porcentaje_intensidad) / 100));
}

int main(void)
{
    char cmd_buffer[32]; //buffer para comandos UART
	uint8_t cmd_pos = 0;
    uint8_t contador100ms = 0; //Contador que controla cada cuanto tiempo se lee el sensor de luz
    uint16_t T_tick = 300; //Periodo (entre 3 seg y 6 seg), controla intensidad de la luz

    /* Inicializamos */
    DDRB |= (1 << PORTB1) | (1 << PORTB2) | (1 << PORTB5); //Salidas
    PORTB |= (1 << PORTB1) | (1 << PORTB2) | (1 << PORTB5); //Inicio en ALTO
    timer1_init(); // PWM de Blue y Green
    timer0_init(); // PWM de Red
    adc_init(); // ADC
    uart_init(); // UART0 a 9600 8N1
    sei(); // Habilito interrupciones globales
    
    uart_print("Sistema Inicializado. Ingrese comando:\r\n");

    while (1) 
    {
        // Lectura de Comandos UART
		while (uart_available()) {
			char c = uart_receive();
			if (c == '\r' || c == '\n') {
				if (cmd_pos > 0) {
					cmd_buffer[cmd_pos] = '\0';
					procesar_comando_uart(cmd_buffer);
					cmd_pos = 0;
				}
			} else if (cmd_pos < sizeof(cmd_buffer) - 1) {
				cmd_buffer[cmd_pos++] = c;
			}
		}
        // Leemos el sensor cada 100ms 
        if (flag_10ms) {
            flag_10ms = 0;
            contador100ms++;
            if (contador100ms >=10){
                contador100ms = 0; //reiniciamos
                uint16_t adc_valor = adc_read(3); // Sensor de luz en puerto PC3
                T_tick = 600 - ((uint32_t)adc_valor * 300 / 1023);
            }
            MEF(T_tick);
        }
    }
}


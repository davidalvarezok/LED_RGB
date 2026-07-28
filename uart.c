#include <avr/io.h>
#include <avr/interrupt.h>
#include "uart.h"

#define RX_BUFFER_SIZE 64

static volatile char rx_buffer[RX_BUFFER_SIZE];
static volatile uint8_t rx_head = 0;
static volatile uint8_t rx_tail = 0;

void uart_init(void) {
    // 1. Configurar la velocidad en baudios (9600 bps)
    UBRR0H = (uint8_t)(MYUBRR >> 8);
    UBRR0L = (uint8_t)(MYUBRR);

    // 2. Habilitar Transmisor, Receptor e Interrupción por Recepción
    UCSR0B = (1 << RXEN0) | (1 << TXEN0) | (1 << RXCIE0);

    // 3. Formato de marco: 8 bits de datos, 1 bit de parada, sin paridad (8N1)
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

void uart_transmit(char data) {
    // Esperar a que el buffer de transmisión esté vacío
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = data;
}

void uart_print(const char *str) {
    while (*str) {
        uart_transmit(*str++);
    }
}

uint8_t uart_available(void) {
    return (rx_head != rx_tail);
}

char uart_receive(void) {
    if (rx_head == rx_tail) {
        return '\0'; // Buffer vacío
    }
    char c = rx_buffer[rx_tail];
    rx_tail = (rx_tail + 1) % RX_BUFFER_SIZE;
    return c;
}

// Interrupción por recepción de datos vía UART
ISR(USART_RX_vect) {
    char data = UDR0;
    uint8_t next_head = (rx_head + 1) % RX_BUFFER_SIZE;
    
    // Si el buffer no está lleno, guardar el dato
    if (next_head != rx_tail) {
        rx_buffer[rx_head] = data;
        rx_head = next_head;
    }
}
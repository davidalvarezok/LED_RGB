#ifndef UART_H_
#define UART_H_

#include <stdint.h>

// Definición para calcular el valor del registro UBRR (F_CPU = 16MHz, BAUD = 9600)
#define F_CPU 16000000UL
#define BAUD 9600
#define MYUBRR ((F_CPU / (16UL * BAUD)) - 1)

void uart_init(void);
void uart_transmit(char data);
void uart_print(const char *str);
uint8_t uart_available(void);
char uart_receive(void);

#endif /* UART_H_ */
/*
 * asurt1.c
 *
 *  Created on: 9 Sept 2025
 *      Author: feryt
 */

#include <avr/io.h>
#include <util/delay.h>

//#define F_CPU 16000000UL
#define BAUD 9600
#define MYUBRR F_CPU/16/BAUD-1

void UART_Init(unsigned int ubrr) {
    UBRRH = (unsigned char)(ubrr>>8);
    UBRRL = (unsigned char)ubrr;
    UCSRB = (1<<TXEN);
    UCSRC = (1<<URSEL) | (1<<UCSZ1) | (1<<UCSZ0);
}

void UART_Transmit(unsigned char data) {
    while (!(UCSRA & (1<<UDRE)));
    UDR = data;
}

uint16_t Ultrasonic_Read() {
    uint16_t count = 0;


    PORTD |= (1<<PD2);
    _delay_us(10);
    PORTD &= ~(1<<PD2);


    while (!(PIND & (1<<PD3)));


    while (PIND & (1<<PD3)) {
        count++;
        _delay_us(1);
    }

    return (count / 58);
}
int main (void){


	    DDRD |= (1<<PD2);
	    DDRD &= ~(1<<PD3);
	    DDRD |=(1<<PD1);

	    UART_Init(103);

	    while (1) {
	        uint16_t distance = Ultrasonic_Read();
	      if (distance > 255) distance = 255;
	        UART_Transmit((unsigned char)distance);
	        _delay_ms(100);
	    }
}

/*
 * asurt1receive.c
 *
 *  Created on: 9 Sept 2025
 *      Author: feryt
 */


//#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>


void UART_Init(unsigned int ubrr) {
    UBRRH = (unsigned char)(ubrr>>8);
    UBRRL = (unsigned char)ubrr;
    UCSRB = (1<<RXEN);
    UCSRC = (1<<URSEL) | (1<<UCSZ1) | (1<<UCSZ0);
}

unsigned char UART_Receive(void) {
    while (!(UCSRA & (1<<RXC)));
    return UDR;
}

int main(void) {
    DDRB |= (1<<PB0) | (1<<PB1);
    UART_Init(103); // Baud 9600 aw 7aga kda
    DDRD &= ~(1<<PD0);

    while (1) {
        unsigned char distance = UART_Receive();

        if (distance > 50) {

                    PORTB &= ~((1<<PB0) | (1<<PB1));
                }
        else if (distance <= 50) {

            PORTB = PORTB^(1<<PB0);
            _delay_ms(500);


            uint16_t on_off_time = distance * 10;
            PORTB =PORTB^ (1<<PB1);
            _delay_ms(on_off_time);

        }
    }
}


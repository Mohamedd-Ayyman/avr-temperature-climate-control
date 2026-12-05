#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include "lcd.h"

// ADC Initialization
void ADC_Init() {
	ADMUX = (1 << REFS0); // Set reference to AVCC
	ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1); // Enable ADC and set prescaler to 64
}

// Read ADC value
uint16_t ADC_Read(uint8_t ch) {
	ch &= 0x07;  // Ensure channel is within range 0-7
	ADMUX = (ADMUX & 0xF8) | ch;  // Select the channel
	ADCSRA |= (1 << ADSC);  // Start ADC conversion
	while (ADCSRA & (1 << ADSC));  // Wait for conversion to finish
	return ADC;  // Return ADC value
}

int main(void) {
	char buffer[16];
	DDRC |= (1 << PC0) | (1 << PC1) | (1 << PC6) | (1 << PC7); // Set PC0, PC1, PC6, PC7 as output for AC, Heater, and LEDs

	LCD_Init();
	ADC_Init();
	LCD_Clear();
	LCD_String_xy(0, 0, "Room Temp:");

	while (1) {
		uint16_t adc = ADC_Read(0);  // Read from ADC0 (LM35)
		float voltage = adc * 5.0 / 1024.0;  // Convert ADC value to voltage
		float tempC = voltage * 100.0;  // Convert voltage to Celsius

		int int_part = (int)tempC;  // Get integer part of temperature
		int dec_part = (int)((tempC - int_part) * 10);  // Get decimal part

		// Display temperature on LCD
		sprintf(buffer, "T = %d.%d C", int_part, dec_part);
		LCD_String_xy(1, 0, buffer);

		// AC and Heater Control Logic
		if (tempC >= 30) {
			PORTC |= (1 << PC0);  // Turn on AC (Motor 1)
			PORTC &= ~(1 << PC1);  // Turn off Heater (Motor 2)
			PORTC |= (1 << PC6);   // Turn on LED 1 (AC indicator)
			PORTC &= ~(1 << PC7);  // Turn off LED 2 (Heater indicator)
			} else if (tempC <= 20) {
			PORTC |= (1 << PC1);  // Turn on Heater (Motor 2)
			PORTC &= ~(1 << PC0);  // Turn off AC (Motor 1)
			PORTC &= ~(1 << PC6);  // Turn off LED 1 (AC indicator)
			PORTC |= (1 << PC7);   // Turn on LED 2 (Heater indicator)
			} else {
			PORTC &= ~((1 << PC0) | (1 << PC1));  // Turn off both AC and Heater
			PORTC &= ~(1 << PC6);  // Turn off LED 1 (AC indicator)
			PORTC &= ~(1 << PC7);  // Turn off LED 2 (Heater indicator)
		}

		_delay_ms(500);  // Wait for 500ms before the next reading
	}
}

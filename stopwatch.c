#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

unsigned char sec1 = 0;
unsigned char sec2 = 0;
unsigned char min1 = 0;
unsigned char min2 = 0;
unsigned char hour1 = 0;
unsigned char hour2 = 0;
void stopwatch_set(void);

void INT0_Init(void){
	DDRD &= ~(1<<PD2);/*Configure INT0/PD2 as input pin*/
	PORTD |= (1<<2);/*Enable internal pull up resistor*/
	MCUCR |= (1<<ISC01);/*Trigger INT0 with falling edge*/
	SREG |= (1<<7);
	GICR |= (1<<INT0);/*Enable external interrupt pin INT0*/
}

ISR(INT0_vect){
	/*Clear the seven segment*/
	sec1 = sec2 = min1 = min2 = hour1 = hour2 = 0;
}


void INT1_Init(void){
	DDRD &= ~(1<<PD3);/*Configure INT1/PD3 as input pin*/
	MCUCR |= (1<<ISC10) | (1<<ISC11);/*Trigger INT1 with rising edge*/
	GICR |= (1<<INT1);/*Enable external interrupt pin INT1*/
}

ISR(INT1_vect){
	/*Pause the seven segment*/
	TCCR1B &= ~(1<<CS10) & ~(1<<CS12);
}


void INT2_Init(void){
	DDRB &= ~(1<<PB2);/*Configure INT2/PB2 as input pin*/
	PORTB |= (1<<2);/*Enable internal pull up resistor*/
	MCUCSR &= ~(1<<ISC2);/*Trigger INT2 with rising edge*/
	GICR |= (1<<INT2);/*Enable external interrupt pin INT2*/
}

ISR(INT2_vect){
	/*Resume the seven segment*/
	TCCR1B |= (1<<CS10) | (1<<CS12);
}


/*Timer1 settings:
 *compare mode on compare unit A will be used
 *Timer1 will be used with pre-scaler F_CPU/1024
 */
void Timer1_Init_CTC_Mode(void){
	TCCR1A |= (1<<FOC1A);
	TCCR1B |= (1<<WGM12)  | (1<<CS10) | (1<<CS12);
	TCNT1 = 0;
	OCR1A = 1000;
	TIMSK |= (1<<OCIE1A);
}

ISR(TIMER1_COMPA_vect){
	stopwatch_set();
}


void stopwatch_set(void){
	if(sec1 < 9 && sec2 <= 5){
		sec1++;
	}
	else if(sec1 == 9 && sec2 < 5){
		sec1 = 0;
		sec2++;
	}
	else if(sec1 == 9 && sec2 ==5){
		if(min1 < 9 && min2 <= 5){
			sec1 = sec2 = 0;
			min1++;
		}
		else if(min1 == 9 && min2 < 5){
			sec1 = sec2 = min1 = 0;
			min2++;
		}
		else if(min1 == 9 && min2 == 5){
			if(hour1 < 9 && hour2 < 2){
				sec1 = sec2 = min1 = min2 = 0;
				hour1++;
			}
			else if(hour1 <=9  && hour2 < 2){
				sec1 = sec2 = min1 = min2 = hour1 = 0;
				hour2++;
			}
			else if(hour1 <3  && hour2 <= 2){
				sec1 = sec2 = min1 = min2 = 0;
				hour1++;
			}
			else if(hour1 == 3 && hour2 == 2){
				sec1 = sec2 = min1 = min2 = hour1 = hour2 = 0;
			}
		}
	}
}



int main(){
DDRC |= 0X0F;/*PC0->PC3 connected to ABCD pins of 7447 decoder are output pins*/
PORTC &= 0XF0;
DDRA |= 0X3F;/*PA0->PA5 Enable/Disable pins for the seven segment*/
PORTA &= 0XC0;
INT0_Init();/*Enable External INT0*/
INT1_Init();/*Enable External INT1*/
INT2_Init();/*Enable External INT2*/
Timer1_Init_CTC_Mode();/*start Timer1 to generate compare match every 1 sec*/
SREG |= (1<<7);/*enable I_bit*/


while(1){
	/*Display on the seven segment*/
	_delay_ms(2);
	PORTA |= (1<<0) ;
	PORTC = (PORTC & 0XF0) | (sec1 & 0X0F);
	_delay_ms(2);
	PORTA &= ~(1<<0);

	PORTA |= (1<<1);
	PORTC = (PORTC & 0XF0) | (sec2 & 0X0F);
	_delay_ms(2);
	PORTA &= ~(1<<1);

	PORTA |= (1<<2);
	PORTC = (PORTC & 0XF0) | (min1 & 0X0F);
	_delay_ms(2);
	PORTA &= ~(1<<2);

	PORTA |= (1<<3);
	PORTC = (PORTC & 0XF0) | (min2 & 0X0F);
	_delay_ms(2);
	PORTA &= ~(1<<3);

	PORTA |= (1<<4);
	PORTC = (PORTC & 0XF0) | (hour1 & 0X0F);
	_delay_ms(2);
	PORTA &= ~(1<<4);

	PORTA |= (1<<5);
	PORTC = (PORTC & 0XF0) | (hour2 & 0X0F);
	_delay_ms(2);
	PORTA &= ~(1<<5);
}
}



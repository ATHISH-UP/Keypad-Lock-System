#include <REG51.h>
#include <stdio.h>
#include <string.h>
#include "keypad_header.h"
#include "LCD_header.h"

sbit BUZZER=P3^4;
void delay_lock(){
	unsigned int i;
	for(i=0;i<3000;i++);
}

void stepper_motor(void){
	unsigned char step[4]={0x09,0x0C,0x06,0x03};
	unsigned int i;
	for(i=0;i<4;i++){
		P0=step[i];
		delay_lock();
		delay_lock();
		delay_lock();
		delay_lock();
		delay_lock();
		delay_lock();
	}
}

void main(void){
	unsigned char key[5];
	unsigned char digit;
	unsigned char i=0;
	const unsigned char password[]="3067";
	static unsigned int warning=0;
	char message[13];
	BUZZER=0;
	keypad_init();
	lcd_init();
	lcd_string("Enter Password");
	lcd_setcursor(2,0);
	while(1){
		digit=keypad_key();
		if(digit==0)continue;
		if(digit=='*'){
			i=0;
			lcd_clear();
			lcd_string("Enter Password");
			lcd_setcursor(2,0);
			continue;
		}
		if(digit=='#'){
				if(strcmp(key,password)==0){
				lcd_clear();
				lcd_string("Correct password");
				warning=0;
				stepper_motor();
				i=0;
				lcd_clear();
				lcd_string("Enter Password");
				lcd_setcursor(2,0);
				continue;
	}
	else{
		lcd_clear();
		lcd_string("Wrong Password");
		warning++;
		lcd_setcursor(2,0);
		sprintf(message,"Warning: %u/3",warning);
		lcd_string(message);
		if(warning>3){
			BUZZER=1;
			while(1){
				digit=keypad_key();
				if(digit=='#'){
					BUZZER=0;
					break;
				}
			}
		}
	}
	i=0;
	lcd_clear();
	lcd_string("Enter Password");
	lcd_setcursor(2,0);
	continue;
		}
		if(i<4){
			key[i]=digit;
			i++;
			lcd_data(digit);
		}
	}
}
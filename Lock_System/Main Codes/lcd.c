#include <REG51.h>
#include "LCD_header.h"

sbit RS=P3^5;
sbit RW=P3^6;
sbit EN=P3^7;

void delay(){
	unsigned int i;
	for(i=0;i<3000;i++);
}

void lcd_command(unsigned char cmd){
	RS=0;
	RW=0;
	P2=cmd;
	
	EN=1;
	delay();
	EN=0;
	delay();
}

void lcd_data(unsigned char value){
	RS=1;
	RW=0;
	P2=value;
	
	EN=1;
	delay();
	EN=0;
	delay();
}

void lcd_init(void){
	lcd_command(0x38);
	lcd_command(0x0C);
	lcd_command(0x06);
	lcd_command(0x01);
}

void lcd_string(char *str){
	while(*str!='\0'){
		lcd_data(*str);
		str++;
	}
}

void lcd_clear(void){
	lcd_command(0x01);
}

void lcd_setcursor(unsigned char row,unsigned char col){
	if(row==1){
		lcd_command(0x80+col);
	}
	else if(row==2){
		lcd_command(0xC0+col);
	}
}
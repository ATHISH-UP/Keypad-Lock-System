#include <REG51.h>
#include "keypad_header.h"

sbit R1=P1^0;
sbit R2=P1^1;
sbit R3=P1^2;
sbit R4=P1^3;

sbit C1=P1^4;
sbit C2=P1^5;
sbit C3=P1^6;

void keypad_init(void){
	R1=1;
	R2=1;
	R3=1;
	R4=1;
	C1=1;
	C2=1;
	C3=1;
}

void keypad_delay(){
	unsigned int i;
	for(i=0;i<3000;i++);
}

unsigned char getkey(void){
	R1=0;R2=1;R3=1;R4=1;
	if(C1==0)return '1';
	if(C2==0)return '2';
	if(C3==0)return '3';
	R1=1;R2=0;R3=1;R4=1;
	if(C1==0)return '4';
	if(C2==0)return '5';
	if(C3==0)return '6';
	R1=1;R2=1;R3=0;R4=1;
	if(C1==0)return '7';
	if(C2==0)return '8';
	if(C3==0)return '9';
	R1=1;R2=1;R3=1;R4=0;
	if(C1==0)return '*';
	if(C2==0)return '0';
	if(C3==0)return '#';
	return 0;
}

unsigned char keypad_key(void){
	unsigned char key;
	key=getkey();
	if(key==0)return 0;
	keypad_delay();
	if(key!=getkey())return 0;
	while(getkey()!=0);
	keypad_delay();
	return key;
}
int person_count=0;//number of persons count
int IDLE=0;//Both PIR1,2 are 0
int PIR1_DETECTED=1;//PIR1 is 1
int PIR2_DETECTED=2;//PIR2 is 1
int state=IDLE;//initial state
int prev_pir1=0;
int prev_pir2=0;
void lcd_cmd(unsigned char cmd){
  PORTD = cmd;
  PORTB &= ~(1<<PB0);//RS=0
  PORTB &= ~(1<<PB1);//RW=0
  PORTB |= (1<<PB2);//EN=1
  _delay_ms(10);
  PORTB &= ~(1<<PB2);//EN=0
  _delay_ms(10);
}
void lcd_data(unsigned char data){
  PORTD = data;
  PORTB |= (1<<PB0);//RS=1
  PORTB &= ~(1<<PB1);//RW=0
  PORTB |= (1<<PB2);//EN=1
  _delay_ms(10);
  PORTB &= ~(1<<PB2);//EN=0
  _delay_ms(10);
}
void lcd_string(char *str){
    while(*str){
        lcd_data(*str++);
    }
}
void lcd_number(int num){
    char buffer[6];
    int i=0,j,k;
    if(num==0){
        buffer[i++]='0';
        buffer[i]='\0';
    } 
    else{
        while(num>0){
            buffer[i++]=(num%10)+'0';
            num/=10;
        }
        buffer[i]='\0';
        for(j=0,k=i-1;j<k;j++,k--) {
            char temp=buffer[j];
            buffer[j]=buffer[k];
            buffer[k]=temp;
        }
    }
    lcd_string(buffer);
}
void lcd_init(){
    lcd_cmd(0x38);
    lcd_cmd(0x06);
    lcd_cmd(0x0C);
    lcd_cmd(0x01);
    _delay_ms(10);
}
void display_count(){
    lcd_cmd(0x80);
    lcd_string("People inside:");
    lcd_cmd(0xC0);
    lcd_number(person_count);
}
int main(){
    DDRB |= (1<<PB0)|(1<<PB1)|(1<<PB2);
    DDRD |= 0x0F;
    DDRB &= ~((1<<PB3)|(1<<PB4));//pir1,pir2
    DDRC |= (1<<PC0)|(1<<PC1);//set led pins as output
    DDRB |= (1<<PB5);//set buzzer pin as output
    PORTC &= ~((1<<PC0)|(1<<PC1));//turn off leds
    PORTB &= ~(1<<PB5);//turn off buzzer
    lcd_init();
    display_count();
    while(1){
    	int curr_pir1=(PINB&(1<<PB3))?1:0;//read pir1 1 or 0
    	int curr_pir2=(PINB&(1<<PB4))?1:0;//read pir2 1 or 0
    	int pir1_triggered=(prev_pir1==0)&&(curr_pir1==1);
    	int pir2_triggered=(prev_pir2==0)&&(curr_pir2==1);
    	if(state==IDLE){
        	if(pir1_triggered){
            	state=PIR1_DETECTED;
        	}
        	else if(pir2_triggered){
        	    state=PIR2_DETECTED;
       	 	}
    	}
    	else if(state==PIR1_DETECTED){
        	if(pir2_triggered){
            	person_count++;//entry
            	display_count();
            	PORTC |= (1 << PC0);//led1 ON
            	PORTB |= (1 << PB5);//buzzer ON
   		    	_delay_ms(500);
    	    	PORTB &= ~(1 << PB5);      
            	PORTC &= ~(1 << PC0);
            	state=IDLE;
        	}
    	}
    	else if(state==PIR2_DETECTED){
        	if(pir1_triggered){
        	    if(person_count>0){
         	       person_count--;
        	       display_count();
            	}
            	PORTC |= (1<<PC1);//led2 ON
          		PORTB |= (1<<PB5);//buzzer ON
    			_delay_ms(500);
    			PORTB &= ~(1<<PB5);
            	PORTC &= ~(1<<PC1);
            	state=IDLE;
        	}
    	}
    	prev_pir1=curr_pir1;
    	prev_pir2=curr_pir2;
    	_delay_ms(100);
    	}
}

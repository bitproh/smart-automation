#include<lpc21xx.h>
#include"header.h"
#define led1 (1<<17)
#define led2 (1<<18)
#define led3 (1<<19)
#define sw1 ((IOPIN0>>14)&1)
#define sw2 ((IOPIN0>>15)&1)
#define sw3 ((IOPIN0>>16)&1)
int main()
{
    unsigned int ch;
    unsigned int mode=0,count1=0,count2=0;
    IODIR0=led1|led2|led3;
    IOSET0=led1|led2|led3;
    uart0_init(9600);
    uart0_tx_string("Enter the char\r\n");
    uart0_tx_string("a: Bulb ON\r\n");
    uart0_tx_string("b: Bulb OFF\r\n");
    uart0_tx_string("c: Fan ON\r\n");
    uart0_tx_string("d: Fan OFF\r\n");
    while(1)
    {

        if(sw3==0)
        {
            while(sw3==0);
            mode=!mode;
            IOCLR0=led3;

        }
        //else
        //IOSET0=led3;
        if(mode==1)
        {
            //uart0_tx_string("\r\nManual mode ON\r\n");
            if(sw1==0)
            {
                while(sw1==0);
                count1++;
                if(count1%2!=0)
                {
                    uart0_tx_string("BULB ON\r\n");
                    IOCLR0=led1;
                }
                else
                {
                    uart0_tx_string("BULB OFF\r\n");
                    IOSET0=led1;
                }
            }

            if(sw2==0)
            {
                while(sw2==0);
                count2++;
                if(count2%2!=0)
                {
                    uart0_tx_string("FAN ON\r\n");
                    IOCLR0=led2;
                }
                else
                {
                    uart0_tx_string("FAN OFF\r\n");
                    IOSET0=led2;
                }
            }
        }
        else
        //bluetooth mode
        {
            IOSET0=led3;
            if(U0LSR&1)
            {
                ch=U0RBR;
                uart0_tx(ch);
                while(uart0_rx()!=13);
                switch(ch)
                {
                    case 'a': IOCLR0=led1;
                              break;
                    case 'b': IOSET0=led1;
                              break;
                    case 'c': IOCLR0=led2;
                              break;
                    case 'd': IOSET0=led2;
                              break;
                    default : uart0_tx_string("Invalid option\r\n");
                }
            }
        }
    }
}
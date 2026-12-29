#include <lpc21xx.h>
#include "header.h"

#define FLAME      ((IOPIN0>>10)&1)
#define VIBRATION  ((IOPIN0>>11)&1)

#define TEMP_LED   (1<<1)
#define GAS_LED    (1<<2)
#define FLAME_LED  (1<<3)
#define VIB_LED    (1<<4)

int temp_intr,gas_intr,flame_intr,vibration_intr;

int main()
{
    float temperature,sum,vout;
    int i,avg;
    unsigned int MQ2_value,adc_value;

    uart0_init(9600);
    adc_init();

    init_Timer1_intr();

        /* LED configuration */

    IODIR0 |= TEMP_LED | GAS_LED | FLAME_LED | VIB_LED;
    IOSET0 = TEMP_LED | GAS_LED | FLAME_LED | VIB_LED;

        uart0_tx_string("-------------------------------------------------------\r\n");
        uart0_tx_string("SMART INDUSTRIAL RISK DETECTION& EMERGENCY ALERT SYSTEM\r\n");
        uart0_tx_string("-------------------------------------------------------\r\n");

    while(1)
    {
			
        /* Temperature sensor */

        if(temp_intr==1)
        {
            temp_intr=0;
                        sum=0;

                        for(i=0;i<30;i++)
            {
            adc_value=adc_read(1);
            vout=(adc_value*3.3)/1023;
            temperature=(vout-0.5)/0.01;
            sum=sum+temperature;
            }

                    avg=sum/30;
            uart0_tx_string("Temperature: ");
            uart0_integer(avg);
            uart0_tx_string(" c\r\n");

            if(avg>=40)
            {
                IOCLR0=TEMP_LED;
                uart0_tx_string("WARNING! HIGH TEMPERATURE\r\n");
            }
            else
            {
                IOSET0=TEMP_LED;
                uart0_tx_string("Temperature Normal\r\n");
            }
        }

				/* Gas sensor */

        if(gas_intr==1)
        {
            gas_intr=0;

            MQ2_value=adc_read(3);

            uart0_tx_string("Gas Sensor Value: ");
            uart0_integer(MQ2_value);
            uart0_tx_string("\r\n");

            if(MQ2_value>=299)
            {
                IOCLR0=GAS_LED;
                uart0_tx_string("WARNING! GAS LEAKAGE\r\n");
            }
            else
            {
                IOSET0=GAS_LED;
                uart0_tx_string("Gas Level Normal\r\n");
            }
					}
				
					 /* Flame sensor */

           if(flame_intr==1)
           {
						 flame_intr=0;

             if(FLAME==0)
             {
							   IOCLR0=FLAME_LED;
                 uart0_tx_string("WARNING! FLAME DETECTED\r\n");
             }
             else
             {
                 IOSET0=FLAME_LED;
                 uart0_tx_string("No Flame Detected\r\n");
             }
            }

            /* Vibration sensor */

            if(vibration_intr==1)
            {
							vibration_intr=0;

              if(VIBRATION==0)
							{
									IOCLR0=VIB_LED;
                  uart0_tx_string("WARNING! VIBRATION DETECTED\r\n");
              }
              else
              {
								IOSET0=VIB_LED;
                uart0_tx_string("No Vibration Detected\r\n");
              }
        }
    }
}

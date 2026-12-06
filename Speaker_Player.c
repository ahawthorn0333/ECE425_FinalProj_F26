
#include "TM4C123GH6PM.h"

void Speaker_Init(void)
{
	SYSCTL->RCGCGPIO |= 0x02;
	
	// Set the PC4 pin as an output by setting Bit 4 in the DIR register
	GPIOC->DIR |= 0x10;
	
	// Set the PC4 pin to its alternate function by setting Bit 4 on the AFSEL register
	GPIOC->AFSEL |= 0x10;
	
	// Select the alternate function of PC4 by setting Bits 16 to 19 to 0x4
	GPIOC->PCTL |= 0x00040000;
	
	// Enable the clock to the PWM module 0 by setting Bit 0 of the RCGCPWM register
	SYSCTL->RCGCPWM |= 0x1;
	
	// Disable the PWM0 module while configuring the PWM 
	PWM0->ENABLE &= ~0x40;
	
	// Enable the PWM6 output by setting Bit of the PWM3CTL register
	PWM0->_3_CTL |= 0x1;
	
}


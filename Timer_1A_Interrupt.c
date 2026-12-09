/**
 * @file Timer_1A_Interrupt.c
 *
 * @brief Source file for the Timer_1A_Interrupt driver.
 *
 * This file contains the function definitions for the Timer_1A_Interrupt driver.
 * It uses the Timer 1A module to generate periodic interrupts.
 *
 * @note Timer 1A has been configured to generate periodic interrupts every 1 ms
 * for the Timers lab. This driver assumes that the system clock's frequency is 50 MHz.
 *
 * Refer to Table 2-9 (Interrupts) on pages 104 - 106 from the TM4C123G Microcontroller Datasheet
 * to view the Vector Number, Interrupt Request (IRQ) Number, and the Vector Address
 * for each peripheral.
 *
 * @author Abigale Hawthorn
 */
 
#include "Timer_1A_Interrupt.h"
 
// Declare a pointer to the user-defined task
void(*Timer_1A_Task)(void);
 
void Timer_1A_Interrupt_Init(void(*task)(void))
{
	 // Store the user-defined task function for use during interrupt handling
	Timer_1A_Task = task;
	
	// Set the R1 bit (bit 1) in the RCGCTIMER register to disable Timer 1A
	SYSCTL->RCGCTIMER |= 0x02;
	
	// Clear the TAEN bit (bit 0) of the GPTMCTL register to disable Timer 1A
	TIMER1->CTL &= ~0x01;
	
	// Set Timer 1 to 32-bit mode by clearing Bits 0 to 2 in the GPTMCFG register
	TIMER1->CFG &= ~0xFF;
	
	// Set Timer 1A to One-Shot mode by setting Bit 0 to 1 
	TIMER1->TAMR |= 0x01;
	
	// Clear the bits of the TAPSR field (Bits 7 to 0) in the 
	// GPTMTAPR register before setting the prescale value
	TIMER1->TAPR &= ~0x000000FF;
	
	// Set the prescale value to 50 by setting the bits of the
	// TAPSR field (Bits 7 to 0) in the GPTMTAPR register
	// New timer clock frequency = (50 MHz / 50) = 1 MHz
	TIMER1->TAPR = 50;
	
	// Set the timer interval load value by writing to the 
	// TAILR field (Bits 31 to 0) in the GPTMTAILR register
	// Timer 0A Resolution: = (1 us * 1000) = 1 ms
	// TIMER1->TAILR = (1000 - 1);
	
	// Set the TATOCINT bit (Bit 0) to 1 in the GPTMICR register
	// The TATOCINT bit will be automatically cleared when it is set to 1
	TIMER1->ICR |= 0x01;
	
	// Enable the Timer 1A interrupt by setting the TATOIM bit (Bit 0) in the GPTMIMR register
	TIMER1->IMR |= 0x01;
	
	// Set the priority level to 2 for the Timer 1A interrupt
	// In the Interrupt 16-19 Priority (PRI4) register,
	// the INTD field (Bits 15 to 13) corresponds to Interrupt Requesr (IRQ) 19
	// Timer 1A has an IRQ of 19
	NVIC->IPR[5] = (NVIC->IPR[5] & 0xFFFF00FF) | (2 << 13);
	
	// Enable IRQ 19 for Timer 1A by setting Bit 21 in the ISER[0] register
	NVIC->ISER[0] |= (1 << 21);
	
	// Set the TAEN bit (Bit 0) in the GPTMCTL register to enable Timer 0A
	//TIMER1->CTL |= 0x01;
 }
 
 void TIMER1A_Handler(void)
 {
	 	// Read the Timer 1A time-out interrupt flag
	if (TIMER1->MIS & 0x01)
	{
		// Execute the user-defined function
		(*Timer_1A_Task)();
		
		// Acknowledge the Timer 1A interrupt and clear it
		TIMER1->ICR |= 0x01;
	}
 }
#include "Speaker_Player.h"
#include "TM4C123GH6PM.h"
#include "Music.h"
#include "Note.h"
#include "SysTick_Delay.h"

// PWMSOURCEFREQ is the frequency that the PWM runs at which
// is equal to SysClk/PWMDIV. Currently, it is assumed that SysClk = 50 MHz,
// 50 MHz / 4 = 12.5 MHz
// 20 MHz / 4 = 5 MHz
// 16 MHz / 4 = 4 MHz
// so PWMSORUCEFREQ = 50/4 = 12.5 MHz
#define PWMSOURCEFREQ 12500000

static uint8_t note_playing = 1;

void Speaker_Init(void)
{
	
	// Enable the clock to the GPIO C port by setting Bit 3 
	SYSCTL->RCGCGPIO |= 0x04;
	
	
	// Enable the clock to the PWM module 0 by setting Bit 0 of the RCGCPWM register
	SYSCTL->RCGCPWM |= 0x01;
	
	while ((SYSCTL->PRGPIO & 0x04) == 0);
	while ((SYSCTL->PRPWM & 0x01) == 0)
	;
	
	// Set the PWM clock to use the system clock (50 MHz) divided by 4 by clearing Bits 17 to 19 and then setting Bit 17 (PWMDIV = 0x1)
	// and setting Bit 20 (USEPWMDIV = 0x1)
  SYSCTL->RCC &= ~0x000E0000;
  SYSCTL->RCC |= 0x00120000;	

	// Disable the PWM0 module while configuring the PWM 
	PWM0->ENABLE &= ~0x40;
	
	// Enable the PWM6 output by setting Bit 1 of the PWM3CTL register
	PWM0->_3_CTL &= ~0x1;
	
	
	PWM0->_3_GENA |= 0x8C;
	
	// Enable the digital function of pin PC4 by setting Bit 4 in the DEN register
	GPIOC->DEN |= 0x10;
	
	// Set the PC4 pin as an output by setting Bit 4 in the DIR register
	GPIOC->DIR |= 0x10;
	
	// Set the PC4 pin to its alternate function by setting Bit 4 on the AFSEL register
	GPIOC->AFSEL |= 0x10;
	
	// Select the alternate function of PC4 by setting Bits 16 to 19 to 0x4
	GPIOC->PCTL |= 0x00040000;
	
}


void Play_Note_Test(SongNote note)
{
	PWM0->ENABLE |= 0x40;
	PWM0->_3_CTL |= 0x1;
	uint16_t N = PWMSOURCEFREQ/note.Pitch;
  uint16_t LOAD = N - 1;
  uint16_t CMPA = N/2 - 1;

  PWM0->_3_LOAD = LOAD;
  PWM0->_3_CMPA = CMPA;
	note_playing = 1;

  // Defines how long a beat is in microseconds
	/*
  uint32_t beat_duration = (1000000*60*note.Duration)/BPM;
	TIMER1->TAILR &= ~0xFF;
	TIMER1->TAILR = beat_duration;
	TIMER1->CTL |= 0x1;
	
  while(note_playing);
	*/
	SysTick_Delay1ms(1000);
	
	PWM0->ENABLE &= ~0x40;
	PWM0->_3_CTL &= ~0x1;
	
}

void Play_Note(SongNote note, uint16_t BPM)
{
  // The pitch that the buzzer plays at is determined by the PWM frequency. The PWM frequency determines the LOAD CMPA values
  // The Duty Cycle is constantly 50% for now, so CMPA will always be just half of N
  uint16_t N = PWMSOURCEFREQ/note.Pitch;
  uint16_t LOAD = N - 1;
  uint16_t CMPA = N/10 - 1;

  PWM0->_3_LOAD = LOAD;
  PWM0->_3_CMPA = CMPA;
	note_playing = 1;

  // Defines how long a beat is in microseconds
  uint32_t beat_duration = ((uint32_t)50000000*60*note.Duration)/BPM;
	TIMER1->TAILR &= ~0xFFFFFFFF;
	TIMER1->TAILR = beat_duration;
	TIMER1->CTL |= 0x1;
	
  while(note_playing);
  
	
	// Ever tick is 1 us, so
	// LOAD = 1,000 = 1 ms
	// LOAD = 1,000,000 = 1 s
	// Max Timer 1 LOAD = 2^32 - 1 = 4,294,967,295, so max note playing time is 4,294.967295 seconds.
  
}

void Play_Song(SongInfo* song)
{
	PWM0->SYNC |= 0x8;
	PWM0->ENABLE |= 0x40;
	PWM0->_3_CTL |= 0x1;
	
	for(uint32_t i = 0; i < song->song_length; i++)
	{
		Play_Note(song->notes[i], song->tempo_bpm);
	}
	PWM0->ENABLE &= ~0x40;
	PWM0->_3_CTL &= 0x1;
}


 
void Timer_1A_Interrupt_Init(void)
{	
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
	
	//TIMER1->CTL |= (1 << 1);
 }

void TIMER1A_Handler(void)
{
 	// Read the Timer 1A time-out interrupt flag
	if (TIMER1->MIS & 0x01)
	{
		// Execute the user-defined function
		note_playing = 0;
		
		// Acknowledge the Timer 1A interrupt and clear it
		TIMER1->ICR |= 0x01;
	}
}


void Freq_Sweep_Test(void)
{
	PWM0->ENABLE |= 0x40;
	
	PWM0->_3_CTL |= 0x1;
	
	int pitch = 200;
	uint16_t N, LOAD, CMPA;
	do{
		N = PWMSOURCEFREQ/pitch;
		LOAD = N - 1;
		CMPA = N/10 - 1;

		PWM0->_3_LOAD = LOAD;
		PWM0->_3_CMPA = CMPA;
		SysTick_Delay1ms(500);
		pitch *= 1.5;
	}while(pitch < 20000);
	
	PWM0->ENABLE &= ~0x40;
	
	PWM0->_3_CTL &= ~0x1;
}

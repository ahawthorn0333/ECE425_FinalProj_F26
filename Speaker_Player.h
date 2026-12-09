
/**
 * @file Speaker_Player.h
 *
 * @brief Header file for the speaker driver.
 *
 * This file contains the function definitions for the Timer_0A_Interrupt driver.
 * It uses the Timer 0A module to generate peeriodic interrupts.
 *
 * @note Timer 0A has been configured to generate periodic interrupts every 1 ms
 * for the Timers lab. This driver assumes that the system clock's frequency is 50 MHz.
 *
 * Refer to Table 2-9 (Interrupts) on pages 104 - 106 from the TM4C123G Microcontroller Datasheet
 * to view the Vector Number, Interrupt Request (IRQ) Number, and the Vector Address
 * for each peripheral.
 *
 * @author Raxe Magana
 */
 
 #include "Note.h"
 #include "TM4C123GH6PM.h"
 

/**
 * @brief Initializes the Timer 1A peripheral to generate periodic interrupts.
 *
 * This function initializes the Timer 1A peripheral to generate periodic interrupts for executing a user-defined task.
 * It configures Timer 1A with a 1 ms interval using the 50MHs system clock source
 * The provided task function will be executed whenever Timer 1A generates an interupt.
 ( The priority level is set to 1.
 *
 * @param task A pointer to the user-defined function to be executed upon Timer 1A interrupt.
 *
 * @return None
 */
void Timer_1A_Interrupt_Init(void);

/**
 * @brief The interrupt service routine (ISR) for Timer 1A.
 *
 * This function is the interrupt service routine (ISR) for the Timer 1A peripheral.
 * It checks the Timer 1A time-out interrupt flag and executes the user-defined task function if the flag is set.
 * After executing the task function, it acknowledges the Timer 1A interrupts and clears it.
 *
 * @param None
 *
 * @return None
 */
void TIMER1A_Handler(void);
 
 /**
 * @brief The initializer for the speaker on the EduBase Board
 *
 *
 * @param None
 *
 * @return None
 */
void Speaker_Init(void);

/**
 * @brief The initializer for the speaker on the EduBase Board
 *
 *
 * @param None
 *
 * @return None
 */

void Play_Note(SongNote note, uint16_t BPM); 
 
void Play_Song(SongNote song[], uint16_t song_length, uint16_t BPM);

void Play_Note_Test(SongNote note); 

void Freq_Sweep_Test(void);


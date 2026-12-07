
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
 
 #include "TM4C123GH6PM.h"
 #include "Note.h"
 
 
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
 void Play_Note(Note note, uint16_t BPM);



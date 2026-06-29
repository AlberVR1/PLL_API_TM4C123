/**
 * @file main.c
 * @author Alberto Vazquez
 *
 * @brief source file main, an example of use PLL module using
 * BMP by an interface user.
 *
 * This source file contains the main system initialization, and
 provide a blocking delay in milliseconds.
 * Alt+217 -> ┘    Alt+218 -> ┌    Alt+191 -> ┐    Alt+192-> └    Alt+196 -> ─    Alt+124 -> |    Alt+195-> ├    Alt+180 -> ┤
 *
 * ┌─────────────────────────────────┐
 * |        APLICATION (main.c)      |  <- Your api code
 * ├─────────────────────────────────┤
 * |       PUBLIC API  (PLL_API)     |  <- Simple and clean interface
 * ├─────────────────────────────────┤
 * |    IMPLEMENTATION (static       |  <- hidden inner logic
 * |    functions en pll.c)          |
 * ├─────────────────────────────────┤
 * |        HARDWARE (TM4C123)       |  <- MCU's registers
 * └─────────────────────────────────┘
 *
 *
 * @version 0.11
 * @date 2025-07-02
 */

/**
 * @addtogroup main
 * @{
 */

/* Includes ----------------------------------------------------------------------------------------*/
#include "pll.h"
#include "tm4c123gh6pm.h"

/* Private variables -------------------------------------------------------------------------------*/
static PLL_Handle_t pll_handle;
static uint32_t ClockFreq = 0;
static bool statepin = false;
static uint32_t delay = 1;

/* Private function prototypes ---------------------------------------------------------------------*/
static void SystemConfig(void);
static void GPIO_DemoTaskConfig(void);


uint32_t registerss = 0, sequencer = 0;
uint8_t fff = 0;

/*
 *
 * @brief Main function -System Entry point
 *
 * Initializes the system and set a Clock frequency using PLL.
 *
 * @return int - Never returns
 *
 */
int main(void)
{
    SystemConfig();
    GPIO_DemoTaskConfig();
    ClockFreq = PLL_API.getPLLFrequency();

	
    while(true) {




        statepin = !statepin;
        if(statepin) {
            GPIO_PORTB_DATA_R |= (1<<2); //Enable PB2
        }
        else {
            GPIO_PORTB_DATA_R &= ~(1<<2); //Enable PB2
        }
        PLL_API.delayMs(delay);
    }
}


/*
 * 
 * @brief
 *
 */
static void SystemConfig(void)
{
	//Initialize PLL to 80 MHz
	PLL_Status_t status = PLL_API.init(&pll_handle,
	                                   MHz40);
	
	if(status != PLL_STATUS_SUCCESS) {
		while(true) {};
	}

    uint32_t PLL_Freq = PLL_API.getPLLFrequency();

}


static void GPIO_DemoTaskConfig(void)
{
	SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R1;//Clock PORTB
	while ((SYSCTL_PRGPIO_R & SYSCTL_PRGPIO_R1) == 0); // Wait for GPIO Port B to be ready
	GPIO_PORTB_DEN_R   |= (1<<2);      //Enable digital output on PB2
    GPIO_PORTB_DIR_R |= (1<<2); //PB2 as output

}

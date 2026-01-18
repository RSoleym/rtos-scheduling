/*----------------------------------------------------------------------------
 * CMSIS-RTOS 'main' function template
 *---------------------------------------------------------------------------*/

#define osObjectsPublic                     // define objects in main module
#include "osObjects.h"                      // RTOS object definitions
#include "cmsis_os.h"                       // CMSIS RTOS header file
#include <stdio.h>
#include <math.h>
#include "Board_LED.h"                  		// ::Board Support:LED

/*----------------------------------------------------------------------------
  CMSIS RTX Priority Inversion Example
  Priority Inversion  = set ENABLE_FIX = 0  (leave boost commented)
  Priority Elevation  = set ENABLE_FIX = 1  (enable temporary boost)
  Anita Tino (base), minimal edits for Part 2 demo
*----------------------------------------------------------------------------*/
//#define ENABLE_FIX  1   //Just comment out for the fix

void P1 (void const *argument);
void P2 (void const *argument);
void P3 (void const *argument);

/* P1 highest, P2 middle, P3 lowest */
osThreadDef(P1, osPriorityHigh,        1, 0);
osThreadDef(P2, osPriorityNormal,      1, 0);
osThreadDef(P3, osPriorityBelowNormal, 1, 0);

osThreadId t_main, t_P1, t_P2, t_P3;

/*busy delay */
void delay(void) {
  volatile long k, count = 0;
  for (k = 0; k < 100000; k++) {
    count++;
  }
}

/* P1: Highest priority — needs a service from P3 (lowest) */
void P1 (void const *argument) {

		LED_On(0);	
#if ENABLE_FIX
    /* Solution: temporarily boost P3 so it can finish the service promptly */
    osThreadSetPriority(t_P3, osPriorityHigh);
		osSignalSet(t_P3, 0x01);                 /* call P3 to finish the task */
   
#endif
		
		osSignalWait(0x02, osWaitForever);       /* wait for signal back from P3 so that P1 can have the resources now*/
	
#if ENABLE_FIX	
    /* restore P3's original priority after the service completes */
    osThreadSetPriority(t_P3, osPriorityBelowNormal);
#endif
		delay();
		LED_On(6);
		LED_Off(6);
    /* tiny marker pulse so you can see P1 completed a cycle */
}

/* P2: Middle priority — runs continuously (no blocking), doesn't need the resource */
void P2 (void const *argument) {
  for (;;) {
		LED_On(1); 
		LED_Off(1);
	}
}

/* P3: Lowest priority — owns the "resource" and must finish a service for P1 */
void P3 (void const *argument) {
    delay();                                 /* do something (pretend holding a resource) */
    osSignalWait(0x01, osWaitForever);       /* wait for P1's request to finish the task */
  	delay();																	/* Finish with resource*/
    osSignalSet(t_P1, 0x02);                 /* tell P1 the service is done */
}

int main(void)
{
  osKernelInitialize();
	LED_Initialize();
  t_main = osThreadGetId();
  osThreadSetPriority(t_main, osPriorityHigh);

  /* Start lowest first, then P2, then P1*/
  t_P3 = osThreadCreate(osThread(P3), NULL);
  osDelay(5);

  t_P2 = osThreadCreate(osThread(P2), NULL);
  osDelay(5);

  t_P1 = osThreadCreate(osThread(P1), NULL);

  osThreadTerminate(t_main);
  osKernelStart();

  for (;;) {}
}

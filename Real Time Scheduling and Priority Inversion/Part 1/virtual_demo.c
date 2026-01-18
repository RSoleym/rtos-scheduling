/*----------------------------------------------------------------------------
 * CMSIS-RTOS 'main' function template
 *---------------------------------------------------------------------------*/

#define osObjectsPublic                     // define objects in main module
#include "osObjects.h"                      // RTOS object definitions
#include "cmsis_os.h"                      // CMSIS RTOS header file
#include <stdio.h>
#include <math.h>
#include "Board_LED.h"                  		// ::Board Support:LED

  
void ThreadA (void const *argument); // thread function
void ThreadB (void const *argument); // thread function
void ThreadC (void const *argument); // thread function


osThreadDef (ThreadC, osPriorityHigh, 1, 0);                   // thread object
osThreadDef (ThreadB, osPriorityAboveNormal, 1, 0);            // thread object
osThreadDef (ThreadA, osPriorityNormal, 1, 0);  							 // thread object



osThreadId tid_ThreadA;
osThreadId tid_ThreadB;	
osThreadId tid_ThreadC;	

void callback(void const *param){
	switch( (uint32_t) param){
		case 1:
			osSignalSet(tid_ThreadA, 0x01);
			break;
		case 2:
			osSignalSet(tid_ThreadB, 0x02);
			break;
		case 3:
			osSignalSet(tid_ThreadC, 0x03);
			break;
	}
}
osTimerDef(timer1_handle, callback);
osTimerDef(timer2_handle, callback);
osTimerDef(timer3_handle, callback);

void delay(volatile int a){
	volatile int i;
	for(i = 0; i<a;i++){}
		
}

void ThreadA (void const *argument) {
	for (;;) {
		osSignalWait (0x01,osWaitForever);
		LED_On(0);
		//osDelay(20000);
		delay(16577000);
		LED_Off(0); 
	}
}

void ThreadB (void const *argument) {
	for (;;) 	{	
		osSignalWait (0x02,osWaitForever);
		LED_On(1);
    //osDelay(10000);		
		delay(8288700);
		LED_Off(1);
	}
}


void ThreadC (void const *argument){
	for (;;) 	{
		osSignalWait (0x03,osWaitForever);
		LED_On(2); 
		//osDelay(5000);
		delay(4144360);
		LED_Off(2);
	}
}


int main (void) {
	osTimerId timer_1 = osTimerCreate(osTimer(timer1_handle), osTimerPeriodic, (void *)1);	
	osTimerId timer_2 = osTimerCreate(osTimer(timer2_handle), osTimerPeriodic, (void *)2);
	osTimerId timer_3 = osTimerCreate(osTimer(timer3_handle), osTimerPeriodic, (void *)3);
	osKernelInitialize (); 
	
  LED_Initialize ();	
	osTimerStart(timer_1, 40000);	
	osTimerStart(timer_2, 40000);
	osTimerStart(timer_3, 20000);
	
	tid_ThreadA = osThreadCreate(osThread(ThreadA), NULL);
	tid_ThreadB = osThreadCreate(osThread(ThreadB), NULL);
  tid_ThreadC = osThreadCreate(osThread(ThreadC), NULL);
	osKernelStart ();      
	osDelay(osWaitForever);               						
	
	for (;;);
}


#include "cmsis_os.h"   // CMSIS RTOS header file
#include "GLCD.h"
#include <stdio.h>
#include "LPC17xx.h"  
#include <string.h>
/*----------------------------------------------------------------------------
 *      Sample threads
 *---------------------------------------------------------------------------*/

unsigned int a = 0;
unsigned int b = 0;
unsigned int c = 0;                                                                               
unsigned int check = 0;
 

#define __FI 1 
#define __USE_LCD 1

//ITM Stimulus Port definitions for printf //////////////////
#define ITM_Port8(n)    (*((volatile unsigned char *)(0xE0000000+4*n)))
#define ITM_Port16(n)   (*((volatile unsigned short*)(0xE0000000+4*n)))
#define ITM_Port32(n)   (*((volatile unsigned long *)(0xE0000000+4*n)))

#define DEMCR           (*((volatile unsigned long *)(0xE000EDFC)))
#define TRCENA          0x01000000

struct __FILE { int handle;  };
FILE __stdout;
FILE __stdin;

int fputc(int ch, FILE *f) {
  if (DEMCR & TRCENA) {
    while (ITM_Port32(0) == 0);
    ITM_Port8(0) = ch;
  }
  return(ch);
}
/////////////////////////////////////////////////////////

const unsigned long led_mask[] = { 1UL<<28, 1UL<<29, 1UL<<31, 1UL<< 2,
                                   1UL<< 3, 1UL<< 4, 1UL<< 5, 1UL<< 6 };

																	 
void Thread1 (void const *argument); // thread function
void Thread2 (void const *argument); // thread function
void Thread3 (void const *argument); // thread function


osThreadId tid_Thread; // thread id
osThreadDef (Thread1, osPriorityNormal, 1, 0);                   // thread object

osThreadId tid2_Thread; // thread id
osThreadDef (Thread2, osPriorityNormal, 1, 0);                   // thread object

osThreadId tid3_Thread; // thread id
osThreadDef (Thread3, osPriorityNormal, 1, 0); 								   // thread object


int Init_Thread (void) {
	LPC_GPIO1->FIODIR |= 0xB0000000;           /* LEDs on PORT1 are output      */
	LPC_GPIO2->FIODIR |= 0x0000007C;  
	#ifdef __USE_LCD
		GLCD_Init();                               /* Initialize graphical LCD (if enabled)*/

    GLCD_Clear(White);                         /* Clear graphical LCD display   */
    GLCD_SetBackColor(Blue);
    GLCD_SetTextColor(Yellow);
    GLCD_DisplayString(0, 0, __FI, (unsigned char *) "  COE718 Lab3a  ");
    GLCD_SetTextColor(White);
    GLCD_DisplayString(1, 0, __FI, (unsigned char *) "   Ramtin Soleymani   ");
    GLCD_DisplayString(2, 0, __FI, (unsigned char *) "         Thread.c         ");
    GLCD_SetBackColor(White);
    GLCD_SetTextColor(Black);
	#endif


  tid_Thread = osThreadCreate (osThread(Thread1), NULL);
	tid2_Thread = osThreadCreate (osThread(Thread2), NULL);
	tid3_Thread = osThreadCreate (osThread(Thread3), NULL);
  
	if(!tid_Thread) return(-1); return(0);
	
}


char pend1[20] = "";
char pend2[20] = "";
char pend3[20] = "";


void Thread1 (void const *argument) {
	
	for(;;) {
		a++;
		if (check != 1){
				check = 1;
				LPC_GPIO1->FIOCLR =  led_mask[1];
				LPC_GPIO1->FIOCLR =  led_mask[2];
				LPC_GPIO1->FIOSET =  led_mask[0]; // LED 0 ON
			  strcat(pend1, ".");
				#ifdef __USE_LCD
					GLCD_DisplayString(3,0, __FI, (unsigned char *)" Thread 1: Running");
					GLCD_DisplayString(4,0, __FI, (unsigned char *) pend1);
				#endif
				printf("Thread 1: Running\n");			
				printf("%s\n", pend1);
		}


		if(a == 0x00915000){
			printf("\nComplete!\n");
			#ifdef __USE_LCD
				GLCD_ClearLn(3,1);
				GLCD_DisplayString(3,0, __FI, (unsigned char *)" Thread 1: Done");
			#endif
			LPC_GPIO1->FIOCLR =  led_mask[0];
			break; 
		}
	}
}


void Thread2 (void const *argument) {
	
	for(;;) {
		b++;
		if (check != 2){
				check = 2;
				LPC_GPIO1->FIOCLR =  led_mask[2];
				LPC_GPIO1->FIOCLR =  led_mask[0];
				LPC_GPIO1->FIOSET =  led_mask[1]; // LED 1 ON
			  strcat(pend2, ".");
				#ifdef __USE_LCD
					GLCD_DisplayString(5,0, __FI, (unsigned char *)" Thread 2: Running");
					GLCD_DisplayString(6,0, __FI, (unsigned char *) pend2);
				#endif
				printf("Thread 2: Running\n");			
				printf("%s\n", pend2);
		}
		if(b == 0x00752000){
			printf("\nComplete!\n");
			#ifdef __USE_LCD
				GLCD_ClearLn(5,1);
				GLCD_DisplayString(5,0, __FI, (unsigned char *)" Thread 2: Done");
			#endif
			LPC_GPIO1->FIOCLR =  led_mask[1];
			break; 
		}
	}
}

void Thread3 (void const *argument) {
	
	for(;;) {
		c++;
		if (check != 3){
				check = 3;
				LPC_GPIO1->FIOCLR =  led_mask[0];
				LPC_GPIO1->FIOCLR =  led_mask[1];
				LPC_GPIO1->FIOSET =  led_mask[2]; // LED 2 ON
			  strcat(pend3, ".");
				#ifdef __USE_LCD
					GLCD_DisplayString(7,0, __FI, (unsigned char *)" Thread 3: Running");
					GLCD_DisplayString(8,0, __FI, (unsigned char *) pend3);
				#endif
				printf("Thread 3: Running\n");			
				printf("%s\n", pend3);
		}
		if(c == 0x00510000){
			printf("\nComplete!\n");
			#ifdef __USE_LCD
				GLCD_ClearLn(7,1);
				GLCD_DisplayString(7,0, __FI, (unsigned char *)" Thread 3: Done");
			#endif
			LPC_GPIO1->FIOCLR =  led_mask[2];
			break; 
		}
	}
}

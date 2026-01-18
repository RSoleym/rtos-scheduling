#include "cmsis_os.h"
#include "LPC17xx.h"
#include <stdio.h>
#include <math.h>
#include "GLCD.h"

#define __FI 1 
#define __USE_LCD 1


float a, b, c, d, e;
int i, x, n;
#define M_PI 3.14159265358979323846

//ITM Stimulus Port definitions for printf 
#define ITM_Port8(n)    (*((volatile unsigned char *)(0xE0000000+4*n)))
#define ITM_Port16(n)   (*((volatile unsigned short*)(0xE0000000+4*n)))
#define ITM_Port32(n)   (*((volatile unsigned long *)(0xE0000000+4*n)))

#define DEMCR           (*((volatile unsigned long *)(0xE000EDFC)))
#define TRCENA          0x01000000


const unsigned long led_mask[] = { 1UL<<28, 1UL<<29, 1UL<<31, 1UL<< 2,
                                   1UL<< 3, 1UL<< 4, 1UL<< 5, 1UL<< 6 };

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


void TaskA(void const *argument);
void TaskB(void const *argument);
void TaskC(void const *argument);
void TaskD(void const *argument);
void TaskE(void const *argument);


osThreadId tid_TaskA; 														 // thread id
osThreadDef(TaskA, osPriorityAboveNormal, 1, 0);   // Priority 2  (Medium-High)
osThreadId tid_TaskB; 														 // thread id
osThreadDef(TaskB, osPriorityNormal, 1, 0);        // Priority 3  (Medium)
osThreadId tid_TaskC;															 // thread id
osThreadDef(TaskC, osPriorityHigh, 1, 0);          // Priority 1  (Highest)
osThreadId tid_TaskD;															 // thread id
osThreadDef(TaskD, osPriorityAboveNormal, 1, 0);   // Priority 2  (Medium-High)
osThreadId tid_TaskE;															 // thread id
osThreadDef(TaskE, osPriorityNormal, 1, 0);        // Priority 3  (Medium)


int Init_Thread (void) {
	
	  LPC_GPIO1->FIODIR |= 0xB0000000;           /* LEDs on PORT1 are output      */
		LPC_GPIO2->FIODIR |= 0x0000007C;  
    GLCD_Init();                               /* Initialize graphical LCD (if enabled)*/

    GLCD_Clear(White);                         /* Clear graphical LCD display   */
    GLCD_SetBackColor(Blue);
    GLCD_SetTextColor(Yellow);
    GLCD_DisplayString(0, 0, __FI, (unsigned char *) "  COE718 Lab3b  ");
    GLCD_SetTextColor(White);
    GLCD_DisplayString(1, 0, __FI, (unsigned char *) "   Ramtin Soleymani   ");
    GLCD_DisplayString(2, 0, __FI, (unsigned char *) "         Thread.c         ");
    GLCD_SetBackColor(White);
    GLCD_SetTextColor(Black);


  tid_TaskA = osThreadCreate(osThread(TaskA), NULL);
  tid_TaskB = osThreadCreate(osThread(TaskB), NULL);
  tid_TaskC = osThreadCreate(osThread(TaskC), NULL);
  tid_TaskD = osThreadCreate(osThread(TaskD), NULL);
  tid_TaskE = osThreadCreate(osThread(TaskE), NULL);
	
	if(!tid_TaskA) return(-1); return(0);
}

char resultBoarda[25];
char resultBoardb[25];
char resultBoardc[25];
char resultBoardd[25];
char resultBoarde[25];

void delay(int i){
	int a;
	for (a = 0; a < i; a++){}
}

void TaskA(void const *argument) { 
  for (x = 0; x <= 256; x++) {
    a += (x + (x + 2));
  }
	delay(10000000);
  LPC_GPIO1->FIOSET =  led_mask[0];
	sprintf(resultBoarda, "TaskA: %f.0", a);
	GLCD_DisplayString(4, 0, 1, (unsigned char *) resultBoarda);
}

void TaskB(void const *argument) {
  for (n = 1; n <= 16; n++) {
    float factorial = 1;
    for (i = 1; i <= n; i++)
      factorial *= i;
    b += pow(2, n) / factorial;
  }
	delay(10000000);
	LPC_GPIO1->FIOSET =  led_mask[1];
	sprintf(resultBoardb, "TaskB: %.4f", b);
	GLCD_DisplayString(5, 0, 1, (unsigned char *) resultBoardb);
  printf("Task B done. B = %f\n", b);
}


void TaskC(void const *argument) {
  for (n = 1; n <= 16; n++) {
    c += ((float)(n + 1) / n);
  }
	delay(10000000);
	LPC_GPIO1->FIOSET =  led_mask[2];
	sprintf(resultBoardc, "TaskC: %.4f", c);
	GLCD_DisplayString(6, 0, 1, (unsigned char *) resultBoardc);
  printf("Task C done. C = %f\n", c);
}


void TaskD(void const *argument) {
  d = 1.0;
  for (n = 1; n <= 5; n++) {
    d += pow(5, n) / pow(n, n + 1);
  }
	delay(10000000);
	LPC_GPIO2->FIOSET =  led_mask[3];
	sprintf(resultBoardd, "TaskD: %.4f", d);
	GLCD_DisplayString(7, 0, 1, (unsigned char *) resultBoardd);
  printf("Task D done. D = %f\n", d);
}

void TaskE(void const *argument) {
  float r = 2.0;
  for (n = 1; n <= 12; n++) {
    e += n * M_PI * r * r;
  }
	delay(10000000);
	LPC_GPIO2->FIOSET =  led_mask[4];
	sprintf(resultBoarde, "TaskE: %.4f", e);
	GLCD_DisplayString(8, 0, 1, (unsigned char *) resultBoarde);
  printf("Task E done. E = %f\n", e);
}

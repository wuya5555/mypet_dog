#ifndef __PWM_H
#define __PWM_H

#include "stm32f10x.h"

void Timer_Init(void);
void PWM_SetCompare1(uint16_t Compare);
void PWM_SetCompare2(uint16_t Compare);
void PWM_SetCompare3(uint16_t Compare);
void PWM_SetCompare4(uint16_t Compare);

void Servo_angle1(float angle);    /* PA0 */
void Servo_angle2(float angle);   /* PA1 */
void Servo_angle3(float angle);   /* PA2 */
void Servo_angle4(float angle);   /* PA3 */
void Servo_angle5(float angle); 

void PWM_LED1(uint16_t Compare);//PA0
void PWM_LED2(uint16_t Compare);//PA6

#endif

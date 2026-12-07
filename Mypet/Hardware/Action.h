#ifndef __ACTION_H
#define __ACTION_H

#include "stm32f10x.h"

/* 尾巴舵机固定在 TIM3_CH1 -> PA6，不需要再靠宏选通道 */

/* 标准舵机：0.5ms~2.5ms 高电平，对应 CCR 500~2500，中位 1500 */
#define SERVO_MIN      500
#define SERVO_MAX      2500
#define SERVO_MID      1500

/* 摆动幅度（CCR 计数，300 约等于 ±27 度）与单步步长 */
#define TAIL_SWING     300
#define TAIL_STEP      50

void Action_SwingTail(void);
void Action_relaxed_getdowm(void);
void Action_upright(void);
void Action_getdowm(void);
void Action_sit(void);
void Action_advance(void);
void Action_back(void);
void Action_Lrotation(void);
void Action_Rrotation(void);
void Action_Swing(void);
void Action_JumpU(void);
void Action_JumpD(void);
void Action_upright2(void);
void Action_Hello(void);
void Action_stretch(void);
void Action_Lstretch(void);
void PetAction_Perform(void);
void PetAction_Judgmengt(uint8_t Serial_type);

#endif

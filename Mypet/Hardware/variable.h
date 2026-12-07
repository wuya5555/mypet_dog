#ifndef variable_H
#define variable_H

#define Chongfunumber 2          //动作重复次数、前进后退左转右转
#define SwingRepeatnumber 3      //摇摆重复次数
#define HelloRepeatnumber 4     //打招呼重复次数
extern uint16_t PAnumbers;       //动作重复次数
extern uint16_t speed_ms; // 摇尾巴每走 1 度停多少毫秒

extern uint16_t TiaoTurn;             //向前跳
extern uint16_t TiaoTurn2;            //向后跳
extern volatile uint16_t Action_Mode;   //动作模式,上电后是站立状态
extern volatile uint16_t SpeedDelay;  //运动速度
extern volatile uint16_t SwingDelay;    //摇摆速度
extern volatile uint16_t Face_Mode;     //表情切换，上电是两个眼睛表情
extern uint8_t WeiBa_Bit;      //摇尾巴判断
extern uint8_t WeiBa_Value;   //摇尾巴的compare值
extern int8_t WeiBa_Dir;       //摇尾巴方向判断
extern volatile uint16_t Sustainedmove; //持续运动
extern volatile uint16_t RxData_Voice;        //语音串口接收数据变量
extern uint16_t RxData_Blue;   //蓝牙串口接收数据变量

/*呼吸灯相关*/
extern uint16_t Time;            //呼吸灯间隔时间
extern uint16_t HuXi;            //呼吸灯输出脉冲数
extern uint16_t PanDuan;         //呼吸灯模式
extern uint16_t Wait;            //间隔时间
extern uint16_t AllLed;          //开启灯光
extern uint16_t BreatheLed;    //开启呼吸灯

extern float Battery_Value;
extern uint16_t temp;            //每200ms测得的当前电量
extern uint16_t temp1;           //每20ms测得的当前电量
extern volatile uint16_t CurBattery;      //当前电量
extern uint8_t Battery_num;      //获取电量采样次数
extern volatile uint8_t Battery_Bit;
#endif // variable_H

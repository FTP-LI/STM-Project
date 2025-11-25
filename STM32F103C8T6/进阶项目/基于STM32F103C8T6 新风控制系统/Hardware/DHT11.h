#ifndef _DHT11_H_
#define _DHT11_H_

#include "stm32f10x.h"                  // Device header

#define  DHT11_DAT_1   		GPIO_SetBits(GPIOA,GPIO_Pin_2)
#define  DHT11_DAT_0   		GPIO_ResetBits(GPIOA,GPIO_Pin_2)
#define  DHT11_DAT_Read   GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_2)

extern uint8_t RH,RL,TH,TL; 

/**********************************
函数声明
**********************************/
void start(void);//开始信号 					  
uint8_t receive_byte(void);//接收一个字节// 
void receive(void);//接收数据// 


#endif

#include "stm32f10x.h"                  // Device header
#include "delay.h"
#include "OLED.h"
#include "key.h"
#include "AD.h"//ADC
#include "Serial.h"//串口设计
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>

void OLED_ShowStart(void)
{
    uint8_t i;
    OLED_ShowChineseString(2,2,4,8);
    for(i=0;i<2;i++)
    {  
        OLED_ShowString(2,13,".");
        Delay_ms(300);
        OLED_ShowString(2,14,".");
        Delay_ms(300);  
        OLED_ShowString(2,15,".");
        Delay_ms(300);
        OLED_ShowString(2,13,"   ");
        Delay_ms(300); 
    }
    OLED_Clear();
}

void OLED_ShowMain(void)
{
    OLED_ShowChineseString(1,2,0,5);
    OLED_ShowChineseString(2,1,11,14);
    OLED_ShowChineseString(3,1,15,15);
    OLED_ShowChineseString(3,2,12,14);
    OLED_ShowChineseString(4,1,16,16);
    OLED_ShowChineseString(4,2,12,14);
    OLED_ShowString(2,9,":");
    OLED_ShowString(3,9,":");
    OLED_ShowString(4,9,":");
}


//数据标记AD_Value[1~3]分别为 3->左麦克风 2->中麦克风 1->右麦克风
//OLED_ShowNum(3,8,AD_Value[0],4);

int main(void)
{
    Serial_Init();
    AD_Init();
	OLED_Init();
    //设备初始化
	OLED_ShowStart();
    OLED_ShowMain();
    
    //显示初始化
	while(1)
    {
        OLED_ShowNum(2,12,AD_Value[3],4);
        OLED_ShowNum(3,12,AD_Value[2],4);
        OLED_ShowNum(4,12,AD_Value[1],4);
        Serial_SendString("L:");
        Serial_SendNumber(AD_Value[3],6);
        Serial_SendString("M:");
        Serial_SendNumber(AD_Value[2],6);
        Serial_SendString("R:");
        Serial_SendNumber(AD_Value[1],6);
    }
}	

#include "stm32f10x.h"                  // Device header
#include "delay.h"
#include "OLED.h"
#include "key.h"
#include "AD.h"//ADC
#include "Serial.h"//串口设计
#include "BEE.h"

uint16_t vota_H,vota_L,ec;

void OLED_ShowStart(void)//初始化部分
{
    uint8_t i;
    OLED_ShowChineseString(2,3,0,2);
    for(i=0;i<2;i++)
    {  
        OLED_ShowString(2,11,".");
        Delay_ms(300);
        OLED_ShowString(2,12,".");
        Delay_ms(300);  
        OLED_ShowString(2,13,".");
        Delay_ms(300);
        OLED_ShowString(2,11,"   ");
        Delay_ms(300); 
    }
    OLED_ShowChineseString(3,3,0,1);
    OLED_ShowChineseString(3,5,11,11);
    OLED_ShowChineseString(3,6,7,7);
    Delay_ms(1000); 
    OLED_Clear();
}


void OLED_ShowMain(void)
{
    OLED_ShowChineseString(1,1,3,7);
    OLED_ShowChineseString(1,6,1,1);
    OLED_ShowChineseString(1,7,8,8);//标题
    
    OLED_ShowChineseString(2,1,14,15);//实时第一行
    OLED_ShowChineseString(2,3,3,3);
    OLED_ShowChineseString(2,4,16,16);
    OLED_ShowString(2,9,":");
    
    OLED_ShowChineseString(3,1,14,15);//第二行
    OLED_ShowChineseString(3,3,3,3);
    OLED_ShowChineseString(3,4,17,17);
    OLED_ShowString(3,9,":");
    
    OLED_ShowChineseString(4,1,14,15);//第二行
    OLED_ShowChineseString(4,3,9,10);
    OLED_ShowString(4,9,":");
}

void Data_Update(void)
{
    Serial_SendString("T:");
    Serial_SendNumber(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0),1);
    Serial_SendString("V:");
    Serial_SendNumber(AD_Value[0] * 0.375,4);
    Serial_SendString("A:");
    Serial_SendNumber(AD_Value[0] * 0.312,4);
    //上传数据
    
    vota_H = AD_Value[0] * 0.374 / 100;
    vota_L = AD_Value[0] * 0.374 - vota_H*100;
    OLED_ShowNum(2,10, vota_H,2);//电压更新
    OLED_ShowString(2,12,".");        
    OLED_ShowNum(2,13, vota_L,2);//电压更新（V）
    
    ec = AD_Value[0] * 0.312;
    OLED_ShowNum(3,10, ec,4);//电流更新（MA）
    //更新OLED
}

void normal(void)
{
    OLED_ShowChineseString(4,6,11,11);
    OLED_ShowChineseString(4,7,7,7);
}
void abnormal(void)
{
    OLED_ShowChineseString(4,6,12,13);
}

int main(void)
{
    uint16_t time = 0;
    uint16_t KEY = 0;
    uint16_t time_T = 0;
    uint16_t KEY_T = 0;
    
    Serial_Init();
    AD_Init();
	OLED_Init();
    Key_Init();
    BEE_Init();
    
    
    //设备初始化
	OLED_ShowStart();
    OLED_ShowMain();
    
//    BEE_ON();
    
    //显示初始化
	while(1)
    {
        Data_Update();//数据更新
        if(AD_Value[0] * 0.375 > 1100)
        {
            time +=1;
            if(time > 630)//超时报警
            {
                abnormal();
                BEE_ON();
                time_T += 1;
                if(time_T > 10000)
                {
                    time_T = 0;
                    time = 0;
                    BEE_OFF();
                }
            }
            if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_0) == 1 || KEY > 10)//位置异常报警
            {
                KEY += 1;
                if(KEY > 10)
                {
                    abnormal();
                    BEE_ON();
                    KEY_T += 1;
                    if(KEY_T > 10)
                    {
                    KEY_T = 0;
                    KEY = 0;
                    BEE_OFF();
                    } 
                }
            }
        }
        else
        {
            BEE_OFF();
            normal();
            time = 0;
            KEY = 0;
        }
        
        

    }
}	

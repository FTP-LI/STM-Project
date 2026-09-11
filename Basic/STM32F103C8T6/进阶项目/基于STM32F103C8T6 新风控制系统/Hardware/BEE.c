#include "BEE.h"

void BEE_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_Iitstructure;
	GPIO_Iitstructure.GPIO_Mode = GPIO_Mode_Out_PP;//推挽输出模式
	GPIO_Iitstructure.GPIO_Pin = GPIO_Pin_4;//启用1、2引脚
	GPIO_Iitstructure.GPIO_Speed = GPIO_Speed_50MHz;//引脚速度50MHz
	GPIO_Init(GPIOA,&GPIO_Iitstructure);
	
	GPIO_SetBits(GPIOA,GPIO_Pin_4);//初始化引脚，默认为低电平，设置为高
}

void BEE_ON(void)
{
	GPIO_ResetBits(GPIOA,GPIO_Pin_4);//设置为低电平
}

void BEE_OFF(void)
{
	GPIO_SetBits(GPIOA,GPIO_Pin_4);//设置为高电平
}

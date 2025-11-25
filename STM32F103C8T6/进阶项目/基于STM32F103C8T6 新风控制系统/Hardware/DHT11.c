#include "DHT11.h"
#include "Delay.h"
uint8_t data_byte; 
uint8_t RH,RL,TH,TL; 

//接线
//DHT11 ---------------------------------STM32F103C8T6
//VCC------------------------------------5V
//GND------------------------------------GND
//OUT------------------------------------PB5

//DHT11配置为输出模式，引脚是GPIOB_5
void  DHT11_OUT_GPIO_Config()
{
			GPIO_InitTypeDef GPIO_InitStructure;
			RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOA, ENABLE);

			GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
			GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
			GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
			GPIO_Init(GPIOA, &GPIO_InitStructure);
	
}
//DHT11配置为上拉输入模式，引脚是GPIOB_5
void  DHT11_IN_GPIO_Config()
{
			GPIO_InitTypeDef GPIO_InitStructure;
			RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOA, ENABLE);

			GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
			GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
			GPIO_Init(GPIOA, &GPIO_InitStructure);
	
}

//unsigned char R_DatBuf[6]={0};
//unsigned char T_DatBuf[6]={0};
//void dat_dis()//温湿度数据处理转为字符串
//{
//    R_DatBuf[0]='R';
//    R_DatBuf[1]=':';
//    R_DatBuf[2]=RH/10+0x30;
//    R_DatBuf[3]=RH%10+0x30;
//    R_DatBuf[4]='%';    
//    R_DatBuf[5]='\0'; 

//    T_DatBuf[0]='T';
//    T_DatBuf[1]=':';
//    T_DatBuf[2]=TH/10+0x30;
//    T_DatBuf[3]=TH%10+0x30;
//    T_DatBuf[4]='C';    
//    T_DatBuf[5]='\0';
//    
//}

void start(void)//开始信号 

{ 
      DHT11_OUT_GPIO_Config();
      DHT11_DAT_1; 

      Delay_us(20); 

      DHT11_DAT_0; 

      Delay_ms(23);// 主机把总线拉低必须大于18ms保证DHT11能检测到起始信号 

      DHT11_DAT_1;    //发送开始信号结束后拉高电平延时20-40us 

      Delay_us(30); //

 

} 

uint8_t receive_byte(void)//接收一个字节// 

{ 

  uint8_t i,temp; 
	DHT11_IN_GPIO_Config();
  for(i=0;i<8;i++)//接收8bit的数据 

  { 

			while(!DHT11_DAT_Read);//等待50us的低电平开始信号结束 

			Delay_us(40);//开始信号结束之后延时40us再判断总线电平
 
			if(DHT11_DAT_Read) 
			{

					temp=1; //如果26us-28us之后还为高电平则表示接收的数据为'1' 
			}
			else
			{
					temp=0;
			}
				while(DHT11_DAT_Read);//等待数据信号高电平'0'为26us-28us'1'为70us 

			data_byte<<=1;//接收的数据为高位在前右移 

			 data_byte|=temp; 

  } 

  return data_byte; 

} 

    

void receive(void)//接收数据// 

{ 

    uint8_t T_H,T_L,R_H,R_L,check,num_check; 

    start();//开始信号// 
    DHT11_IN_GPIO_Config();
    DHT11_DAT_1;   //主机设为输入判断从机DHT11响应信号 

  if(!DHT11_DAT_Read)//判断从机是否有低电平响应信号// 

  {  
			while(!DHT11_DAT_Read);//判断从机发出 80us 的低电平响应信号是否结束// 

			while(DHT11_DAT_Read);//判断从机发出 80us 的高电平是否结束如结束则主机进入数据接收状态 

			R_H=receive_byte();//湿度高位 

			R_L=receive_byte();//湿度低位 

			T_H=receive_byte();//温度高位 

			T_L=receive_byte();//温度低位 

			check=receive_byte();//校验位 

			while(!DHT11_DAT_Read); //当最后一bit数据接完毕后从机拉低电平50us// 
			DHT11_OUT_GPIO_Config();
			DHT11_DAT_1;//总线由上拉电阻拉高进入空闲状态 

			num_check=R_H+R_L+T_H+T_L; 

			if(num_check==check)//判断读到的四个数据之和是否与校验位相同 

			{ 

				 RH=R_H; 

				 RL=R_L; 

				 TH=T_H; 

				 TL=T_L; 

				 check=num_check; 

			} 
  } 
} 

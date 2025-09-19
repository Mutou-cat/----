#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "menu.h"
#include "Key.h"
#include "Buzzer.h"
#include "Timer.h"
#include "Serial.h"
#include "Flash.h"
#include "Servo.h"
#include "RC522.h"

/*   RFID_RC522,ZW101指纹门禁系统   */
/*   接线： 
			RC522模块：RST接PB11；MISO接PB10； MOSI接PB1；SCK接PB0；SDA接PA7；
			0.96寸OLED:scl接PB8，sda接PB9；
		    有源蜂鸣器：I/O接PA4；
		    180度舵机：信号线接PA1(5V电源驱动)；
            ZW101 RX接A2，Tx接A3
			按键1：PB15； 按键2：A10；按键3：PA15*/
extern uint8_t Mode;//指纹添加、删除、清空模式标识符，用于在串口中断中接受不同应答包
extern uint8_t Finger_Result;//指纹应答包处理后结果标志位
uint8_t UID[4],Temp[4];//临时变量，前者储存卡数据，后者储存卡类别
//对指纹操作的模式，1为自动识别。2为添加。3为删除
unsigned char RxData[200];        // 接收数据缓冲区
extern uint8_t dataIndex ;
//自动识别指令
unsigned char Auto_Check[17] = {0xEF, 0x01, 0xFF, 0xFF, 0xFF, 0xFF,0x01, 0x00, 0x08, 0x32, 0x02, 0xFF,
0xFF, 0x00, 0x00, 0x02, 0x3B};
//取消自动识别指令
unsigned char Cancel[12]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x03,0x30,0x00,0x34};

uint8_t UI1[4]={0xFF,0xFF,0xFF,0xFF};		 	//卡1ID号
uint8_t UI2[4]={0xFF,0xFF,0xFF,0xFF};	 		//卡2ID号
uint8_t UI3[4]={0xFF,0xFF,0xFF,0xFF};			//卡3ID号
uint8_t UI4[4]={0xFF,0xFF,0xFF,0xFF};			//卡4ID号


void RC522_Check();
void Read_CardData();
void ZW101_Check();

//主页面显示（当按下键“3”，进入一级菜单）
void menu0()
{
    while(1)
    {
       OLED_ShowImage (0,0,128,64,Diode);
       OLED_ShowString (0,0,"   米奇妙妙屋   ",OLED_8X16);
       OLED_Update ();
       RC522_Check();
       ZW101_Check();
       if(Key_GetNum()==3)
        {
            Serial_SendArray(Cancel,12);//取消指纹验证
            OLED_Clear();
            OLED_Update();
            
            return;
        } 
    }
}
int main(void)
{
    uint8_t menu1,menu2;//接受不同菜单下选项的返回值
    //初始化
    Key_Init();
    OLED_Init();
    Buzzer_Init();
    RFID_Init();
    Servo_Init();
    Serial2_Init ();
    Servo_SetAngle(0);
    Buzzer_Init();
    Read_CardData();
    //Timer3_Init ();


    
   while(1)
   {
       menu0();//主页，按下键“3”跳出进入一级菜单
       while(1)
       {
           menu1=menu_1();
           if(menu1==1){break;}//退回主页
           if(menu1==2)//进入卡片管理菜单
            {
                while(1)
                {
                    menu2=menu_2_Card();
                    if(menu2==1){break;}//不处理，退回主页
                    if(menu2==2){menu1_1_1();}    
                    if(menu2==3){menu1_1_2();}
                    if(menu2==4){menu1_1_3();}
                }
            }
           if(menu1==3)//进入指纹管理菜单
           {
               while(1)
                {
                    menu2=menu_2_Finger();
                    if(menu2==1){break;}
                    if(menu2==2){menu1_2_1();}    
                    if(menu2==3){menu1_2_2();}           
                    if(menu2==4){menu1_2_3();}
                }
           }
       }   
   }
}

void RC522_Check()
{
   
    uint8_t cardno;
   
    if (PcdRequest(REQ_ALL, Temp) == MI_OK)
	{
       
		if (PcdAnticoll(UID) == MI_OK)
		{
			cardno=0;	
			if(UID[0]==UI1[0]&&UID[1]==UI1[1]&&UID[2]==UI1[2]&&UID[3]==UI1[3])
			{
				cardno=1;
			}
			else if(UID[0]==UI2[0]&&UID[1]==UI2[1]&&UID[2]==UI2[2]&&UID[3]==UI2[3])
			{
				cardno=2;
			}
			else if(UID[0]==UI2[0]&&UID[1]==UI2[1]&&UID[2]==UI2[2]&&UID[3]==UI2[3])
			{
				cardno=3;
			}
			else if(UID[0]==UI4[0]&&UID[1]==UI4[1]&&UID[2]==UI4[2]&&UID[3]==UI4[3])
			{
				cardno=4;
			}			
			else cardno = 0;
		}
		else cardno = 5;
	}
	else cardno = 6;
	if(cardno == 0)			//如果为0，表示“卡片错误”，系统中没有这张卡
	{
        OLED_Clear();
		OLED_ShowString(0,0,"   Error card   ",OLED_8X16);
         OLED_ShowImage (0,16,128,48,HaHa);
        OLED_Update();
        Buzzer_Mode_2();
		WaitCardOff();		//等待卡片移
		Delay_ms(1000);
	}
	else if(cardno==1||cardno==2||cardno==3||cardno == 4)	//如果卡编号为1-4，说明是系统中的4张卡
	{	
        OLED_Clear();
		OLED_ShowString(0,0,"The CardID is:  ",OLED_8X16);
		OLED_ShowNum(113,0,cardno,1,OLED_8X16);
       OLED_ShowImage (0,16,128,48,HaHa);
        OLED_Update();
		Buzzer_Mode_1();
		Servo_SetAngle(90);	
		WaitCardOff();			//等待卡片移开
		Delay_ms(1500);
		Servo_SetAngle(0);
	}	
}

//从flash中读取各卡信息
void Read_CardData()
{
	UI1[0]=FLASH_R(FLASH_ADDR1);
	UI1[1]=FLASH_R(FLASH_ADDR1+2);
	UI1[2]=FLASH_R(FLASH_ADDR1+4);
	UI1[3]=FLASH_R(FLASH_ADDR1+6);
	
	UI2[0]=FLASH_R(FLASH_ADDR2);
	UI2[1]=FLASH_R(FLASH_ADDR2+2);
	UI2[2]=FLASH_R(FLASH_ADDR2+4);
	UI2[3]=FLASH_R(FLASH_ADDR2+6);
    
    UI3[0]=FLASH_R(FLASH_ADDR3);
	UI3[1]=FLASH_R(FLASH_ADDR3+2);
	UI3[2]=FLASH_R(FLASH_ADDR3+4);
	UI3[3]=FLASH_R(FLASH_ADDR3+6);
    
    UI4[0]=FLASH_R(FLASH_ADDR4);
	UI4[1]=FLASH_R(FLASH_ADDR4+2);
	UI4[2]=FLASH_R(FLASH_ADDR4+4);
	UI4[3]=FLASH_R(FLASH_ADDR4+6);
	
}
void ZW101_Check()
{
    Serial_SendArray(Auto_Check, 17);   // 发送指令数据包
    Delay_ms(150);                 // 延迟 150 毫秒，
    if (Finger_Result == 1)
    {
        OLED_Clear();
        OLED_ShowString(0,0,"    指纹 OK!    ",OLED_8X16 );
        OLED_ShowImage (0,16,128,48,HaHa);
        OLED_Update ();
        Buzzer_Mode_1();
        Servo_SetAngle(90);
        Delay_ms(1500);
        Finger_Result = 0;                // 重置 
        Servo_SetAngle(0);
    }
}

//// 定时器3中断服务函数，定时清零 o 和 dataIndex 防止误判
//void TIM3_IRQHandler(void)
//{
//    // 检查定时器更新中断标志位
//    if (TIM_GetITStatus(TIM3, TIM_IT_Update) == SET)
//    {        
//        //dataIndex = 0;                // 重置索引，避免数据包残留
//        TIM_ClearITPendingBit(TIM3, TIM_IT_Update); // 清除中断标志位
//    }
//}

void USART2_IRQHandler(void)
{
	if(Mode==1)//自动识别
	{
		// 检查接收数据寄存器非空中断标志
		if (USART_GetITStatus(USART2, USART_IT_RXNE) == SET)
		{
			RxData[dataIndex++] = USART_ReceiveData(USART2); // 读取接收到的数据存入缓冲区
			// 如果数据包开头不为 0xEF，则复位 dataIndex
			if (RxData[0] != 0xEF)
			{
				dataIndex = 0;
			}
			// 检查是否接收了完整数据包
			if (dataIndex == 51) 
            {
				// 校验数据包的特定位置是否符合预期值
				if (RxData[8] == 0x08 && RxData[9] == 0x00 && 
					RxData[25] == 0x08 && RxData[26] == 0x00 && 
					RxData[42] == 0x08 && RxData[43] == 0x00)
				{
					dataIndex = 0;          // 重置索引
					Finger_Result= 1;                // 表示成功与指纹库匹配
				}
				else
				{
					dataIndex = 0;
				}
			}
		}
		USART_ClearITPendingBit(USART2, USART_IT_RXNE); // 清除中断标志位
    }
	else if(Mode==2)
	{
		// 检查接收数据寄存器非空中断标志
		if (USART_GetITStatus(USART2, USART_IT_RXNE) == SET)
		{
			RxData[dataIndex++] = USART_ReceiveData(USART2); // 读取接收到的数据存入缓冲区
			// 如果数据包开头不为 0xEF，则复位 dataIndex
			if (RxData[0] != 0xEF)
			{
				dataIndex = 0;
			}
			// 检查是否接收了完整数据包
			if (dataIndex == 154) 
            {
                
				// 校验数据包的特定位置是否符合预期值
				if (RxData[149] == 0x00 && RxData[150] == 0x05 && RxData[151] == 0xF1  )
				{
					dataIndex = 0;          // 重置索引
					Finger_Result = 0x02; //表示成功录入
				}
				else if(RxData[149] == 0x27 && RxData[150] == 0x05 && RxData[151] == 0xF1  )
				{
					dataIndex = 0;          // 重置索引
					Finger_Result=0x03; //表示指纹已存在
				}
                
//                if(RxData[149] == 0x27 && RxData[150] == 0x05 && RxData[151] == 0xF1  )
//				{
//					//dataIndex = 0;          // 重置索引
//					Finger_Result=0x03; //表示指纹已存在
//				}
                
			}
            
//            if(dataIndex == 168)
//            {
//                
//                if (RxData[149] == 0x00 && RxData[150] == 0x05 && RxData[151] == 0xF1  )
//				{
//					//dataIndex = 0;          // 重置索引
//					Finger_Result = 0x02; //表示成功录入
//				}
//            }
		}
		USART_ClearITPendingBit(USART2, USART_IT_RXNE); // 清除中断标志位
	}
    else if(Mode==3)
	{
		// 检查接收数据寄存器非空中断标志
		if (USART_GetITStatus(USART2, USART_IT_RXNE) == SET)
		{
			RxData[dataIndex++] = USART_ReceiveData(USART2); // 读取接收到的数据存入缓冲区
			// 如果数据包开头不为 0xEF，则复位 dataIndex
			if (RxData[0] != 0xEF)
			{
				dataIndex = 0;
			}
			// 检查是否接收了完整数据包
			if (dataIndex == 12) 
            {
				// 校验数据包的特定位置是否符合预期值
				if (RxData[8] == 0x03&&RxData[9] == 0x00)
				{
					dataIndex = 0;          // 重置索引
					Finger_Result=0x04; //表示成功删除
				}
				else
				{
                    Finger_Result=0x05; //表示删除失败
					dataIndex = 0;
				}
			}
		}
		USART_ClearITPendingBit(USART2, USART_IT_RXNE); // 清除中断标志位
	}
}

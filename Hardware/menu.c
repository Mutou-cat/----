#include "stm32f10x.h"                  // Device header
#include "Key.h"
#include "OLED.h"
#include "menu.h"
#include "Flash.h"
#include "RC522.h"
#include "Serial.h"
uint8_t KeyNum;
uint8_t DirecFlag=1;
uint8_t flag=2;
uint8_t Mode=1, Finger_Result = 0;
uint8_t dataIndex=0;
//注册0-3号指纹的指令
//0011 1001
unsigned char Register_0[17]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x08,0x31,0x00,
0x00,0x03,0x00,0x39,0x00,0x76};
unsigned char Register_1[17]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x08,0x31,0x00,
0x01,0x03,0x00,0x39,0x00,0x77};
unsigned char Register_2[17]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x08,0x31,0x00,
0x02,0x03,0x00,0x39,0x00,0x78};
unsigned char Register_3[17]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x08,0x31,0x00,
0x03,0x03,0x00,0x39,0x00,0x79};

//删除0-3号指纹的指令
unsigned char Delete_0[16]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x07,0x0C,0x00,
0x00,0x00,0x01,0x00,0x15};
unsigned char Delete_1[16]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x07,0x0C,0x00,
0x01,0x00,0x01,0x00,0x16};
unsigned char Delete_2[16]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x07,0x0C,0x00,
0x02,0x00,0x01,0x00,0x17};
unsigned char Delete_3[16]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x07,0x0C,0x00,
0x03,0x00,0x01,0x00,0x18};
unsigned char Delete_All[16]={0xEF,0x01,0xFF,0xFF,0xFF,0xFF,0x01,0x00,0x07,0x0C,0x00,
0x00,0x00,0x04,0x00,0x18};

//主菜单
uint8_t menu_1()
{

	while(1)
	{
		KeyNum=Key_GetNum();
		
		if(KeyNum==1)
		{
            DirecFlag=0;//向下动画标志位
			flag--;
			if(flag<=0){flag=3;}
            OLED_AnimUpdate();
		}
        if(KeyNum==2)
		{
            DirecFlag=1;//向上动画标志位
			flag++;
			if(flag>3){flag=1;}
            OLED_AnimUpdate();
		}
		if(KeyNum==3)
		{
            OLED_Clear();
            OLED_Update();
            OLED_AnimUpdate();
            return flag;	
		}
		switch(flag)
        {
            case 1:
            {
                OLED_ShowString(0,0,"<-    菜单     ",OLED_8X16);
                OLED_ShowString(0,16,"卡片管理        ",OLED_8X16);
                OLED_ShowString(0,32,"指纹管理        ",OLED_8X16);
                if(DirecFlag==0){OLED_Animation(0,16,64,16,0,0,16,16);}
                if(DirecFlag==1){OLED_Animation(0,0,0,0,0,0,16,16);}
                break;
            }
            case 2:
            {
                OLED_ShowString(0,0,"<-    菜单     ",OLED_8X16);
                OLED_ShowString(0,16,"卡片管理        ",OLED_8X16);
                OLED_ShowString(0,32,"指纹管理        ",OLED_8X16);
                if(DirecFlag==0){OLED_Animation(0,32,16,16,0,16,64,16);}
                if(DirecFlag==1){OLED_Animation(0,0,16,16,0,16,64,16);}
                break;
            }
            case 3:
            {
                OLED_ShowString(0,0,"<-    菜单     ",OLED_8X16);
                OLED_ShowString(0,16,"卡片管理        ",OLED_8X16);
                OLED_ShowString(0,32,"指纹管理        ",OLED_8X16);
                if(DirecFlag==0){OLED_Animation(0,48,0,0,0,32,64,16);}
                if(DirecFlag==1){OLED_Animation(0,16,64,16,0,32,64,16);}
                break;
            }
        }	
	}
}

//关于卡片的二级菜单
uint8_t menu_2_Card()
{
    uint8_t CardFlag=2;//选项位置标志位，默认在第二行

    while(1)
	{
		KeyNum=Key_GetNum();
		
		if(KeyNum==1)
		{
            DirecFlag=0;
			CardFlag--;
			if(CardFlag<=0){CardFlag=4;}
            OLED_AnimUpdate();
		}
        if(KeyNum==2)
		{
            DirecFlag=1;
			CardFlag++;
			if(CardFlag>4){CardFlag=1;}
            OLED_AnimUpdate();
		}
		if(KeyNum==3)
		{
            OLED_Clear();
            OLED_Update();
            OLED_AnimUpdate();
            return CardFlag;
		}
		switch(CardFlag)
        {
            case 1:
            {
                OLED_ShowString(0,0,"<-  卡片管理    ",OLED_8X16);
                OLED_ShowString(0,16,"添加卡片        ",OLED_8X16);
                OLED_ShowString(0,32,"删除卡片        ",OLED_8X16);
                OLED_ShowString(0,48,"清空所有        ",OLED_8X16);
                if(DirecFlag==0){OLED_Animation(0,16,64,16,0,0,16,16);}
                if(DirecFlag==1){OLED_Animation(0,0,0,0,0,0,16,16);}
                break;
            }
            case 2:
            {
                OLED_ShowString(0,0,"<-  卡片管理    ",OLED_8X16);
                OLED_ShowString(0,16,"添加卡片        ",OLED_8X16);
                OLED_ShowString(0,32,"删除卡片        ",OLED_8X16);
                OLED_ShowString(0,48,"清空所有        ",OLED_8X16);
                if(DirecFlag==0){OLED_Animation(0,32,16,16,0,16,64,16);}
                if(DirecFlag==1){OLED_Animation(0,0,16,16,0,16,64,16);}
                break;
            }
            case 3:
            {
                OLED_ShowString(0,0,"<-  卡片管理    ",OLED_8X16);
                OLED_ShowString(0,16,"添加卡片        ",OLED_8X16);
                OLED_ShowString(0,32,"删除卡片        ",OLED_8X16);
                OLED_ShowString(0,48,"清空所有        ",OLED_8X16);
                if(DirecFlag==0){OLED_Animation(0,48,64,16,0,32,64,16);}
                if(DirecFlag==1){OLED_Animation(0,16,64,16,0,32,64,16);}
                break;
            }
            case 4:
            {
                OLED_ShowString(0,0,"<-  卡片管理    ",OLED_8X16);
                OLED_ShowString(0,16,"添加卡片        ",OLED_8X16);
                OLED_ShowString(0,32,"删除卡片        ",OLED_8X16);
                OLED_ShowString(0,48,"清空所有        ",OLED_8X16);
                if(DirecFlag==0){OLED_Animation(0,63,0,0,0,48,64,16);}
                if(DirecFlag==1){OLED_Animation(0,32,64,16,0,48,64,16);}
                break;
            }
        }	
    }
}


//关于指纹的二级菜单
uint8_t menu_2_Finger()
{
    uint8_t FingerFlag=2;//选项标志位，默认在第二行
    while(1)
	{
		KeyNum=Key_GetNum();//获取按键值
		if(KeyNum==1)
		{
            DirecFlag=0;
			FingerFlag--;
			if(FingerFlag<=0){FingerFlag=4;}
            OLED_AnimUpdate();
		}
        if(KeyNum==2)
		{
            DirecFlag=1;
			FingerFlag++;
			if(FingerFlag>4){FingerFlag=1;}
            OLED_AnimUpdate();
		}
		if(KeyNum==3)
		{
            OLED_Clear();
            OLED_Update();
            OLED_AnimUpdate();
           	return FingerFlag;
		}
       
		switch(FingerFlag)
        {
            case 1:
            {
                OLED_ShowString(0,0,"<-  指纹管理    ",OLED_8X16);
                OLED_ShowString(0,16,"添加指纹        ",OLED_8X16);
                OLED_ShowString(0,32,"删除指纹        ",OLED_8X16);
                OLED_ShowString(0,48,"清空所有        ",OLED_8X16);
                if(DirecFlag==0){OLED_Animation(0,16,64,16,0,0,16,16);}
                if(DirecFlag==1){OLED_Animation(0,0,0,0,0,0,16,16);}
                break;
            }
            case 2:
            {
                OLED_ShowString(0,0,"<-  指纹管理    ",OLED_8X16);
                OLED_ShowString(0,16,"添加指纹        ",OLED_8X16);
                OLED_ShowString(0,32,"删除指纹        ",OLED_8X16);
                OLED_ShowString(0,48,"清空所有        ",OLED_8X16);
                if(DirecFlag==0){OLED_Animation(0,32,16,16,0,16,64,16);}
                if(DirecFlag==1){OLED_Animation(0,0,16,16,0,16,64,16);}
                break;
            }
            case 3:
            {
                OLED_ShowString(0,0,"<-  指纹管理    ",OLED_8X16);
                OLED_ShowString(0,16,"添加指纹        ",OLED_8X16);
                OLED_ShowString(0,32,"删除指纹        ",OLED_8X16);
                OLED_ShowString(0,48,"清空所有        ",OLED_8X16);
                if(DirecFlag==0){OLED_Animation(0,48,64,16,0,32,64,16);}
                if(DirecFlag==1){OLED_Animation(0,16,64,16,0,32,64,16);}
                break;
            }
            case 4:
            {
                OLED_ShowString(0,0,"<-  指纹管理    ",OLED_8X16);
                OLED_ShowString(0,16,"添加指纹        ",OLED_8X16);
                OLED_ShowString(0,32,"删除指纹        ",OLED_8X16);
                OLED_ShowString(0,48,"清空所有        ",OLED_8X16);
                if(DirecFlag==0){OLED_Animation(0,63,0,0,0,48,64,16);}
                if(DirecFlag==1){OLED_Animation(0,32,64,16,0,48,64,16);}
                break;
            }
        }	
    }
}



//1_1_1:（一级菜单下第一个选项 ->-> 二级菜单第一个选项 ->-> 三级菜单第一个选项），下同
//添加卡片操作页面
void menu1_1_1()
{
//  
    uint8_t Add_Card_Flag=2;//选项标志位，默认在第二行
    uint8_t menu_3_Flag;//选项选定后的值
    while(1)
	{
		KeyNum = Key_GetNum();
		if(KeyNum == 1)//上一项
		{
			Add_Card_Flag--;
			if(Add_Card_Flag == 0){Add_Card_Flag = 5;}
			DirecFlag = 1;//上一项标志
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
		}
		if(KeyNum == 2)//下一项
		{
			Add_Card_Flag++;
			if(Add_Card_Flag>5){Add_Card_Flag = 1;}
			DirecFlag = 0;//下一项标志
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
		}
		if(KeyNum == 3)//确认
		{
			OLED_Clear();
			OLED_Update();
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
			menu_3_Flag= Add_Card_Flag;
		}
        if(menu_3_Flag==1){return;};//退出本页面
        if(menu_3_Flag==2){Card_Add(1,&menu_3_Flag);}
        if(menu_3_Flag==3){Card_Add(2,&menu_3_Flag);}
        if(menu_3_Flag==4){Card_Add(3,&menu_3_Flag);}
        if(menu_3_Flag==5){Card_Add(4,&menu_3_Flag);}
		switch(Add_Card_Flag)
		{
			case 1:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_ShowString(0,0,"<-  添加卡片    ",OLED_8X16);
                OLED_ShowString(0,16,"1号卡           ",OLED_8X16);
                OLED_ShowString(0,32,"2号卡           ",OLED_8X16);
                OLED_ShowString(0,48,"3号卡           ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,0,0,0,0,0,16,16);}//下
				if(DirecFlag==1){OLED_Animation(0,16,40,16,0,0,16,16);}//上
				break;
			}
			case 2:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_ShowString(0,0,"<-  添加卡片    ",OLED_8X16);
                OLED_ShowString(0,16,"1号卡           ",OLED_8X16);
                OLED_ShowString(0,32,"2号卡           ",OLED_8X16);
                OLED_ShowString(0,48,"3号卡           ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,0,16,16,0,16,40,16);}//下
				if(DirecFlag==1){OLED_Animation(0,32,40,16,0,16,40,16);}//上	
				break;
				
			}
			case 3:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_ShowString(0,0,"<-  添加卡片    ",OLED_8X16);
                OLED_ShowString(0,16,"1号卡           ",OLED_8X16);
                OLED_ShowString(0,32,"2号卡           ",OLED_8X16);
                OLED_ShowString(0,48,"3号卡           ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,16,40,16,0,32,40,16);}//下
				if(DirecFlag==1){OLED_Animation(0,48,40,16,0,32,40,16);}//上			
				break;
			}
			case 4:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_ShowString(0,0,"<-  添加卡片    ",OLED_8X16);
                OLED_ShowString(0,16,"1号卡           ",OLED_8X16);
                OLED_ShowString(0,32,"2号卡           ",OLED_8X16);
                OLED_ShowString(0,48,"3号卡           ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,32,40,16,0,48,40,16);}//下
				if(DirecFlag==1){OLED_Animation(0,63,0,0,0,48,40,16);}//上
				break;
			}
			case 5:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_Clear();
                OLED_ShowString(0,0,"<-  添加卡片    ",OLED_8X16);
                OLED_ShowString(0,16,"4号卡           ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,16,0,0,0,16,40,16);}//下
				if(DirecFlag==1){OLED_Animation(0,32,0,0,0,16,40,16);}//上
				break;
			}
        }
    }
}


//删除卡片操作页面
void menu1_1_2()
{
    uint8_t Add_Card_Flag=2;
    uint8_t menu_3_Flag;//选项选定后的值
    while(1)
	{
		KeyNum = Key_GetNum();
		if(KeyNum == 1)//上一项
		{
			Add_Card_Flag--;
			if(Add_Card_Flag == 0){Add_Card_Flag = 5;}
			DirecFlag = 1;//上一项标志
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
		}
		if(KeyNum == 2)//下一项
		{
			Add_Card_Flag++;
			if(Add_Card_Flag>5){Add_Card_Flag = 1;}
			DirecFlag = 0;//下一项标志
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
		}
		if(KeyNum == 3)//确认
		{
			OLED_Clear();
			OLED_Update();
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
			menu_3_Flag= Add_Card_Flag;
		}
        if(menu_3_Flag==1){return;};
        if(menu_3_Flag==2){Card_Delete (1,&menu_3_Flag);}
        if(menu_3_Flag==3){Card_Delete (2,&menu_3_Flag);}
        if(menu_3_Flag==4){Card_Delete (3,&menu_3_Flag);}
        if(menu_3_Flag==5){Card_Delete (4,&menu_3_Flag);}
		switch(Add_Card_Flag)
		{
			case 1:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_ShowString(0,0,"<-  删除卡片    ",OLED_8X16);
                OLED_ShowString(0,16,"1号卡           ",OLED_8X16);
                OLED_ShowString(0,32,"2号卡           ",OLED_8X16);
                OLED_ShowString(0,48,"3号卡           ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,0,0,0,0,0,16,16);}//下
				if(DirecFlag==1){OLED_Animation(0,16,40,16,0,0,16,16);}//上
				break;
			}
			case 2:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_ShowString(0,0,"<-  删除卡片    ",OLED_8X16);
                OLED_ShowString(0,16,"1号卡           ",OLED_8X16);
                OLED_ShowString(0,32,"2号卡           ",OLED_8X16);
                OLED_ShowString(0,48,"3号卡           ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,0,16,16,0,16,40,16);}//下
				if(DirecFlag==1){OLED_Animation(0,32,40,16,0,16,40,16);}//上	
				break;
				
			}
			case 3:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_ShowString(0,0,"<-  删除卡片    ",OLED_8X16);
                OLED_ShowString(0,16,"1号卡           ",OLED_8X16);
                OLED_ShowString(0,32,"2号卡           ",OLED_8X16);
                OLED_ShowString(0,48,"3号卡           ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,16,40,16,0,32,40,16);}//下
				if(DirecFlag==1){OLED_Animation(0,48,40,16,0,32,40,16);}//上			
				break;
			}
			case 4:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_ShowString(0,0,"<-  删除卡片    ",OLED_8X16);
                OLED_ShowString(0,16,"1号卡           ",OLED_8X16);
                OLED_ShowString(0,32,"2号卡           ",OLED_8X16);
                OLED_ShowString(0,48,"3号卡           ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,32,40,16,0,48,40,16);}//下
				if(DirecFlag==1){OLED_Animation(0,63,0,0,0,48,40,16);}//上
				break;
			}
			case 5:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_Clear();
                OLED_ShowString(0,0,"<-  删除卡片    ",OLED_8X16);
                OLED_ShowString(0,16,"4号卡           ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,16,0,0,0,16,40,16);}//下
				if(DirecFlag==1){OLED_Animation(0,32,0,0,0,16,40,16);}//上
				break;
			}
        }
    }
}

//清空所有卡片操作页面
void menu1_1_3()
{
    uint8_t Select=1;//默认1，为取消
    uint8_t Select_flag;    
    OLED_Clear ();

    while(1)
    {
        KeyNum =Key_GetNum();
        if(KeyNum == 1)//上一项
		{
			Select--;
			if(Select == 0){Select = 2;}
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
		}
		if(KeyNum == 2)//下一项
		{
			Select++;
			if(Select>2){Select = 1;}
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
		}
		if(KeyNum == 3)//确认
		{
			OLED_Clear();
			OLED_Update();
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
			Select_flag= Select;
		}
        if(Select_flag ==1){return;}//退出该界面
        if(Select_flag ==2){Card_Clear(&Select_flag);return;}
 
        switch(Select)
        {
            case 1:
                 OLED_ShowString(0,16,"鸽鸽,真要清空吗?",OLED_8X16);
                 OLED_ShowString(0,48,"蒜鸟        包的",OLED_8X16);
                 OLED_Animation(96,48,32,16,0,48,32,16);
            break;
            case 2:
                 OLED_ShowString(0,16,"鸽鸽,真要清空吗?",OLED_8X16);
                 OLED_ShowString(0,48,"蒜鸟        包的",OLED_8X16);
                 OLED_Animation(0,48,32,16,96,48,32,16);
            break;
        }
        
    }
}

//添加指纹操作页面
void menu1_2_1()
{
    uint8_t Add_Finger_Flag=2;
     uint8_t menu_3_Flag;
    while(1)
	{
		KeyNum = Key_GetNum();
		if(KeyNum == 1)//上一项
		{
			Add_Finger_Flag--;
			if(Add_Finger_Flag == 0){Add_Finger_Flag = 5;}
			DirecFlag = 1;//上一项标志
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
		}
		if(KeyNum == 2)//下一项
		{
			Add_Finger_Flag++;
			if(Add_Finger_Flag>5){Add_Finger_Flag = 1;}
			DirecFlag = 0;//下一项标志
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
		}
		if(KeyNum == 3)//确认
		{
			OLED_Clear();
			OLED_Update();
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
			menu_3_Flag= Add_Finger_Flag;
		}
        if(menu_3_Flag==1){return;};
        if(menu_3_Flag==2){Mode=2;Finger_Add (0,&menu_3_Flag);};
        if(menu_3_Flag==3){Mode=2;Finger_Add (1,&menu_3_Flag);};
        if(menu_3_Flag==4){Mode=2;Finger_Add (2,&menu_3_Flag);};
        if(menu_3_Flag==5){Mode=2;Finger_Add (3,&menu_3_Flag);};
		switch(Add_Finger_Flag)
		{
			case 1:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_ShowString(0,0,"<-  添加指纹    ",OLED_8X16);
                OLED_ShowString(0,16,"1号手指         ",OLED_8X16);
                OLED_ShowString(0,32,"2号手指         ",OLED_8X16);
                OLED_ShowString(0,48,"3号手指         ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,0,0,0,0,0,16,16);}//下
				if(DirecFlag==1){OLED_Animation(0,16,56,16,0,0,16,16);}//上
				break;
			}
			case 2:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_ShowString(0,0,"<-  添加指纹    ",OLED_8X16);
                OLED_ShowString(0,16,"1号手指         ",OLED_8X16);
                OLED_ShowString(0,32,"2号手指         ",OLED_8X16);
                OLED_ShowString(0,48,"3号手指         ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,0,16,16,0,16,56,16);}//下
				if(DirecFlag==1){OLED_Animation(0,32,56,16,0,16,56,16);}//上	
				break;
				
			}
			case 3:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_ShowString(0,0,"<-  添加指纹    ",OLED_8X16);
                OLED_ShowString(0,16,"1号手指         ",OLED_8X16);
                OLED_ShowString(0,32,"2号手指         ",OLED_8X16);
                OLED_ShowString(0,48,"3号手指         ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,16,56,16,0,32,56,16);}//下
				if(DirecFlag==1){OLED_Animation(0,48,56,16,0,32,56,16);}//上			
				break;
			}
			case 4:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_ShowString(0,0,"<-  添加指纹    ",OLED_8X16);
                OLED_ShowString(0,16,"1号手指         ",OLED_8X16);
                OLED_ShowString(0,32,"2号手指         ",OLED_8X16);
                OLED_ShowString(0,48,"3号手指         ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,32,48,16,0,48,56,16);}//下
				if(DirecFlag==1){OLED_Animation(0,63,0,0,0,48,56,16);}//上
				break;
			}
			case 5:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_Clear();
                OLED_ShowString(0,0,"<-  添加指纹    ",OLED_8X16);
                OLED_ShowString(0,16,"4号手指         ",OLED_8X16);


				if(DirecFlag==0){OLED_Animation(0,16,0,0,0,16,56,16);}//下
				if(DirecFlag==1){OLED_Animation(0,32,0,0,0,16,56,16);}//上
				break;
			}
        }
    }
}

//删除指纹操作页面
void menu1_2_2()
{
    uint8_t Delete_Finger_Flag=2;
     uint8_t menu_3_Flag;
    while(1)
	{
		KeyNum = Key_GetNum();
		if(KeyNum == 1)//上一项
		{
			Delete_Finger_Flag--;
			if(Delete_Finger_Flag == 0){Delete_Finger_Flag = 5;}
			DirecFlag = 1;//上一项标志
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
		}
		if(KeyNum == 2)//下一项
		{
			Delete_Finger_Flag++;
			if(Delete_Finger_Flag>5){Delete_Finger_Flag = 1;}
			DirecFlag = 0;//下一项标志
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
		}
		if(KeyNum == 3)//确认
		{
			OLED_Clear();
			OLED_Update();
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
			menu_3_Flag= Delete_Finger_Flag;
		}
        if(menu_3_Flag==1){return;};
        if(menu_3_Flag==2){Mode=3;Finger_Delete (0,&menu_3_Flag);};
        if(menu_3_Flag==3){Mode=3;Finger_Delete (1,&menu_3_Flag);};
        if(menu_3_Flag==4){Mode=3;Finger_Delete (2,&menu_3_Flag);};
        if(menu_3_Flag==5){Mode=3;Finger_Delete (3,&menu_3_Flag);};
        
		switch(Delete_Finger_Flag)
		{
			case 1:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_ShowString(0,0,"<-  删除指纹    ",OLED_8X16);
                OLED_ShowString(0,16,"1号手指         ",OLED_8X16);
                OLED_ShowString(0,32,"2号手指         ",OLED_8X16);
                OLED_ShowString(0,48,"3号手指         ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,0,0,0,0,0,16,16);}//下
				if(DirecFlag==1){OLED_Animation(0,16,56,16,0,0,16,16);}//上
				break;
			}
			case 2:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_ShowString(0,0,"<-  删除指纹    ",OLED_8X16);
                OLED_ShowString(0,16,"1号手指         ",OLED_8X16);
                OLED_ShowString(0,32,"2号手指         ",OLED_8X16);
                OLED_ShowString(0,48,"3号手指         ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,0,16,16,0,16,56,16);}//下
				if(DirecFlag==1){OLED_Animation(0,32,56,16,0,16,56,16);}//上	
				break;
				
			}
			case 3:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_ShowString(0,0,"<-  删除指纹    ",OLED_8X16);
                OLED_ShowString(0,16,"1号手指         ",OLED_8X16);
                OLED_ShowString(0,32,"2号手指         ",OLED_8X16);
                OLED_ShowString(0,48,"3号手指         ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,16,56,16,0,32,56,16);}//下
				if(DirecFlag==1){OLED_Animation(0,48,56,16,0,32,56,16);}//上			
				break;
			}
			case 4:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_ShowString(0,0,"<-  删除指纹    ",OLED_8X16);
                OLED_ShowString(0,16,"1号手指         ",OLED_8X16);
                OLED_ShowString(0,32,"2号手指         ",OLED_8X16);
                OLED_ShowString(0,48,"3号手指         ",OLED_8X16);
				if(DirecFlag==0){OLED_Animation(0,32,56,16,0,48,56,16);}//下
				if(DirecFlag==1){OLED_Animation(0,63,0,0,0,48,56,16);}//上
				break;
			}
			case 5:
			{
				//再次显示,解决乱码和闪烁问题(确保反相前是亮的状态)
                OLED_Clear();
                OLED_ShowString(0,0,"<-  删除指纹    ",OLED_8X16);
                OLED_ShowString(0,16,"4号手指         ",OLED_8X16);


				if(DirecFlag==0){OLED_Animation(0,16,0,0,0,16,56,16);}//下
				if(DirecFlag==1){OLED_Animation(0,32,0,0,0,16,56,16);}//上
				break;
			}
        }
    }
}
//清空指纹操作页面
void menu1_2_3()
{
    uint8_t Select=1;//默认1，为取消
    uint8_t Select_flag;    
    OLED_Clear ();

    while(1)
    {
        KeyNum =Key_GetNum();
        if(KeyNum == 1)//上一项
		{
			Select--;
			if(Select == 0){Select = 2;}
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
		}
		if(KeyNum == 2)//下一项
		{
			Select++;
			if(Select>2){Select = 1;}
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
		}
		if(KeyNum == 3)//确认
		{
			OLED_Clear();
			OLED_Update();
			OLED_AnimUpdate();//按下按钮,刷新一次动画效果
			Select_flag= Select;
		}
        if(Select_flag ==1){return;}//退出该界面
        if(Select_flag ==2){Mode=3;Finger_Clear(&Select_flag);return;}
        switch(Select)
        {
            case 1:
                 OLED_ShowString(0,16,"鸽鸽,真要清空吗?",OLED_8X16);
                 OLED_ShowString(0,48,"蒜鸟        包的",OLED_8X16);
                 OLED_Animation(96,48,32,16,0,48,32,16);
            break;
            case 2:
                 OLED_ShowString(0,16,"鸽鸽,真要清空吗?",OLED_8X16);
                 OLED_ShowString(0,48,"蒜鸟        包的",OLED_8X16);
                 OLED_Animation(0,48,32,16,96,48,32,16);
            break;
            
            
        }
        
    }
}




void Card_Add(uint8_t Index,uint8_t *flag)
{
    uint8_t Is_existed;
    OLED_Clear ();
    OLED_ShowString (0,0,"鸽鸽,请放置卡片.",OLED_8X16);
    OLED_ShowImage (0,16,128,48,Place_Card);
    OLED_Update ();
    while(1)
    {
        if (PcdRequest(REQ_ALL, Temp) == MI_OK)
        {
            if (PcdAnticoll(UID) == MI_OK)
            {
                if(UID[0]==UI1[0] && UID[1]==UI1[1] && UID[2]==UI1[2] && UID[3]==UI1[3]){Is_existed=1;}
                if(UID[0]==UI2[0] && UID[1]==UI2[1] && UID[2]==UI2[2] && UID[3]==UI2[3]){Is_existed=1;}
                if(UID[0]==UI3[0] && UID[1]==UI3[1] && UID[2]==UI3[2] && UID[3]==UI3[3]){Is_existed=1;}
                if(UID[0]==UI4[0] && UID[1]==UI4[1] && UID[2]==UI4[2] && UID[3]==UI4[3]){Is_existed=1;}
                    
                if(Is_existed==1)
                {
                     OLED_Clear ();
                    OLED_ShowString (0,16,"   卡片已存在   ",OLED_8X16);
                    OLED_Update ();
                    Buzzer_Mode_2();
                    *flag=0;
                    delay_10ms(100);
                    WaitCardOff();	//等待卡片移走
                    return;
                }
                if(Index ==1)
                {
                    UI1[0] = UID[0];
                    UI1[1] = UID[1];
                    UI1[2] = UID[2];
                    UI1[3] = UID[3];
                    FLASH_W(FLASH_ADDR1,UI1[0],UI1[1],UI1[2],UI1[3]);
                }
                if(Index ==2)
                {
                    UI2[0] = UID[0];
                    UI2[1] = UID[1];
                    UI2[2] = UID[2];
                    UI2[3] = UID[3];
                    FLASH_W(FLASH_ADDR2,UID[0],UID[1],UID[2],UID[3]);
                }
                if(Index ==3)
                {
                    UI3[0] = UID[0];
                    UI3[1] = UID[1];
                    UI3[2] = UID[2];
                    UI3[3] = UID[3];
                    FLASH_W(FLASH_ADDR3,UID[0],UID[1],UID[2],UID[3]);
                }
                if(Index ==4)
                {
                    UI4[0] = UID[0];
                    UI4[1] = UID[1];
                    UI4[2] = UID[2];
                    UI4[3] = UID[3];
                    FLASH_W(FLASH_ADDR4,UID[0],UID[1],UID[2],UID[3]);
                }
                OLED_Clear ();
                OLED_ShowString (0,16,"    成功啦！    ",OLED_8X16);
                OLED_Update ();
                Buzzer_Mode_2();
                *flag=0;
                delay_10ms(100);
                WaitCardOff();	//等待卡片移走
                break;
            }   
        } 
    }    
            
}

void Card_Delete(uint8_t Index,uint8_t *flag)
{
    if(Index ==1)
    {    
        FLASH_Clear(FLASH_ADDR1);	
        UI1[0]=0xFF;
        UI1[1]=0xFF;
        UI1[2]=0xFF;
        UI1[3]=0xFF;
    }
    if(Index ==2)
    {    
        FLASH_Clear(FLASH_ADDR2);	
        UI2[0]=0xFF;
        UI2[1]=0xFF;
        UI2[2]=0xFF;
        UI2[3]=0xFF;
    }
    if(Index ==3)
    {    
        FLASH_Clear(FLASH_ADDR3);	
        UI3[0]=0xFF;
        UI3[1]=0xFF;
        UI3[2]=0xFF;
        UI3[3]=0xFF;
    }
    if(Index ==4)
    {    
        FLASH_Clear(FLASH_ADDR4);	
        UI4[0]=0xFF;
        UI4[1]=0xFF;
        UI4[2]=0xFF;
        UI4[3]=0xFF;
    }
    OLED_Clear ();
    OLED_ShowString (0,16,"    成功啦！    ",OLED_8X16);
    OLED_Update ();
    Buzzer_Mode_2();
    *flag=0;
    delay_10ms(100);
    
    
}

void Card_Clear(uint8_t *flag)
{
    FLASH_Clear(FLASH_ADDR1);	
    UI1[0]=0xFF;
    UI1[1]=0xFF;
    UI1[2]=0xFF;
    UI1[3]=0xFF;
    FLASH_Clear(FLASH_ADDR2);	
    UI2[0]=0xFF;
    UI2[1]=0xFF;
    UI2[2]=0xFF;
    UI2[3]=0xFF;
    FLASH_Clear(FLASH_ADDR3);	
    UI3[0]=0xFF;
    UI3[1]=0xFF;
    UI3[2]=0xFF;
    UI3[3]=0xFF;
    FLASH_Clear(FLASH_ADDR4);	
    UI4[0]=0xFF;
    UI4[1]=0xFF;
    UI4[2]=0xFF;
    UI4[3]=0xFF;
    OLED_Clear ();
    OLED_ShowString (0,16,"    成功啦！    ",OLED_8X16);
    OLED_Update ();
    Buzzer_Mode_2();
    *flag=0;
    delay_10ms(100);
    
    
}



void Finger_Add(uint8_t Index,uint8_t *flag)
{
    dataIndex =0;
    OLED_Clear ();
    OLED_ShowString (0,0,"鸽鸽,请放置手指.",OLED_8X16);
    OLED_ShowImage (0,0,128,64,Place_Finger);
    OLED_ShowString (0,0,"鸽鸽,请放置手指.",OLED_8X16);
    OLED_Update ();
    Delay_ms(1000);
    if(Index==0){Serial_SendArray(Register_0,17);}
    if(Index==1){Serial_SendArray(Register_1,17);}
    if(Index==2){Serial_SendArray(Register_2,17);}
    if(Index==3){Serial_SendArray(Register_3,17);}
    Delay_ms(1800);
    if(Finger_Result ==0x02)
    {
        OLED_Clear ();
        OLED_ShowString (0,16,"    成功啦！    ",OLED_8X16);
        OLED_Update ();
        Buzzer_Mode_2();
        Finger_Result =0;
        Delay_ms (1000);
    }
    else if(Finger_Result ==0x03)
    {
        OLED_Clear ();
        OLED_ShowString (0,16,"   指纹已存在   ",OLED_8X16);
        OLED_Update ();
        Finger_Result =0;
        Buzzer_Mode_2();
        Delay_ms (1000);
    }
    *flag=0;
    Mode=1;
    
}

void Finger_Delete(uint8_t Index,uint8_t *flag)
{
    dataIndex =0;
    if(Index==0){Serial_SendArray(Delete_0,16);}
    if(Index==1){Serial_SendArray(Delete_1,16);}
    if(Index==2){Serial_SendArray(Delete_2,16);}
    if(Index==3){Serial_SendArray(Delete_3,16);}
    Delay_ms(150);
    if(Finger_Result==0x04)
    {
        OLED_Clear ();
        OLED_ShowString (0,16,"    成功啦！    ",OLED_8X16);
        OLED_Update ();
        Buzzer_Mode_2();
        Finger_Result =0;
        Delay_ms (1000); 
    }
    else if(Finger_Result==0x05)
    {
        OLED_Clear ();
        OLED_ShowString (0,16,"    失败了！    ",OLED_8X16);
        OLED_Update ();
        Buzzer_Mode_2();
        Finger_Result =0;
        Delay_ms (1000);  
        
    }
    Mode=1;
    *flag=0;
}

void Finger_Clear(uint8_t *flag)
{
    dataIndex =0;
    Serial_SendArray(Delete_All,16);
    Delay_ms(150);
    if(Finger_Result==4)
    {
        OLED_Clear ();
        OLED_ShowString (0,16,"    成功啦！    ",OLED_8X16);
        OLED_Update ();
        Buzzer_Mode_2();
        Delay_ms (1000); 
    }
    else if(Finger_Result==5)
    {
        OLED_Clear ();
        OLED_ShowString (0,16,"    失败了！    ",OLED_8X16);
        OLED_Update ();
        Buzzer_Mode_2();
        Delay_ms (1000); 
    }
    *flag=0;
    Finger_Result =0;
    Mode=1;


        
}

#include "types.h"
#include "string.h"
#include "mcu.h"
#include "clock.h"
#include "gpio.h"
#include "pwrmgr.h"
#include "error.h"
#include "jump_function.h"
#include "log.h"
#include "global_config.h"
#include "69.h"
#include "53.h"
#include "timer.h"


#define EPD_W21_RST_0	GPIO_ResetBits(P14)
#define EPD_W21_RST_1	GPIO_SetBits(P14)
#define isEPD_W21_BUSY GPIO_ReadInputDataBit(P15)
#define EPD_W21_MOSI_0	GPIO_ResetBits(P25)
#define EPD_W21_MOSI_1	GPIO_SetBits(P25)
#define EPD_W21_CLK_0	GPIO_ResetBits(P24)
#define EPD_W21_CLK_1	GPIO_SetBits(P24)
#define EPD_W21_CS_0	GPIO_ResetBits(P23)
#define EPD_W21_CS_1	GPIO_SetBits(P23)
#define EPD_W21_DC_0	GPIO_ResetBits(P20)
#define EPD_W21_DC_1	GPIO_SetBits(P20)
#define PIC	0
#define BLACK	1
#define WHITE	2
#define RED 3
unsigned char BW_datas[];
unsigned char RED_datas[];


void GPIO_Configuration(void);			//GPIO初始化   GPIO initialize
void EPD_Reset_and_Init(void);			//EPD复位及初始化    EPD Reset and Initial
void EPD_refresh(void);			//驱动刷新函数	Refresh Function
void EPD_Deepsleep(void);			//深度睡眠函数		Deep sleep function
void lcd_chkstatus(void);			//忙碌检测函数	Check Busy Function
void EPD_Display(uint8_t NUM, const uint8_t* BW_datas,const uint8_t* RED_datas);//   Image refresh function
void EPD_W21_WriteCMD(unsigned char command);/*SPI写命令函数 SPI Write Command function*/
void EPD_W21_WriteDATA(unsigned char data);/*SPI写数据函数 SPI Write Data function*/

/*********************************************************************************************
示例流程 Refresh sequence
复位 --> 初始化 -->刷新图片 --> 深度睡眠（退出深度睡眠需要重新复位初始化，如不需要频繁复位初始化可以将深度睡眠去除）
reset-->Initialize-->Image refersh-->sleep
*********************************************************************************************/
int reflash69(void)
{
    GPIO_Configuration();
		delay_init();
	  EPD_Reset_and_Init();
		EPD_Display(RED,BW_datas,RED_datas);	//RED:Display all Red
        delay_us(500000);
	  EPD_Reset_and_Init();
		EPD_Display(WHITE,BW_datas,RED_datas);	//RED:Display all Red
        delay_us(500000);
	  EPD_Reset_and_Init();
		EPD_Display(RED,BW_datas,RED_datas); //BLACK:Display all black delay_ms(500);
        delay_us(500000);
		  EPD_Reset_and_Init();
			EPD_Display(WHITE,BW_datas,RED_datas);	//RED:Display all Red
        delay_us(500000);


    while (1)
    {

//		EPD_Reset_and_Init();                	 			 
//		EPD_Display(PIC,BW_datas,RED_datas);	//PIC: display image 
//        delay_us(500000);

//		EPD_Reset_and_Init();
//		EPD_Display(RED,BW_datas,RED_datas);	//RED:Display all Red
//        delay_us(500000);

//		EPD_Reset_and_Init();
//		EPD_Display(BLACK,BW_datas,RED_datas); //BLACK:Display all black delay_ms(500);
//        delay_us(500000);
//		EPD_Reset_and_Init();
//		EPD_Display(RED,BW_datas,RED_datas); //WHITE: Display all White delay_ms(500);
        delay_us(2000000);
    }
}


/*EPD复位及初始化 EPD Reset and Initial*/
void EPD_Reset_and_Init(void)
{			
	
//	EPD_W21_RST_1;
//	delay_us(10000);	//At least 10ms delay  *************************************
	
    EPD_W21_RST_0;      // Module reset
    delay_us(100000);//At least 10ms delay 
    EPD_W21_RST_1;
    delay_us(100000);  //At least 10ms delay 
    lcd_chkstatus();
//	LOG("EPD_Reset_and_Init\n");

}

/********************************************
函数功能:刷屏函数 Image Refresh Function
函数参数:	NUM: 
	PIC，刷图片    refresh image, use BW datas and Red data  
	BLACK，刷纯黑色 refresh all black
	WHITE，刷纯白色   refresh all white
	RED，刷纯红色	refresh all RED
	BW_datas:图片的黑白图层的取模数据 Black and white data
	RED_datas:图片的红色图层的取模数据 Red and white data
********************************************/
void EPD_Display(uint8_t NUM, const uint8_t* BW_datas,const uint8_t* RED_datas)
{
    unsigned int i;

    /*送黑白图层数据 sent black and white data after 0x10 command*/
    EPD_W21_WriteCMD(0x10);     //BW datas  	
									LOG("EPD_W21_WriteCMD 0x10\n");
    for (i = 0; i < Source_Pixel * Gate_Pixel / 8; i++)
    {
        switch (NUM)
        {
            case PIC:
                EPD_W21_WriteDATA(*BW_datas);
                BW_datas++;
                break;

            case BLACK:
                EPD_W21_WriteDATA(0x00);

                break;

            case WHITE:
                EPD_W21_WriteDATA(0xFF);

                break;

            case RED:
                EPD_W21_WriteDATA(0x00);
                break;
        }
    }
    /*送红色图层数据 sent Red and white data after 0x13 command*/
    EPD_W21_WriteCMD(0x13);         //new or Red data 
			LOG("EPD_W21_WriteCMD 0x13\n");
    for (i = 0; i < Source_Pixel * Gate_Pixel / 8; i++)
    {
        switch (NUM)
        {
            case PIC:
                EPD_W21_WriteDATA(*RED_datas);//RED data
                RED_datas++;
                break;

            case BLACK:
                EPD_W21_WriteDATA(0x00);

                break;

            case WHITE:
                EPD_W21_WriteDATA(0x00);

                break;

            case RED:
                EPD_W21_WriteDATA(0xFF);
                break;
        }
    }
		
    EPD_refresh();  //Refresh，驱动刷屏
			LOG("EPD_refresh\n");
//    EPD_Deepsleep();		//Sleep 如果有进入深度睡眠，下次刷新需要复位初始化	 
//			LOG("EPD_Deepsleep\n");
}


/*EPD开始刷屏函数 Start refresh function*/
//void EPD_refresh(void)
//{
//    EPD_W21_WriteCMD(0x17);
//    EPD_W21_WriteDATA(0xA5);
//    lcd_chkstatus();
//}


/*进入深度睡眠函数，退出深度睡眠需要硬件复位，
复位后需要重新对屏进行初始化
Sleep function, for black white red module, need to sleep after every refresh. 
need reset and initialization to wake from sleep*/
//void EPD_Deepsleep(void)
//{
//    EPD_W21_WriteCMD(0x07);     // Deep sleep (DSLP) 
//    EPD_W21_WriteDATA(0xA5);
//}


/*忙碌检测函数，读取busy PIN脚电平判断屏是否处于繁忙状态
check busy function, read BUSY PIN voltage determine busy state
for 3.52 BWR module, it is in BUSY when busy pin is LOW*/
//void lcd_chkstatus(void)
//{
//    while (isEPD_W21_BUSY == 0) ;
//}





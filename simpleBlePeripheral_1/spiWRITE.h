#ifndef __SPIWRITE_H__
#define __SPIWRITE_H__

//#define EPD_WIDTH   122//128
//#define EPD_HEIGHT  250
//#define EPD_W21_RST_0	GPIO_ResetBits(GPIOE, GPIO_Pin_14)
//#define EPD_W21_RST_1	GPIO_SetBits(GPIOE, GPIO_Pin_14)
//#define isEPD_W21_BUSY GPIO_ReadInputDataBit(GPIOE, GPIO_Pin_13) 

//static const unsigned char lut_R20_GC[];	//GC全刷波形
//static const unsigned char lut_R21_GC[];
//static const unsigned char lut_R22_GC[];
//static const unsigned char lut_R23_GC[];
//static const unsigned char lut_R24_GC[];

//static const unsigned char lut_R20_DU[];	//DU局刷波形
//static const unsigned char lut_R21_DU[];
//static const unsigned char lut_R22_DU[];
//static const unsigned char lut_R23_DU[];
//static const unsigned char lut_R24_DU[];

static void lut_GC(void);//写全刷波形
static void lut_DU(void);//写局刷波形
void EPD_init(void);//写初始化
void PIC_display_GC(const unsigned char* picData);//全刷刷屏
void PIC_display_DU(const unsigned char* picData);//局刷刷屏
void PIC_display(unsigned char NUM);//测试黑白画面
void EPD_Deepsleep(void);//进入深度睡眠
void EPD_refresh(void);//开始刷屏
void lcd_chkstatus(void);//判断屏幕是否空闲
void EPD_Reset(void);//硬件复位	

//static u8 lut_flag = 0;//调用波形标志位
//static u8 boot_flag = 0;//开机标志位

#endif


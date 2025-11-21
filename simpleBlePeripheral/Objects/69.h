#ifndef EPD_DISPLAY69_H
#define EPD_DISPLAY69_H
#include "types.h"

#define Source_Pixel  128    
#define Gate_Pixel    250  

/*函数声明*/
void GPIO_Configuration(void);			//GPIO初始化   GPIO initialize
void EPD_Reset_and_Init(void);			//EPD复位及初始化    EPD Reset and Initial
void EPD_refresh(void);			//驱动刷新函数	Refresh Function
void EPD_Deepsleep(void);			//深度睡眠函数		Deep sleep function
void lcd_chkstatus(void);			//忙碌检测函数	Check Busy Function
void EPD_Display(uint8_t NUM, const uint8_t* BW_datas,const uint8_t* RED_datas);//   Image refresh 
int reflash69(void);
#endif /* EPD_DISPLAY69_H */

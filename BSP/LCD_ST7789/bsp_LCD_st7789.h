#ifndef __LCD_ILI9341_H
#define __LCD_ILI9341_H

#include "bsp_W25Q128.h"                      
#include "stdlib.h"
#include "stdio.h"

#ifdef USE_HAL_DRIVER                         
#include "stm32f4xx_hal.h"                   
#endif                                       
                                             
#ifdef USE_STDPERIPH_DRIVER                   
#include "stm32f4xx.h"                       
#endif

// --- 移植配置 ---
#ifdef USE_HAL_DRIVER                         
#define LCD_BL_GPIO   GPIOA                   
#define LCD_BL_PIN    GPIO_PIN_15            
#endif                                       
                                             
#ifdef USE_STDPERIPH_DRIVER                   
#define LCD_BL_GPIO   GPIOA                   
#define LCD_BL_PIN    GPIO_Pin_15
#endif

// 分辨率设置
#define LCD_WIDTH     240                     
#define LCD_HEIGHT    320                     

typedef struct                                
{
    uint16_t width;                           
    uint16_t height;                          
    uint16_t id;                              
    uint8_t  dir;                             
    uint8_t  FlagInit;                        
} xLCD_TypeDef;
extern xLCD_TypeDef xLCD;                     

// --- 常用颜色值 (全部补全) ---
#define      WHITE               0xFFFF       
#define      BLACK               0x0000       
#define      GREY                0xF7DE       
#define      GRAY                0X8430       
#define      RED                 0xF800       
#define      MAGENTA             0xF81F       
#define      GRED                0xFFE0       
#define      BROWN               0XBC40       
#define      BRRED               0XFC07       
#define      GREEN               0x07E0       
#define      CYAN                0x7FFF       
#define      YELLOW              0xFFE0       
#define      LIGHTGREEN          0X841F       
#define      BLUE                0x001F       
#define      GBLUE               0x07FF       
#define      LIGHTBLUE           0X7D7C       
#define      BLUE2               0x051F       
#define      GRAYBLUE            0X5458       
#define      DARKBLUE            0X01CF       
#define      LGRAY               0XC618       
#define      LGRAYBLUE           0XA651       
#define      LBBLUE              0X2B12       

// --- 声明全局函数 ---
void LCD_Init(void);                                                                                       
void LCD_SetDir(uint8_t dir);                                                                              
void LCD_GUI(void);                                                                                        
void LCD_DisplayOn(void);                                                                                  
void LCD_DisplayOff(void);                                                                                 
void LCD_DrawPoint(uint16_t  x, uint16_t  y, uint16_t _color);                                             
void LCD_Fill(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint16_t color);                         
void LCD_Line(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);                         
void LCD_Circle(uint16_t Xpos, uint16_t Ypos, uint16_t Radius, uint16_t _color);                           
void LCD_String(uint16_t x, uint16_t y, char *pFont, uint8_t size, uint32_t fColor, uint32_t bColor);      
void LCD_Image(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const uint8_t *image);             
void LCD_ShowChinese(uint8_t x, uint8_t y, uint8_t size, uint8_t index, uint32_t fColor, uint32_t bColor); 
void LCD_Cross(uint16_t x, uint16_t y, uint16_t len, uint32_t fColor);                                     
void LCD_DispFlush(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const uint16_t *pData);        

#endif
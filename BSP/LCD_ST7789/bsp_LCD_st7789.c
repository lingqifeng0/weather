#include "bsp_LCD_st7789.h"
#include "font.h"

xLCD_TypeDef xLCD = {0};

#define LCD_BL_ON    LCD_BL_GPIO-> BSRR = LCD_BL_PIN;
#define LCD_BL_OFF   LCD_BL_GPIO-> BSRR = LCD_BL_PIN << 16;

volatile typedef struct {
    uint16_t LCD_REG;
    uint16_t LCD_RAM;
} LCD_TypeDef;

#define LCD       ((LCD_TypeDef *) 0x6001FFFE)

// ms延时函数
static volatile uint32_t ulTimesMS;
static void delay_ms(uint16_t ms) {
    ulTimesMS = ms * 16500;
    while (ulTimesMS) ulTimesMS--;
}

// 开启显示
void LCD_DisplayOn(void) { LCD->LCD_REG = 0X29; }
// 关闭显示
void LCD_DisplayOff(void) { LCD->LCD_REG = 0X28; }

// 设置光标位置
static void setCursor(uint16_t  Xpos, uint16_t  Ypos) {
    LCD->LCD_REG = 0X2A;
    LCD->LCD_RAM = Xpos >> 8;
    LCD->LCD_RAM = Xpos & 0XFF;
    LCD->LCD_REG = 0X2B;
    LCD->LCD_RAM = Ypos >> 8;
    LCD->LCD_RAM = Ypos & 0XFF;
}

// 画点
void LCD_DrawPoint(uint16_t  x, uint16_t  y, uint16_t _color) {
    setCursor(x, y);
    LCD->LCD_REG = 0X2C;
    LCD->LCD_RAM = _color;
}

// 初始化
void LCD_Init(void) {
    GPIO_InitTypeDef  GPIO_InitStruct = {0};
    xLCD.FlagInit = 0;

    // 使能外设时钟
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN | RCC_AHB1ENR_GPIOCEN | RCC_AHB1ENR_GPIODEN | RCC_AHB1ENR_GPIOEEN ;

#ifdef USE_STDPERIPH_DRIVER
    // 背光引脚
    GPIO_InitStruct.GPIO_Pin = LCD_BL_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(LCD_BL_GPIO, &GPIO_InitStruct);

    // FSMC引脚配置
    GPIO_InitStruct.GPIO_Pin   = (3 << 0) | (3 << 4) | (7 << 8) | (3 << 14) | GPIO_Pin_7 | GPIO_Pin_11;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_100MHz;
    GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_UP;
    GPIO_Init(GPIOD, &GPIO_InitStruct);

    GPIO_InitStruct.GPIO_Pin = (0X1FF << 7);
    GPIO_Init(GPIOE, &GPIO_InitStruct);

    // 引脚复用
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource0, GPIO_AF_FSMC); GPIO_PinAFConfig(GPIOD, GPIO_PinSource1, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource4, GPIO_AF_FSMC); GPIO_PinAFConfig(GPIOD, GPIO_PinSource5, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource8, GPIO_AF_FSMC); GPIO_PinAFConfig(GPIOD, GPIO_PinSource9, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource10, GPIO_AF_FSMC); GPIO_PinAFConfig(GPIOD, GPIO_PinSource14, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource15, GPIO_AF_FSMC); GPIO_PinAFConfig(GPIOD, GPIO_PinSource11, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource7, GPIO_AF_FSMC);

    GPIO_PinAFConfig(GPIOE, GPIO_PinSource7, GPIO_AF_FSMC); GPIO_PinAFConfig(GPIOE, GPIO_PinSource8, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource9, GPIO_AF_FSMC); GPIO_PinAFConfig(GPIOE, GPIO_PinSource10, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource11, GPIO_AF_FSMC); GPIO_PinAFConfig(GPIOE, GPIO_PinSource12, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource13, GPIO_AF_FSMC); GPIO_PinAFConfig(GPIOE, GPIO_PinSource14, GPIO_AF_FSMC);
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource15, GPIO_AF_FSMC);
#endif

    // 使能FSMC时钟
    RCC->AHB3ENR |= RCC_AHB3ENR_FSMCEN;

    // FSMC时序配置
    FSMC_Bank1->BTCR[0] = 0x00001011; 
    FSMC_Bank1->BTCR[1] = 0x00000504;
    FSMC_Bank1E->BWTR[0] = 0x00000504;

    delay_ms(120);

    // ST7789 核心初始化序列
    LCD->LCD_REG = 0x11; 
    delay_ms(120);

    LCD->LCD_REG = 0x36; LCD->LCD_RAM = 0x00;
    LCD->LCD_REG = 0x3A; LCD->LCD_RAM = 0x05;
    
    LCD->LCD_REG = 0xB2; LCD->LCD_RAM = 0x0C; LCD->LCD_RAM = 0x0C; LCD->LCD_RAM = 0x00; LCD->LCD_RAM = 0x33; LCD->LCD_RAM = 0x33;
    LCD->LCD_REG = 0xB7; LCD->LCD_RAM = 0x35;
    LCD->LCD_REG = 0xBB; LCD->LCD_RAM = 0x19;
    LCD->LCD_REG = 0xC0; LCD->LCD_RAM = 0x2C;
    LCD->LCD_REG = 0xC2; LCD->LCD_RAM = 0x01;
    LCD->LCD_REG = 0xC3; LCD->LCD_RAM = 0x12;
    LCD->LCD_REG = 0xC4; LCD->LCD_RAM = 0x20;
    LCD->LCD_REG = 0xC6; LCD->LCD_RAM = 0x0F;
    LCD->LCD_REG = 0xD0; LCD->LCD_RAM = 0xA4; LCD->LCD_RAM = 0xA1;

    LCD->LCD_REG = 0xE0;
    LCD->LCD_RAM = 0xD0; LCD->LCD_RAM = 0x04; LCD->LCD_RAM = 0x0D; LCD->LCD_RAM = 0x11;
    LCD->LCD_RAM = 0x13; LCD->LCD_RAM = 0x2B; LCD->LCD_RAM = 0x3F; LCD->LCD_RAM = 0x54;
    LCD->LCD_RAM = 0x4C; LCD->LCD_RAM = 0x18; LCD->LCD_RAM = 0x0D; LCD->LCD_RAM = 0x0B;
    LCD->LCD_RAM = 0x1F; LCD->LCD_RAM = 0x23;

    LCD->LCD_REG = 0xE1;
    LCD->LCD_RAM = 0xD0; LCD->LCD_RAM = 0x04; LCD->LCD_RAM = 0x0C; LCD->LCD_RAM = 0x11;
    LCD->LCD_RAM = 0x13; LCD->LCD_RAM = 0x2C; LCD->LCD_RAM = 0x3F; LCD->LCD_RAM = 0x44;
    LCD->LCD_RAM = 0x51; LCD->LCD_RAM = 0x2F; LCD->LCD_RAM = 0x1F; LCD->LCD_RAM = 0x1F;
    LCD->LCD_RAM = 0x20; LCD->LCD_RAM = 0x23;

    LCD->LCD_REG = 0x20; // 关闭反相
    LCD->LCD_REG = 0x29; // 开启显示

    xLCD.id = 0x7789; // 固定ID
    LCD_SetDir(0);
    LCD_Fill(0, 0, xLCD.width, xLCD.height, BLACK);
    LCD_BL_ON;
    xLCD.FlagInit = 1;
}

// 方向设置
void LCD_SetDir(uint8_t dir) {
    uint16_t regval = 0;
    if (dir == 1 || dir == 5 || dir == 6) { 
        xLCD.dir = 1; xLCD.width = 320; xLCD.height = 240; regval = 0x60; 
    } else { 
        xLCD.dir = 0; xLCD.width = 240; xLCD.height = 320; regval = 0x00; 
    }
    LCD->LCD_REG = 0X36;
    //LCD->LCD_RAM = regval | 0x08; // 0x08 代表 RGB 顺序
    LCD->LCD_RAM = regval;           // 修改后：去掉 0x08 改变 RGB 顺序
}

// 填充矩形
void LCD_Fill(uint16_t sx, uint16_t sy, uint16_t ex, uint16_t ey, uint16_t color) {
    uint16_t xlen = ex - sx + 1;
    for (uint16_t i = sy; i <= ey; i++) {
        setCursor(sx, i);
        LCD->LCD_REG = 0X2C;
        for (uint16_t j = 0; j < xlen; j++) LCD->LCD_RAM = color;
    }
}

// 画线
void LCD_Line(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t _color) {
    uint16_t t; int xerr = 0, yerr = 0, delta_x, delta_y, distance;
    int incx, incy, uRow, uCol;
    delta_x = x2 - x1; delta_y = y2 - y1;
    uRow = x1; uCol = y1;
    if (delta_x > 0) incx = 1; else if (delta_x == 0) incx = 0; else { incx = -1; delta_x = -delta_x; }
    if (delta_y > 0) incy = 1; else if (delta_y == 0) incy = 0; else { incy = -1; delta_y = -delta_y; }
    if (delta_x > delta_y) distance = delta_x; else distance = delta_y;
    for (t = 0; t <= distance + 1; t++) {
        LCD_DrawPoint(uRow, uCol, _color);
        xerr += delta_x; yerr += delta_y;
        if (xerr > distance) { xerr -= distance; uRow += incx; }
        if (yerr > distance) { yerr -= distance; uCol += incy; }
    }
}

// 画圆
void LCD_Circle(uint16_t Xpos, uint16_t Ypos, uint16_t Radius, uint16_t _color) {
    int16_t mx = Xpos, my = Ypos, x = 0, y = Radius;
    int16_t d = 1 - Radius;
    while (y > x) {
        LCD_DrawPoint(x + mx, y + my, _color); LCD_DrawPoint(-x + mx, y + my, _color);
        LCD_DrawPoint(-x + mx, -y + my, _color); LCD_DrawPoint(x + mx, -y + my, _color);
        LCD_DrawPoint(y + mx, x + my, _color); LCD_DrawPoint(-y + mx, x + my, _color);
        LCD_DrawPoint(y + mx, -x + my, _color); LCD_DrawPoint(-y + mx, -x + my, _color);
        if (d < 0) d += 2 * x + 3; else { d += 2 * (x - y) + 5; y--; }
        x++;
    }
}

// 字符底层(ASCII)
void drawAscii(uint16_t x, uint16_t y, uint8_t num, uint8_t size, uint32_t bColor, uint32_t fColor) {
    uint8_t temp, csize; uint16_t y0 = y;
    csize = (size / 8 + ((size % 8) ? 1 : 0)) * (size / 2);
    num = num - ' ';
    for (uint8_t t = 0; t < csize; t++) {
        if (size == 12) temp = aFontASCII12[num][t];
        else if (size == 16) temp = aFontASCII16[num][t];
        else if (size == 24) temp = aFontASCII24[num][t];
        else if (size == 32) temp = aFontASCII32[num][t];
        else return;
        for (uint8_t t1 = 0; t1 < 8; t1++) {
            if (temp & 0x80) LCD_DrawPoint(x, y, fColor); else LCD_DrawPoint(x, y, bColor);
            temp <<= 1; y++;
            if (y >= xLCD.height) return;
            if ((y - y0) == size) { y = y0; x++; if (x >= xLCD.width) return; break; }
        }
    }
}

// 字符底层(GBK)
void drawGBK(uint16_t x, uint16_t y, uint8_t *font, uint8_t size, uint32_t bColor, uint32_t fColor) {
    uint8_t temp, GBKData[128]; uint16_t y0 = y;
    uint8_t csize = (size / 8 + ((size % 8) ? 1 : 0)) * (size);
    W25Q128_ReadFontData(font, size, GBKData);
    for (uint8_t t = 0; t < csize; t++) {
        temp = GBKData[t];
        for (uint8_t t1 = 0; t1 < 8; t1++) {
            if (temp & 0x80) LCD_DrawPoint(x, y, fColor); else LCD_DrawPoint(x, y, bColor);
            temp <<= 1; y++;
            if ((y - y0) == size) { y = y0; x++; break; }
        }
    }
}

// 字符串
void LCD_String(uint16_t x, uint16_t y, char *pFont, uint8_t size, uint32_t fColor, uint32_t bColor) {
    if (xLCD.FlagInit == 0) return;
    uint16_t xStart = x;
    if (size != 12 && size != 16 && size != 24 && size != 32) size = 24;
    while (*pFont != 0) {
        if (x > (xLCD.width - size)) { x = xStart; y = y + size; }
        if (y > (xLCD.height - size)) return;
        if (*pFont < 127) { drawAscii(x, y, *pFont, size, bColor, fColor); pFont++; x += size / 2; }
        else { drawGBK(x, y, (uint8_t *)pFont, size, bColor, fColor); pFont += 2; x += size; }
    }
}

// 图片
void LCD_Image(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const uint8_t *image) {
    for (uint16_t i = 0; i < height; i++) {
        setCursor(x, y + i);
        LCD->LCD_REG = 0X2C;
        for (uint16_t j = 0; j < width; j++) {
            LCD->LCD_RAM = image[1] << 8 | *image; image += 2;
        }
    }
}

// 数据块刷屏
void LCD_DispFlush(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const uint16_t *pData) {
    for (uint16_t nowY = y; nowY <= height; nowY++) {
        setCursor(x, nowY);
        LCD->LCD_REG = 0X2C;
        for (uint16_t nowX = x; nowX <= width; nowX++) LCD->LCD_RAM = *pData++;
    }
}

// 自定义汉字
void LCD_ShowChinese(uint8_t x, uint8_t y, uint8_t size, uint8_t index, uint32_t fColor, uint32_t bColor) {
    uint8_t m, temp, x0 = x, y0 = y;
    uint16_t size3 = (size / 8 + ((size % 8) ? 1 : 0)) * size;
    for (uint16_t i = 0; i < size3; i++) {
        if (size == 12) temp = aFontChinese12[index][i];
        else if (size == 16) temp = aFontChinese16[index][i];
        else if (size == 24) temp = aFontChinese24[index][i];
        else if (size == 32) temp = aFontChinese32[index][i];
        else temp = aFontChinese12[index][i];
        for (m = 0; m < 8; m++) {
            if (temp & 0x01) LCD_DrawPoint(x, y, fColor); else LCD_DrawPoint(x, y, bColor);
            temp >>= 1; y++;
        }
        x++;
        if ((x - x0) == size) { x = x0; y0 = y0 + 8; }
        y = y0;
    }
}

// 触摸校准十字
void LCD_Cross(uint16_t x, uint16_t y, uint16_t len, uint32_t fColor) {
    uint16_t temp = len / 2;
    LCD_Line(x - temp, y, x + temp, y, fColor);
    LCD_Line(x, y - temp, x, y + temp, fColor);
}

// 原有测试GUI界面
void LCD_GUI(void) {
    char strTemp[30];
    LCD_Fill(0, 0, xLCD.width, xLCD.height, BLACK);
    LCD_String(8, 0, "STM32F407VET6开发板", 24, WHITE, BLACK);
    LCD_String(72, 28, "设备检测监控", 16, GREY, BLACK);
    LCD_Line(0, 49, 0, 329, GREY);
    LCD_Line(119, 70, 119, 329, GREY);
    LCD_Line(239, 49, 239, 329, GREY);
    LCD_Fill(0, 49, 239, 70, WHITE);
    LCD_String(6, 52, "板载设备", 16, BLACK, WHITE);
    LCD_String(125, 52, "WiFi无线通信", 16, BLACK, WHITE);
    LCD_Fill(119, 125, 239, 145, WHITE);
    LCD_String(125, 127, "CAN通信", 16, BLACK, WHITE);
    LCD_Fill(119, 205, 239, 225, WHITE);
    LCD_String(125, 207, "RS485通信", 16, BLACK, WHITE);
    LCD_Fill(0, 287, 239, 329, WHITE);
    LCD_Line(0, 303, 239, 303, BLACK);
    LCD_Line(119, 287, 119, 329, BLACK);
    LCD_Line(119, 49, 119, 70, BLACK);
    LCD_String(6, 290, "内部温度", 12, BLACK, WHITE);
    LCD_String(6, 306, "启动次数", 12, BLACK, WHITE);
    LCD_String(125, 290, "触摸坐标", 12, BLACK, WHITE);
    LCD_String(125, 306, "运行时长", 12, BLACK, WHITE);
    sprintf(strTemp, "第%d次", xW25Q128 .StartupTimes);
    LCD_String(68, 306, strTemp, 12, BLUE, WHITE);
    
    uint16_t y = 74;
    LCD_String(6, y, "系统时钟", 12, YELLOW, BLACK);
    sprintf(strTemp, "%d", SystemCoreClock / 1000000);
    LCD_String(77, y, strTemp, 12, GREEN, BLACK);
    LCD_String(96, y, "MHz", 12, GREEN, BLACK);
    y = y + 15;
    LCD_String(6, y, "LED指示灯", 12, YELLOW, BLACK);
    LCD_String(90, y, "完成", 12, GREEN, BLACK);
    y = y + 15;
    LCD_String(6, y, "按键中断", 12, YELLOW, BLACK);
    LCD_String(90, y, "完成", 12, GREEN, BLACK);
    y = y + 15;
    LCD_String(6, y, "FLASH存储", 12, YELLOW, BLACK);
    if (xW25Q128.FlagInit == 1) LCD_String(71, y, xW25Q128.type, 12, GREEN, BLACK);
    else LCD_String(90, y, "失败", 12, RED, BLACK);
    y = y + 15;
    LCD_String(6, y, "汉字字库", 12, YELLOW, BLACK);
    if (xW25Q128 .FlagGBKStorage == 1) LCD_String(90, y, "正常", 12, GREEN, BLACK);
    else LCD_String(90, y, "失败", 12, RED, BLACK);
    y = y + 15;
    LCD_String(6, y, "显示屏芯片", 12, YELLOW, BLACK);
    sprintf(strTemp, "%X", xLCD.id);
    if (xLCD.FlagInit == 1) LCD_String(90, y, strTemp, 12, GREEN, BLACK);
    else LCD_String(90, y, "失败", 12, RED, BLACK);
}
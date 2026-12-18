#include "bsp_lcd.h"

#define LCD_WIDTH 240
#define LCD_HEIGHT 320

static uint8_t LCD_buf[LCD_WIDTH * 20 *2];

LCD_Info_t LCD_Info;

static void vlcdAbstract_Absolute(int16_t a, int16_t b, int16_t *value){ // 兩數相減取絕對值
    int16_t mask = (a - b) >> 15;
    *value = ((a - b) ^ mask) - mask;
}

void vlcdLCD_Init(void){
    vlcdLCD_Write_Reg(0xD3);
    LCD_Info.id = ulcdLCD_Read_Data();
    LCD_Info.id = ulcdLCD_Read_Data();
    LCD_Info.id = ulcdLCD_Read_Data();
    LCD_Info.id = (LCD_Info.id << 8) | ulcdLCD_Read_Data();

    if(LCD_Info.id == 0x9341){
        return;
        // LCD_Info.width = 240;
        // LCD_Info.height = 320;

        // vlcdLCD_Write_Reg(0xCF);
        // vlcdLCD_Write_Data(0x00); vlcdLCD_Write_Data(0xC1); vlcdLCD_Write_Data(0x30);

        // vlcdLCD_Write_Reg(0xED);
        // vlcdLCD_Write_Data(0x64); vlcdLCD_Write_Data(0x03); vlcdLCD_Write_Data(0x12); vlcdLCD_Write_Data(0x81);

        // vlcdLCD_Write_Reg(0x28);
        // vlcdLCD_Write_Reg(0x11);
        // vlcdLCD_Write_Reg(0x29);

        // vlcdLCD_Clear(WHITE);
    }
    
    vlcdLCD_Write_Reg(0x04);
    (void)ulcdLCD_Read_Data();
    (void)ulcdLCD_Read_Data();
    LCD_Info.id = ulcdLCD_Read_Data();
    LCD_Info.id = (LCD_Info.id << 8) | ulcdLCD_Read_Data();
    if(LCD_Info.id == 0x8552){ // 顯示器控制晶片型號為ILI9341
        LCD_Info.height = 320;
        LCD_Info.width = 240;
        /* 背光開啟 */
        LCD_BL_ON();
        LL_mDelay(50);
        /* software reset */
        vlcdLCD_Write_Reg(0x01);
        LL_mDelay(120);
        /* sleep mode out */
        vlcdLCD_Write_Reg(0x11);
        LL_mDelay(120);
        /* pixel format */
        vlcdLCD_Write(0x3A, 0x05);
        /* memory access control */
        vlcdLCD_Write(0x36, 0x00);

        // 門極與垂直掃描時序配置 (ST7789V 特有參數)
        vlcdLCD_Write_Reg(0xB2); // Porch Setting
        vlcdLCD_Write_Data(0x0C);
        vlcdLCD_Write_Data(0x0C);
        vlcdLCD_Write_Data(0x00);
        vlcdLCD_Write_Data(0x33);
        vlcdLCD_Write_Data(0x33);

        vlcdLCD_Write_Reg(0xB7); // Gate Control
        vlcdLCD_Write_Data(0x35);

        vlcdLCD_Write_Reg(0xBB); // VCOMS Setting
        vlcdLCD_Write_Data(0x19);

        vlcdLCD_Write_Reg(0xC0); // LCM Control
        vlcdLCD_Write_Data(0x2C);

        vlcdLCD_Write_Reg(0xC2); // VDV and VRH Command Enable
        vlcdLCD_Write_Data(0x01);

        vlcdLCD_Write_Reg(0xC3); // VRH Set
        vlcdLCD_Write_Data(0x12);

        vlcdLCD_Write_Reg(0xC4); // VDV Set
        vlcdLCD_Write_Data(0x20);

        vlcdLCD_Write_Reg(0xC6); // Frame Rate Control (60Hz)
        vlcdLCD_Write_Data(0x0F);

        vlcdLCD_Write_Reg(0xD0); // Power Control 1
        vlcdLCD_Write_Data(0xA4);
        vlcdLCD_Write_Data(0xA1);

        // Positive Gamma Correction
        vlcdLCD_Write_Reg(0xE0);
        vlcdLCD_Write_Data(0xD0); vlcdLCD_Write_Data(0x04); vlcdLCD_Write_Data(0x0D); vlcdLCD_Write_Data(0x11);
        vlcdLCD_Write_Data(0x13); vlcdLCD_Write_Data(0x2B); vlcdLCD_Write_Data(0x3F); vlcdLCD_Write_Data(0x54);
        vlcdLCD_Write_Data(0x4C); vlcdLCD_Write_Data(0x18); vlcdLCD_Write_Data(0x0D); vlcdLCD_Write_Data(0x0B);
        vlcdLCD_Write_Data(0x1F); vlcdLCD_Write_Data(0x23);

        // Negative Gamma Correction
        vlcdLCD_Write_Reg(0xE1);
        vlcdLCD_Write_Data(0xD0); vlcdLCD_Write_Data(0x04); vlcdLCD_Write_Data(0x0C); vlcdLCD_Write_Data(0x11);
        vlcdLCD_Write_Data(0x13); vlcdLCD_Write_Data(0x2C); vlcdLCD_Write_Data(0x3F); vlcdLCD_Write_Data(0x44);
        vlcdLCD_Write_Data(0x51); vlcdLCD_Write_Data(0x2F); vlcdLCD_Write_Data(0x1F); vlcdLCD_Write_Data(0x1F);
        vlcdLCD_Write_Data(0x20); vlcdLCD_Write_Data(0x23);

        // 開啟顯示 (Display ON)
        vlcdLCD_Write_Reg(0x29);        
        LL_mDelay(1);
        // 預設全螢幕清為白色
        vlcdLCD_Clear(WHITE);
        return;
    }

    vlcdLCD_Write_Reg(0x00);
    LCD_Info.id = ulcdLCD_Read_Data();
    if(LCD_Info.id == 0x9325){
        return;
    }
}

inline void vlcdLCD_Write_Reg(uint16_t regval){
    LCD->lcd_reg = regval;
}

inline void vlcdLCD_Write_Data(uint16_t data){
    LCD->lcd_ram = data;
}

inline uint16_t ulcdLCD_Read_Data(void){
    return LCD->lcd_ram;
}

inline void vlcdLCD_Write(uint16_t lcd_reg, uint16_t value){
    LCD->lcd_reg = lcd_reg;
    LCD->lcd_ram = value;
}

void LCD_Set_Window(uint16_t x_start, uint16_t x_end, uint16_t y_start, uint16_t y_end){
    vlcdLCD_Write_Reg(0x2A);
    vlcdLCD_Write_Data(x_start >> 8); vlcdLCD_Write_Data(x_start & 0xFF);
    vlcdLCD_Write_Data(x_end >> 8); vlcdLCD_Write_Data(x_end & 0xFF);
    vlcdLCD_Write_Reg(0x2B);
    vlcdLCD_Write_Data(y_start >> 8); vlcdLCD_Write_Data(y_start & 0xFF);
    vlcdLCD_Write_Data(y_end >> 8); vlcdLCD_Write_Data(y_end & 0xFF);
    vlcdLCD_Write_Reg(0x2C);
}

void vlcdLCD_Clear(uint16_t color){
    uint32_t index = 0;
    uint32_t total_point = LCD_Info.height * LCD_Info.width;

    LCD_Set_Window(0, LCD_Info.width - 1, 0, LCD_Info.height - 1);
    for(index = 0; index < total_point; index++){
        vlcdLCD_Write_Data(color);
    }
}

void vlcdLCD_Draw_Rectangle(uint16_t x_start, uint16_t x_end, uint16_t y_start, uint16_t y_end, uint16_t color){
    uint16_t i;
    /* 畫x軸向的邊 */
    vlcdLCD_Write_Reg(0x2A);
    vlcdLCD_Write_Data(x_start >> 8); vlcdLCD_Write_Data(x_start & 0xFF);
    vlcdLCD_Write_Data(x_end >> 8); vlcdLCD_Write_Data(x_end & 0xFF);
    vlcdLCD_Write_Reg(0x2B);
    vlcdLCD_Write_Data(y_start >> 8); vlcdLCD_Write_Data(y_start & 0xFF);
    vlcdLCD_Write_Data(y_start >> 8); vlcdLCD_Write_Data(y_start & 0xFF);
    vlcdLCD_Write_Reg(0x2C);
    for(i = x_start; i < x_end + 1; i++){
        vlcdLCD_Write_Data(color);
    }

    vlcdLCD_Write_Reg(0x2B);
    vlcdLCD_Write_Data(y_end >> 8); vlcdLCD_Write_Data(y_end & 0xFF);
    vlcdLCD_Write_Data(y_end >> 8); vlcdLCD_Write_Data(y_end & 0xFF);
    vlcdLCD_Write_Reg(0x2C);
    for(i = x_start; i < x_end + 1; i++){
        vlcdLCD_Write_Data(color);
    }

    /* 畫y軸向的邊 */
    vlcdLCD_Write_Reg(0x2A);
    vlcdLCD_Write_Data(x_start >> 8); vlcdLCD_Write_Data(x_start & 0xFF);
    vlcdLCD_Write_Data(x_start >> 8); vlcdLCD_Write_Data(x_start & 0xFF);
    vlcdLCD_Write_Reg(0x2B);
    vlcdLCD_Write_Data(y_start >> 8); vlcdLCD_Write_Data(y_start & 0xFF);
    vlcdLCD_Write_Data(y_end >> 8); vlcdLCD_Write_Data(y_end & 0xFF);
    vlcdLCD_Write_Reg(0x2C);
    for(i = y_start; i < y_end + 1; i++){
        vlcdLCD_Write_Data(color);
    }

    vlcdLCD_Write_Reg(0x2A);
    vlcdLCD_Write_Data(x_end >> 8); vlcdLCD_Write_Data(x_end & 0xFF);
    vlcdLCD_Write_Data(x_end >> 8); vlcdLCD_Write_Data(x_end & 0xFF);
    vlcdLCD_Write_Reg(0x2C);
    for(i = y_start; i < y_end + 1; i++){
        vlcdLCD_Write_Data(color);
    }
}

void LCD_Draw_Point(uint16_t x, uint16_t y, uint16_t color)
{
    vlcdLCD_Write_Reg(0x2A);
    vlcdLCD_Write_Data(x >> 8); vlcdLCD_Write_Data(x & 0xFF);
    vlcdLCD_Write_Data(x >> 8); vlcdLCD_Write_Data(x & 0xFF);
    vlcdLCD_Write_Reg(0x2B);
    vlcdLCD_Write_Data(y >> 8); vlcdLCD_Write_Data(y & 0xFF);
    vlcdLCD_Write_Data(y >> 8); vlcdLCD_Write_Data(y & 0xFF);
    vlcdLCD_Write_Reg(0x2C);

    vlcdLCD_Write_Data(color);
}

void vlcdLCD_Draw_Line(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color)
{    
    if(x0 == x1){ // 垂直線
        uint16_t start = (y0 > y1) ? y1 : y0;
        uint16_t end = (y0 > y1) ? y0 : y1;
        vlcdLCD_Write_Reg(0x2A);
        vlcdLCD_Write_Data(x0 >> 8); vlcdLCD_Write_Data(x0 & 0xFF);
        vlcdLCD_Write_Data(x0 >> 8); vlcdLCD_Write_Data(x0 & 0xFF);
        vlcdLCD_Write_Reg(0x2B);
        vlcdLCD_Write_Data(start >> 8); vlcdLCD_Write_Data(start & 0xFF);
        vlcdLCD_Write_Data(end >> 8); vlcdLCD_Write_Data(end & 0xFF);
        vlcdLCD_Write_Reg(0x2C);
        for(uint16_t i = start; i <= end; i++){
            vlcdLCD_Write_Data(color);
        }
    }
    else if(y0 == y1){ // 水平線
        uint16_t start = (x0 > x1) ? x1 : x0;
        uint16_t end = (x0 > x1) ? x0 : x1;
        vlcdLCD_Write_Reg(0x2A);
        vlcdLCD_Write_Data(start >> 8); vlcdLCD_Write_Data(start & 0xFF);
        vlcdLCD_Write_Data(end >> 8); vlcdLCD_Write_Data(end & 0xFF);
        vlcdLCD_Write_Reg(0x2B);
        vlcdLCD_Write_Data(y0 >> 8); vlcdLCD_Write_Data(y0 & 0xFF);
        vlcdLCD_Write_Data(y0 >> 8); vlcdLCD_Write_Data(y0 & 0xFF);
        vlcdLCD_Write_Reg(0x2C);
        for(uint16_t i = start; i <= end; i++){
            vlcdLCD_Write_Data(color);
        }
    }
    else{
        int16_t dx; vlcdAbstract_Absolute(x0, x1, &dx);
        int16_t dy; vlcdAbstract_Absolute(y0, y1, &dy);

        int16_t step_x = (x0 < x1) ? 1 : -1;
        int16_t step_y = (y0 < y1) ? 1 : -1;

        int16_t err = dx - dy;
        int16_t e2;
        while(1){
            LCD_Draw_Point(x0, y0, color);
            
            if(x0 == x1 && y0 == y1){
                break;
            }
            e2 = 2 * err;
            if(e2 > -dy){
                err -= dy;
                x0 += step_x;
            }
            if(e2 < dx){
                err += dx;
                y0 += step_y;
            }           
        }
    }
}

static void Display_Flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
    uint32_t count = (area->x2 - area->x1 + 1) * (area->y2 - area->y1 + 1);
    uint16_t *p = (uint16_t *)px_map;

    LCD_Set_Window(area->x1, area->x2, area->y1, area->y2);
    while (count--){
        // vlcdLCD_Write_Data(*p++);
        LCD->lcd_ram = *p++;
    }
    lv_display_flush_ready(disp);
}

void lvgl_Port_Init(void)
{
    lv_init();
    lv_tick_set_cb(u32GetTick);

    lv_display_t *disp = lv_display_create(LCD_WIDTH, LCD_HEIGHT);
    lv_display_set_flush_cb(disp, Display_Flush);
    lv_display_set_buffers(disp, LCD_buf, NULL, sizeof(LCD_buf), LV_DISPLAY_RENDER_MODE_PARTIAL);
}
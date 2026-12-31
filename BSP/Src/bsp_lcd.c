#include "bsp_lcd.h"
#include <math.h>
#include "arm_math.h"

#define LCD_WIDTH 240
#define LCD_HEIGHT 320

LCD_Info_t LCD_Info;
static uint8_t LCD_buf[LCD_WIDTH * 20 *2];
lv_display_t *LCD_disp;

static lv_obj_t *chart;
static lv_chart_series_t *ser;
volatile uint8_t g_band[BANDS]; // FFT最終結果(已做處理) 範圍0~100

static q15_t fft_in[FFT_N], fft_out[FFT_N * 2], window[FFT_N], mag[FFT_N / 2];
static arm_rfft_instance_q15 rfft;

/* 32 個頻段的bin，低頻窄、高頻寬 */
static const uint16_t edge[BANDS + 1] = {
    1,2,3,4,5,6,7,8,9,10,11,13,15,17,20,23,26,
    30,35,40,46,53,61,70,80,92,106,122,140,161,185,213,256
};

static void Abstract_Absolute(int16_t a, int16_t b, int16_t *value) // 兩數相減取絕對值
{   // 雖然有可能溢位，但在用到此函數的地方，不會有溢位的情形
    int16_t mask = (a - b) >> 15;
    *value = ((a - b) ^ mask) - mask;
}

static inline void LCD_Write_Reg(uint16_t regval)
{
    LCD->lcd_reg = regval;
}

static inline void LCD_Write_Data(uint16_t data)
{
    LCD->lcd_ram = data;
}

static inline uint16_t LCD_Read_Data(void)
{
    return LCD->lcd_ram;
}

static inline void LCD_Write(uint16_t lcd_reg, uint16_t value)
{
    LCD->lcd_reg = lcd_reg;
    LCD->lcd_ram = value;
}

void LCD_Init(void)
{
    LCD_Write_Reg(0xD3);
    LCD_Info.id = LCD_Read_Data();
    LCD_Info.id = LCD_Read_Data();
    LCD_Info.id = LCD_Read_Data();
    LCD_Info.id = (LCD_Info.id << 8) | LCD_Read_Data();

    if(LCD_Info.id == 0x9341){
        return;
        // LCD_Info.width = 240;
        // LCD_Info.height = 320;

        // LCD_Write_Reg(0xCF);
        // LCD_Write_Data(0x00); LCD_Write_Data(0xC1); LCD_Write_Data(0x30);

        // LCD_Write_Reg(0xED);
        // LCD_Write_Data(0x64); LCD_Write_Data(0x03); LCD_Write_Data(0x12); LCD_Write_Data(0x81);

        // LCD_Write_Reg(0x28);
        // LCD_Write_Reg(0x11);
        // LCD_Write_Reg(0x29);

        // LCD_Clear(WHITE);
    }
    
    LCD_Write_Reg(0x04);
    (void)LCD_Read_Data();
    (void)LCD_Read_Data();
    LCD_Info.id = LCD_Read_Data();
    LCD_Info.id = (LCD_Info.id << 8) | LCD_Read_Data();
    if(LCD_Info.id == 0x8552){ // 顯示器控制晶片型號為ILI9341
        LCD_Info.height = LCD_HEIGHT;
        LCD_Info.width = LCD_WIDTH;
        /* 背光開啟 */
        LCD_BL_ON();
        LL_mDelay(50U);
        /* software reset */
        LCD_Write_Reg(0x01);
        LL_mDelay(120U);
        /* sleep mode out */
        LCD_Write_Reg(0x11);
        LL_mDelay(120U);
        /* pixel format */
        LCD_Write(0x3A, 0x05);
        /* memory access control */
        LCD_Write(0x36, 0x00);

        // 門極與垂直掃描時序配置 (ST7789V 特有參數)
        LCD_Write_Reg(0xB2); // Porch Setting
        LCD_Write_Data(0x0C);
        LCD_Write_Data(0x0C);
        LCD_Write_Data(0x00);
        LCD_Write_Data(0x33);
        LCD_Write_Data(0x33);

        LCD_Write_Reg(0xB7); // Gate Control
        LCD_Write_Data(0x35);

        LCD_Write_Reg(0xBB); // VCOMS Setting
        LCD_Write_Data(0x19);

        LCD_Write_Reg(0xC0); // LCM Control
        LCD_Write_Data(0x2C);

        LCD_Write_Reg(0xC2); // VDV and VRH Command Enable
        LCD_Write_Data(0x01);

        LCD_Write_Reg(0xC3); // VRH Set
        LCD_Write_Data(0x12);

        LCD_Write_Reg(0xC4); // VDV Set
        LCD_Write_Data(0x20);

        LCD_Write_Reg(0xC6); // Frame Rate Control (60Hz)
        LCD_Write_Data(0x0F);

        LCD_Write_Reg(0xD0); // Power Control 1
        LCD_Write_Data(0xA4);
        LCD_Write_Data(0xA1);

        // Positive Gamma Correction
        LCD_Write_Reg(0xE0);
        LCD_Write_Data(0xD0); LCD_Write_Data(0x04); LCD_Write_Data(0x0D); LCD_Write_Data(0x11);
        LCD_Write_Data(0x13); LCD_Write_Data(0x2B); LCD_Write_Data(0x3F); LCD_Write_Data(0x54);
        LCD_Write_Data(0x4C); LCD_Write_Data(0x18); LCD_Write_Data(0x0D); LCD_Write_Data(0x0B);
        LCD_Write_Data(0x1F); LCD_Write_Data(0x23);

        // Negative Gamma Correction
        LCD_Write_Reg(0xE1);
        LCD_Write_Data(0xD0); LCD_Write_Data(0x04); LCD_Write_Data(0x0C); LCD_Write_Data(0x11);
        LCD_Write_Data(0x13); LCD_Write_Data(0x2C); LCD_Write_Data(0x3F); LCD_Write_Data(0x44);
        LCD_Write_Data(0x51); LCD_Write_Data(0x2F); LCD_Write_Data(0x1F); LCD_Write_Data(0x1F);
        LCD_Write_Data(0x20); LCD_Write_Data(0x23);

        // 開啟顯示 (Display ON)
        LCD_Write_Reg(0x29);        
        LL_mDelay(1U);
        // 預設全螢幕清為白色
        LCD_Clear(WHITE);
        return;
    }

    LCD_Write_Reg(0x00);
    LCD_Info.id = LCD_Read_Data();
    if(LCD_Info.id == 0x9325){
        return;
    }
}

void LCD_Set_Window(uint16_t x_start, uint16_t x_end, uint16_t y_start, uint16_t y_end)
{
    LCD_Write_Reg(0x2A);
    LCD_Write_Data(x_start >> 8); LCD_Write_Data(x_start & 0xFF);
    LCD_Write_Data(x_end >> 8); LCD_Write_Data(x_end & 0xFF);
    LCD_Write_Reg(0x2B);
    LCD_Write_Data(y_start >> 8); LCD_Write_Data(y_start & 0xFF);
    LCD_Write_Data(y_end >> 8); LCD_Write_Data(y_end & 0xFF);
    LCD_Write_Reg(0x2C);
}

void LCD_Clear(uint16_t color)
{
    uint32_t index = 0;
    uint32_t total_point = LCD_Info.height * LCD_Info.width;

    LCD_Set_Window(0, LCD_Info.width - 1, 0, LCD_Info.height - 1);
    for(index = 0; index < total_point; index++){
        LCD_Write_Data(color);
    }
}

void LCD_Draw_Rectangle(uint16_t x_start, uint16_t x_end, uint16_t y_start, uint16_t y_end, uint16_t color)
{
    uint16_t i;
    /* 畫x軸向的邊 */
    LCD_Write_Reg(0x2A);
    LCD_Write_Data(x_start >> 8); LCD_Write_Data(x_start & 0xFF);
    LCD_Write_Data(x_end >> 8); LCD_Write_Data(x_end & 0xFF);
    LCD_Write_Reg(0x2B);
    LCD_Write_Data(y_start >> 8); LCD_Write_Data(y_start & 0xFF);
    LCD_Write_Data(y_start >> 8); LCD_Write_Data(y_start & 0xFF);
    LCD_Write_Reg(0x2C);
    for(i = x_start; i < x_end + 1; i++){
        LCD_Write_Data(color);
    }

    LCD_Write_Reg(0x2B);
    LCD_Write_Data(y_end >> 8); LCD_Write_Data(y_end & 0xFF);
    LCD_Write_Data(y_end >> 8); LCD_Write_Data(y_end & 0xFF);
    LCD_Write_Reg(0x2C);
    for(i = x_start; i < x_end + 1; i++){
        LCD_Write_Data(color);
    }

    /* 畫y軸向的邊 */
    LCD_Write_Reg(0x2A);
    LCD_Write_Data(x_start >> 8); LCD_Write_Data(x_start & 0xFF);
    LCD_Write_Data(x_start >> 8); LCD_Write_Data(x_start & 0xFF);
    LCD_Write_Reg(0x2B);
    LCD_Write_Data(y_start >> 8); LCD_Write_Data(y_start & 0xFF);
    LCD_Write_Data(y_end >> 8); LCD_Write_Data(y_end & 0xFF);
    LCD_Write_Reg(0x2C);
    for(i = y_start; i < y_end + 1; i++){
        LCD_Write_Data(color);
    }

    LCD_Write_Reg(0x2A);
    LCD_Write_Data(x_end >> 8); LCD_Write_Data(x_end & 0xFF);
    LCD_Write_Data(x_end >> 8); LCD_Write_Data(x_end & 0xFF);
    LCD_Write_Reg(0x2C);
    for(i = y_start; i < y_end + 1; i++){
        LCD_Write_Data(color);
    }
}

void LCD_Draw_Point(uint16_t x, uint16_t y, uint16_t color)
{
    LCD_Write_Reg(0x2A);
    LCD_Write_Data(x >> 8); LCD_Write_Data(x & 0xFF);
    LCD_Write_Data(x >> 8); LCD_Write_Data(x & 0xFF);
    LCD_Write_Reg(0x2B);
    LCD_Write_Data(y >> 8); LCD_Write_Data(y & 0xFF);
    LCD_Write_Data(y >> 8); LCD_Write_Data(y & 0xFF);
    LCD_Write_Reg(0x2C);

    LCD_Write_Data(color);
}

void LCD_Draw_Line(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color)
{    
    if(x0 == x1){ // 垂直線
        uint16_t start = (y0 > y1) ? y1 : y0;
        uint16_t end = (y0 > y1) ? y0 : y1;
        LCD_Write_Reg(0x2A);
        LCD_Write_Data(x0 >> 8); LCD_Write_Data(x0 & 0xFF);
        LCD_Write_Data(x0 >> 8); LCD_Write_Data(x0 & 0xFF);
        LCD_Write_Reg(0x2B);
        LCD_Write_Data(start >> 8); LCD_Write_Data(start & 0xFF);
        LCD_Write_Data(end >> 8); LCD_Write_Data(end & 0xFF);
        LCD_Write_Reg(0x2C);
        for(uint16_t i = start; i <= end; i++){
            LCD_Write_Data(color);
        }
    }
    else if(y0 == y1){ // 水平線
        uint16_t start = (x0 > x1) ? x1 : x0;
        uint16_t end = (x0 > x1) ? x0 : x1;
        LCD_Write_Reg(0x2A);
        LCD_Write_Data(start >> 8); LCD_Write_Data(start & 0xFF);
        LCD_Write_Data(end >> 8); LCD_Write_Data(end & 0xFF);
        LCD_Write_Reg(0x2B);
        LCD_Write_Data(y0 >> 8); LCD_Write_Data(y0 & 0xFF);
        LCD_Write_Data(y0 >> 8); LCD_Write_Data(y0 & 0xFF);
        LCD_Write_Reg(0x2C);
        for(uint16_t i = start; i <= end; i++){
            LCD_Write_Data(color);
        }
    }
    else{
        int16_t dx; Abstract_Absolute(x0, x1, &dx);
        int16_t dy; Abstract_Absolute(y0, y1, &dy);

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

/*********************************************lvgl***********************************************/
static void Display_Flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) //整個畫面刷新
{
    uint32_t count = (area->x2 - area->x1 + 1) * (area->y2 - area->y1 + 1);
    uint16_t *p = (uint16_t *)px_map;

    LCD_Set_Window(area->x1, area->x2, area->y1, area->y2);
    while (count--){
        // LCD_Write_Data(*p++);
        LCD->lcd_ram = *p++;
    }
    lv_display_flush_ready(disp);
}

static void spectrum_timer_cb(lv_timer_t *t) // 調整y軸並刷新
{
    int32_t *y = lv_chart_get_y_array(chart, ser);
    for (int i = 0; i < BANDS; i++) {
        int32_t v = g_band[i];
        y[i] = (v > y[i]) ? v : (y[i] * 3 + v) / 4;  // 呈現快升慢降
    }
    lv_chart_refresh(chart);
}

void lvgl_Port_Init(void)
{
    lv_init();
    lv_tick_set_cb(u32GetTick);

    LCD_disp = lv_display_create(LCD_WIDTH, LCD_HEIGHT);
    lv_display_set_flush_cb(LCD_disp, Display_Flush);
    lv_display_set_buffers(LCD_disp, LCD_buf, NULL, sizeof(LCD_buf), LV_DISPLAY_RENDER_MODE_PARTIAL);
}

void spectrum_create(void)
{
    chart = lv_chart_create(lv_screen_active()); // 創建lv_chart_t
    lv_obj_set_size(chart, 320, 180); // 設定chart大小
    lv_obj_center(chart);
    lv_chart_set_type(chart, LV_CHART_TYPE_BAR); // 設定chart的類型-線段/柱/x-y座標
    lv_chart_set_point_count(chart, BANDS);
    lv_chart_set_range(chart, LV_CHART_AXIS_PRIMARY_Y, 0, 100); // 設定哪種變動及變動範圍
    lv_chart_set_div_line_count(chart, 0, 0); // 設定垂直分割線和水平分割線數量
    lv_obj_set_style_pad_column(chart, 2, LV_PART_MAIN);  // 柱間距

    ser = lv_chart_add_series(chart, lv_palette_main(LV_PALETTE_CYAN),
                              LV_CHART_AXIS_PRIMARY_Y);
    lv_timer_create(spectrum_timer_cb, 33, NULL);  // 約30fps
}

void fft_setup(void)
{
    arm_rfft_init_q15(&rfft, FFT_N, 0, 1);
    for (int i = 0; i < FFT_N; i++)     /* Hann 視窗 */
        window[i] = (32767 - arm_cos_q15(i * (32768 / FFT_N))) >> 1;
}

void fake_signal(uint32_t freq)         /* 之後換成 I2S 資料 */
{
    uint32_t step = freq * 32768 / 44100, phase = 0;
    for (int i = 0; i < FFT_N; i++) {
        fft_in[i] = arm_sin_q15(phase) >> 1;   /* 半振幅 */
        phase = (phase + step) & 0x7FFF;
    }
}

void spectrum_process(void)
{
    arm_mult_q15(fft_in, window, fft_in, FFT_N);
    arm_rfft_q15(&rfft, fft_in, fft_out);
    arm_cmplx_mag_q15(fft_out, mag, FFT_N / 2);

    for (int b = 0; b < BANDS; b++) {
        q15_t peak = 0;
        for (int k = edge[b]; k < edge[b + 1]; k++)
            if (mag[k] > peak) peak = mag[k];

        int h = (int)((20.0f * log10f(peak + 1.0f) - 24.0f) * 100.0f / 54.0f);
        g_band[b] = h < 0 ? 0 : (h > 100 ? 100 : h);
    }
}
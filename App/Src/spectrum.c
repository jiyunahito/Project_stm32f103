#include "spectrum.h"
#include "bsp_lcd.h"

static uint32_t display_tick = 0;

void Spectrum_Init(void)
{
    spectrum_create();
    fft_setup();
}

void Show_Spectrum(void)
{
    static uint32_t freq = 100;
    if(u32GetTick() - display_tick >= 50){
        display_tick = u32GetTick();
        fake_signal(freq);
        spectrum_process();
        freq += freq / 16 + 1;
        if(freq > 15000) freq = 100;
    }
}
#ifndef BSP_KEY_H
#define BSP_KEY_H

#include "main.h"
#include <stdbool.h>
#include <stdint.h>
/***************************************/
/*PE2 => KEY2, PE3 => KEY1, PE4 => KEY0*/
/***************************************/ 
#define ACTIVE_LOW 0U
#define ACTIVE_HIGH !ACTIVE_LOW

typedef enum{
    KEYSTATE_IDLE = 0, // 空閒狀態
    KEYSTATE_DEBOUNCE_PRESSED, // 正要按下的階段
    KEYSTATE_PRESSED, // 已確認按下
    KEYSTATE_DEBOUNCE_RELEASED // 正要釋放的階段
} ekeyKeyState; // key的狀態機

typedef enum{
    KEY_EVENT_NONE = 0,
    KEY_EVENT_PRESS, // 按下
    KEY_EVENT_RELEASE, // 釋放
    KEY_EVENT_LONG_PRESS // 長按
} ekeyKeyEvent; // key的事件

typedef struct{
    /* key port 硬體設定*/
    GPIO_TypeDef *port;
    uint16_t pin;
    uint16_t active_level;

    uint32_t entry_tick; // 紀錄防彈跳時間
    ekeyKeyEvent pending_event; // 存放待處理事件(如果有兩事件 會保留舊事件 新事件丟棄)
    ekeyKeyState state;  // 狀態機(也可宣告成 uint32_t 如果狀態機不想寫在.h檔的話)
    bool event_taken;  // 事件是否被拿走了
} tkeyKey;

extern tkeyKey tKey0;
extern tkeyKey tKey1;
extern tkeyKey tKey2;

void vkeyKey_Init(GPIO_TypeDef *port, uint16_t pin, uint16_t active_level, tkeyKey *key);
void vkeyKey_Tick(tkeyKey *key);
ekeyKeyEvent ekeyKey_GetEvent(tkeyKey *key);
bool bkeyKey_IsPressed(tkeyKey *key);

#endif
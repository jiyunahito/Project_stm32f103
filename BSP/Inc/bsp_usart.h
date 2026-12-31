#ifndef BSP_USART_H
#define BSP_USART_H

#include "main.h"
#include "stdbool.h"
#include <stdint.h>

/****************************************/
/* PA9 -> USART1_TX, PA10 -> USART1_RX  */
/* USART1_TX <=> DMA1_CH4               */
/* USART1_RX <=> DMA1_CH5               */
/****************************************/
#define UART_BUF_SIZE 128U
#define DMA_BUF_SIZE 128U // 用於DMA的buffer size
#define CMD_SIZE 64 // 串口指令的大小
#define FRAME_READY 1
#define FRAME_NOT_READY 0

#ifndef DEBUG_LOG
#define TRACE(message) ((void)0)
#else
#define TRACE(message) myPrint(message)
#endif

typedef struct{
    uint8_t tx_buffer[UART_BUF_SIZE]; // 存放要傳輸的指令或資料
    volatile uint8_t is_tx_busy; // 確認TX是否在動作 避免傳輸途中tx_buffer被overwrite
    uint16_t tx_size; // 用於紀錄要傳輸的指令有多少個Byte(已包括'\r', '\n' 請查vusartUSART_Print)
    volatile uint16_t tx_index; // 用於中斷(原本用於中斷 但改為DMA後 此變數沒使用)
} TXBuffer_t;

typedef struct{
    volatile uint8_t rx_buffer[UART_BUF_SIZE];
    union {
        volatile uint8_t frame_ready_flag;
        volatile uint8_t overrun_count;
    };        
    volatile uint16_t head;
    volatile uint16_t tail;
} RXBuffer_t;

typedef enum{
    USART_CMD_NONE = 0,
    USART_CMD_LED_ON,
    USART_CMD_UNKNOWN
} USART_CMD_t;

void USART_Init(void);
void myPrint(const char *text, ...) __attribute__((format(printf, 1, 2))); //內部呼叫的API沒有型別檢查 所以強制編譯器進行型別檢查
void RX_on(void);
USART_CMD_t Parse_Packet(void);

void TX_DMA_Init(void);
void RX_DMA_Init(void);
// void RB_Write(RXBuffer_t *buffer, const uint8_t *data, uint16_t len);
void Refresh_DMABuffer(void);

#endif
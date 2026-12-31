#include "key_behavior.h"
#include "bsp_key.h"
#include "bsp_led.h"
#include "bsp_usart.h"

static Key_t key0;
static Key_t key1;
static Key_t key2;

inline void Key_Init_(void)
{
    Key_Init(KEY0_GPIO_Port, KEY0_Pin, ACTIVE_LOW, &key0);
    Key_Init(KEY1_GPIO_Port, KEY1_Pin, ACTIVE_LOW, &key1);
}

inline void Key_Task(void)
{
    static KeyEvent key0_event;
    static KeyEvent key1_event;

    Key_Tick(&key0);
    Key_Tick(&key1);
    key0_event = GetKeyEvent(&key0);
    key1_event = GetKeyEvent(&key1);

    switch (key0_event)
    {
    case KEY_EVENT_PRESS:
      LED_toggle(&LED0);
      LED_toggle(&LED1);
      myPrint("Success");
      myPrint("test!");
      break;
    case KEY_EVENT_LONG_PRESS:
      LED_off(&LED0);
      LED_off(&LED1);      
      break;
    case KEY_EVENT_RELEASE:
      break;  
    default:
      break;
    }

    switch (key1_event)
    {
    case KEY_EVENT_PRESS:
      LED_toggle(&LED0);
      LED_toggle(&LED1);
      myPrint("key1 test");
      myPrint("test2");
      break;
    case KEY_EVENT_LONG_PRESS:
      LED_off(&LED0);
      LED_off(&LED1);      
      break;
    case KEY_EVENT_RELEASE:
      break;  
    default:
      break;
    }
}

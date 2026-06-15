#include "main.h"
#include "milis.h"
#include "sonboard.h"
#include "uart1.h"
#include <stdbool.h>
#include <stdio.h>
#include <stm8s.h>

uint32_t time = 0;
bool S1_pressed;
bool S2_pressed;
uint32_t ms_mezi;
uint32_t ms_mezi_novy;
uint8_t stav;
uint32_t ms;
uint16_t drzim = 0;

void init(void)
{
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);
    init_milis();
    init_uart1();

    GPIO_Init(SB_S1_PORT, SB_S1_PIN, GPIO_MODE_IN_FL_NO_IT);
    GPIO_Init(SB_S2_PORT, SB_S2_PIN, GPIO_MODE_IN_FL_NO_IT);

    GPIO_Init(SB_LED6_PORT, SB_LED6_PIN, GPIO_MODE_OUT_OD_LOW_FAST);
    GPIO_Init(SB_LED7_PORT, SB_LED7_PIN, GPIO_MODE_OUT_OD_LOW_FAST);
    GPIO_Init(SB_LED8_PORT, SB_LED8_PIN, GPIO_MODE_OUT_OD_LOW_FAST);

    GPIO_WriteHigh(SB_LED6_PORT, SB_LED6_PIN);
    GPIO_WriteHigh(SB_LED7_PORT, SB_LED7_PIN);
    GPIO_WriteHigh(SB_LED8_PORT, SB_LED8_PIN);

    TIM3_TimeBaseInit(TIM3_PRESCALER_1, 16000 - 1);
    TIM3_Cmd(ENABLE);
    TIM3_ITConfig(TIM3_IT_UPDATE, ENABLE);
    enableInterrupts();
}

int main(void)
{
    uint32_t time = 0;
    init();

    while (1) {
        if (milis() - time > 10) {
            time = milis();

            if (PUSH(SB_S1)) {
                drzim++;
            }

            if (!PUSH(SB_S1) && S1_pressed) {
                if (drzim > 50) {
                    stav = 0;
                } else {
                    if (stav == 0) { // start
                        stav = 1;
                    } else if (stav == 1) { // stop
                        stav = 2;
                    } else if (stav == 2) { // pokracovani
                        stav = 1;
                    }
                }
                drzim = 0;
            }

            if (PUSH(SB_S2) && !S2_pressed) {
                ms_mezi_novy = ms - ms_mezi;
                ms_mezi = ms;
            }

            // LED1 = bezi, LED2 = stop, LED3 = reset
            GPIO_WriteHigh(SB_LED6_PORT, SB_LED6_PIN);
            GPIO_WriteHigh(SB_LED7_PORT, SB_LED7_PIN);
            GPIO_WriteHigh(SB_LED8_PORT, SB_LED8_PIN);

            if (stav == 1)
                GPIO_WriteLow(SB_LED6_PORT, SB_LED6_PIN);
            if (stav == 2)
                GPIO_WriteLow(SB_LED7_PORT, SB_LED7_PIN);
            if (stav == 0)
                GPIO_WriteLow(SB_LED8_PORT, SB_LED8_PIN);

            printf("Cas: %02lu:%02lu,%lu%lu%lu    Mezicas: "
                   "%lu:%02lu,%lu%lu%lu\r",
                   ms / 60000, (ms % 60000) / 1000, (ms % 1000) / 100,
                   (ms % 100) / 10, ms % 10, ms_mezi_novy / 60000,
                   (ms_mezi_novy % 60000) / 1000, (ms_mezi_novy % 1000) / 100,
                   (ms_mezi_novy % 100) / 10, ms_mezi_novy % 10);

            S1_pressed = PUSH(SB_S1);
            S2_pressed = PUSH(SB_S2);
        }
    }
}

#include "__assert__.h"
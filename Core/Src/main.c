#include "init.h"

#define LED1_SET    BS_B0           // Uses GPIO_A
#define LED2_SET    BS_B1           // Uses GPIO_A
#define LED3_SET    BS_B2           // Uses GPIO_A
#define LED4_SET    BS_B3           // Uses GPIO_A
#define LED5_SET    BS_B4           // Uses GPIO_A
#define LED6_SET    BS_B5           // Uses GPIO_A

#define BUT1        IDR_B0      // Включает светодиоды поочередно
#define BUT2        IDR_B1      // Выключает светодиоды в обратном порядке
#define BUT3        IDR_B2      // Меняет местами функционал кнопок 1 и 2

#define HOLD_TOGGLE 120000
#define BLINK_MASK  0x00000C000UL
#define UINT32_SIZE 4294967295

int main(void){
    GPIO_init();

    int8_t light_amount=0;      // Количество включенных диодов
    uint8_t speed_mode=0;       // Скорость мигания диодов
    uint32_t tick_counter=0;    

    uint32_t toggle_count_1=0;       
    uint32_t toggle_count_2=0;       
    uint32_t toggle_count_3=0;       

    uint8_t BUT1_triggered=0;
    uint8_t BUT2_triggered=0;
    uint8_t BUT3_triggered=0;

    while(1){
        uint8_t light_up_mode=0;    // режим: включаем (1)/выключаем (2) диоды, ничего не делаем (0)

        if (tick_counter<UINT32_SIZE) tick_counter++;
        else tick_counter=0;

        if(BIT_READ(GPIO_B+IDR,BUT3)){          //Проверка сигнала на GPIO_A IDR 7 - Меняет частоту мигания светодиодов
            if (!toggle_count_3) BUT3_triggered=1;
            if (toggle_count_3<HOLD_TOGGLE) toggle_count_3++;
        }
        else if(!BIT_READ(GPIO_B+IDR,BUT3) && BUT3_triggered){
            if (toggle_count_3>=HOLD_TOGGLE && speed_mode) speed_mode--;
            else if (toggle_count_3<HOLD_TOGGLE && speed_mode<2) speed_mode++;
            
            BUT3_triggered=0;
            toggle_count_3=0;
        }

        if(BIT_READ(GPIO_B+IDR,BUT1)){     //Проверка сигнала на GPIO_A IDR 5 - Включает светодиоды
            if (!toggle_count_1) BUT1_triggered=1;
            if (toggle_count_1<HOLD_TOGGLE) toggle_count_1++;
        }
        else if(!BIT_READ(GPIO_B+IDR,BUT1) && BUT1_triggered){
            if (toggle_count_1>=HOLD_TOGGLE) light_up_mode=3;
            else light_up_mode=1;

            BUT1_triggered=0;
            toggle_count_1=0;
        }

        if(BIT_READ(GPIO_B+IDR,BUT2)){     //Проверка сигнала на GPIO_A IDR 6 - Выключает светодиоды
            if (!toggle_count_2) BUT2_triggered=1;
            if (toggle_count_2<HOLD_TOGGLE) toggle_count_2++;
        }
        else if(!BIT_READ(GPIO_B+IDR,BUT2) && BUT2_triggered){
            if (toggle_count_2>=HOLD_TOGGLE) light_up_mode=4;
            else light_up_mode=2;
            
            BUT2_triggered=0;
            toggle_count_2=0;
        }
        
        if (light_up_mode==1) light_amount=(light_amount+1)%7;
        else if (light_up_mode==2) light_amount=abs(-light_amount-6)%7;
        else if (light_up_mode==3) light_amount=6;
        else if (light_up_mode==4) light_amount=0;

        if (tick_counter & BLINK_MASK>>(speed_mode)){
            if (light_amount==1) {
                BIT_SET(GPIO_A+BSRR,LED1_SET);
                BIT_SET(GPIO_A+BSRR,BR_MUL*(LED2_SET+LED3_SET));
                BIT_SET(GPIO_A+BSRR,BR_MUL*(LED4_SET+LED5_SET+LED6_SET));
            }
            else if (light_amount==2) {
                BIT_SET(GPIO_A+BSRR,LED1_SET);
                BIT_SET(GPIO_A+BSRR,LED2_SET+BR_MUL*LED3_SET);
                BIT_SET(GPIO_A+BSRR,BR_MUL*(LED4_SET+LED5_SET+LED6_SET));
            }
            else if (light_amount==3) {
                BIT_SET(GPIO_A+BSRR,LED1_SET);
                BIT_SET(GPIO_A+BSRR,LED2_SET+LED3_SET);
                BIT_SET(GPIO_A+BSRR,BR_MUL*(LED4_SET+LED5_SET+LED6_SET));
            }
            else if (light_amount==4) {
                BIT_SET(GPIO_A+BSRR,LED1_SET);
                BIT_SET(GPIO_A+BSRR,LED2_SET+LED3_SET);
                BIT_SET(GPIO_A+BSRR,LED4_SET+BR_MUL*(LED5_SET+LED6_SET));
            }
            else if (light_amount==5) {
                BIT_SET(GPIO_A+BSRR,LED1_SET);
                BIT_SET(GPIO_A+BSRR,LED2_SET+LED3_SET);
                BIT_SET(GPIO_A+BSRR,LED4_SET+LED5_SET+BR_MUL*LED6_SET);
            }
            else if (light_amount==6) {
                BIT_SET(GPIO_A+BSRR,LED1_SET);
                BIT_SET(GPIO_A+BSRR,LED2_SET+LED3_SET);
                BIT_SET(GPIO_A+BSRR,LED4_SET+LED5_SET+LED6_SET);
            }
            else {
                BIT_SET(GPIO_A+BSRR,BR_MUL*LED1_SET);
                BIT_SET(GPIO_A+BSRR,BR_MUL*(LED2_SET+LED3_SET));
                BIT_SET(GPIO_A+BSRR,BR_MUL*(LED4_SET+LED5_SET+LED6_SET));
            }
        }
        else {
            BIT_SET(GPIO_A+BSRR,BR_MUL*LED1_SET);
            BIT_SET(GPIO_A+BSRR,BR_MUL*(LED2_SET+LED3_SET));
            BIT_SET(GPIO_A+BSRR,BR_MUL*(LED4_SET+LED5_SET+LED6_SET));
        }
    }
}
#include "final.h"

void sistema_init(sistema_t * s){

    RCC -> APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPBEN | RCC_APB2ENR_IOPCEN | RCC_APB2ENR_AFIOEN;

    for(int i = 0; i < 2; i++){
        
        s -> puerto_sens[i] -> CRL &= ~(0xF << (s -> sens[i])*4);
        s -> puerto_sens[i] -> CRL |= (0x4 << (s -> sens[i])*4); 

    }

    for(int i = 0, i < 2; i++){

        if(s -> puls[i] < 8){
            s -> puerto_puls[i] -> CRL &= ~(0xF << (s -> puls[i])*4);
            s -> puerto_puls[i] -> CRL |= (0x4 << (s -> puls[i])*4);

        } else {

            s -> puerto_puls[i] -> CRH &= ~(0xF << ((s -> puls[i])%8)*4);
            s -> puerto_puls[i] -> CRH |= (0x4 << ((s -> plus[i])%8)*4);

        }
    }

    s -> puerto_vent -> CRH &= ~(0xF << ((s -> vent)%8)*4);
    s -> puerto_vent -> CRH |= (0x1 << ((s -> vent)%8)*4);

    s -> puerto_led -> CRL &= ~ (0xF << (s -> led)*4);
    s -> puerto_led -> CRL |= (0x1 << (s -> led)*4);

    AFIO -> EXTICR[0] &= ~(0xF << ((s -> puls[0])%4)*4);
    AFIO -> EXTICR[0] =| (0x1 << ((s -> puls[0])%4)*4);

    AFIO -> EXTICR[3] &= ~(0xF << ((s -> puls[1])%4)*4);
    AFIO -> EXTICR[3] |= (0x2 << ((s -> puls[1])%4)*4);

   for(int i = 0; i < 2; i++){

    EXTI -> IMR |= (0x1 << s -> puls[i]);
    EXTI -> RTSR |= (0x1 << s -> puls[i]);
    EXTI -> FTSR &= ~(0x1 << s -> puls[i]);

   }
   NVIC_SetPriority(EXTI15_10_IRQn, 1);
   NVIC_SetPriority(EXTI2_IRQn, 3);
   NVIC_EnableIRQ(EXTI15_10_IRQn); //1
   NVIC_EnableIRQ(EXTI2_IRQn); //3

}

int temp(sistema_t * s){

    if(s -> puerto_sens[0] -> IDR & (1 << s -> sens[0])){
        return 1;
    } else {
        return 0;
    }
}

int luz(sistema_t * s){

    if(s -> puerto_sens[1] -> IDR & (1 << s -> sens[1])){
        return 1;
    } else{
        return 0;
    }
}

void control(sistema_t * s){

    if(s -> anulado == 0){

        if(temp(s) == 1){

            s -> puerto_vent -> BSRR = (1 << s -> vent);

        }else{

            s -> puerto_vent -> BSRR = (1U << (s -> vent + 16));

        }

        if(luz(s) == 1){

            s -> puerto_led -> BSRR = (1 << s -> led);

        }else{

            s -> puerto_led -> BSRR = (1U << (s -> led + 16));

        }

    }else{

        s -> puerto_led -> BSRR = (1U << (s -> led + 16));
        s -> puerto_vent -> BSRR = (1U << (s -> vent + 16));

    }
}

#include "final.h"

sistema_t sistema;

int main(){

    sistema.puerto_led = GPIOB;
    sistema.puerto_sens[0] = GPIOA;
    sistema.puerto_sens[1] = GPIOA;
    sistema.puerto_puls[0] = GPIOB;
    sistema.puerto_puls[1] = GPIOC;
    sistema.puerto_vent = GPIOB;

    sistema.led = 5;
    sistema.vent = 10;
    sistema.sens[0] = 3;
    sistema.sens[1] = 6;
    sistema.puls[0] = 2;
    sistema.puls[1] = 13;

    sistema.anulado = 0;

    sistema_init(&sistema);

    while(1){

        control(&sistema);

    }

    return 0;
}

void EXTI2_IRQHandler(void){

    if(EXTI -> PR & (0x1 << sistema.puls[0])){

        EXTI -> PR = (0x1 << sistema.puls[0]);

        sistema.anulado = 0;

    }
}

void EXTI15_10_IRQHandler(void){

    if(EXTI -> PR & (0x1 << sistema.puls[1])){

        EXTI -> PR = (0x1 << sistema.puls[1]);

        sistema.anulado = !sistema.anulado;

    }
}

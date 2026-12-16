#ifndef final_h
#define final_h
#include "stm32f103xb.h"

Typedef struct {
    GPIO_TypeDef * puerto_sens[2];
    GPIO_TypeDef * puerto_puls[2];
    GPIO_TypeDef * puerto_led;
    GPIO_TypeDef * puerto_vent;

    int led;
    int sens[2];
    int vent;
    int puls[2];

    volatile int anulado;

} sistema_t;

void sistema_init(sistema_t * s);
int luz(sistema_t * s);
int temp(sistema_t * s);
void control(sistema_t * s);

#endif



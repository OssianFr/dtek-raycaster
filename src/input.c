// Author: Frans Nygren and Ossian Franzén

#include "input.h"

#define move_forwards_sw 9
#define move_backwards_sw 8
#define rotate_left_sw 1
#define rotate_right_sw 0

int get_btn(void) {
    volatile int *button = (volatile int*) 0x040000d0;
    int btn_data = *button;
    return btn_data & 0x1;
}

int get_sw(void) {
    volatile int *swiches = (volatile int*) 0x04000010;
    int sw_data = *swiches;
    return sw_data & 0x3ff;
}

void get_inputs(Input *inputs) {
    int sw = get_sw();
    int btn = get_btn();
    
    (*inputs).move_forwards = (sw >> move_forwards_sw) & 0x1;
    (*inputs).move_backwards = (sw >> move_backwards_sw) & 0x1;
    (*inputs).rotate_left = (sw >> rotate_left_sw) & 0x1;
    (*inputs).rotate_right = (sw >> rotate_right_sw) & 0x1;
    (*inputs).fire = btn;
}
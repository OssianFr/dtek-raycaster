// Author: Frans Nygren

#ifndef INPUT_H
#define INPUT_H

typedef struct {
    int move_forwards;
    int move_backwards;
    int rotate_left;
    int rotate_right;
    int fire;
} Input;

void get_inputs(Input *inputs);
int get_sw(void);
int get_btn(void);

#endif
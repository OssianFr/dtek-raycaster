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

#endif
// Author: Ossian Franzén

void set_displays(int display_number, char value) {
    if (display_number < 0 || display_number > 5) {
        return;
    }
    volatile int *displays = (volatile int*) (0x04000050 + (display_number * 0x10));
    int display_mask;
    switch (value) {
    case '0':
        display_mask = 0b11000000;
        break;
    case '1':
        display_mask = 0b11111001;
        break;
    case '2':
        display_mask = 0b10100100;
        break;
    case '3':
        display_mask = 0b10110000;
        break;
    case '4':
        display_mask = 0b10011001;
        break;
    case '5':
        display_mask = 0b10010010;
        break;
    case '6':
        display_mask = 0b10000010;
        break;
    case '7':
        display_mask = 0b11111000;
        break;
    case '8':
        display_mask = 0b10000000;
        break;
    case '9':
        display_mask = 0b10010000;
        break;
    case 'a':
        display_mask = 0b10001000;
        break;
    case 'b':
        display_mask = 0b10000011;
        break;
    case 'c':
        display_mask = 0b11000110;
        break;
    case 'd':
        display_mask = 0b10100001;
        break;
    case 'e':
        display_mask = 0b10000110;
        break;
    case 'f':
        display_mask = 0b10001110;
        break;
    case 'g':
        display_mask = 0b10000010;
        break;
    case 'h':
        display_mask = 0b10001011;
        break;
    case 'i':
        display_mask = 0b11001111;
        break;
    case 'j':
        display_mask = 0b11100001;
        break;
    case 'k':
        display_mask = 0b10001111;
        break;
    case 'l':
        display_mask = 0b11000111;
        break;
    case 'm':
        display_mask = 0b11001000;
        break;
    case 'n':
        display_mask = 0b11001000;
        break;
    case 'o':
        display_mask = 0b10100011;
        break;
    case 'p':
        display_mask = 0b10001100;
        break;
    case 'q':
        display_mask = 0b10011000;
        break;
    case 'r':
        display_mask = 0b10101111;
        break;
    case 's':
        display_mask = 0b10010010;
        break;
    case 't':
        display_mask = 0b10000111;
        break;
    case 'u':
        display_mask = 0b11000001;
        break;
    case 'v':
        display_mask = 0b11100011;
        break;
    case 'w':
        display_mask = 0b10000001;
        break;
    case 'x':
        display_mask = 0b11001001;
        break;
    case 'y':
        display_mask = 0b10010001;
        break;
    case 'z':
        display_mask = 0b10100100;
        break;
    case '.':
        display_mask = 0b01111111;
        break;
    case '?':
        display_mask = 0b10101100;
        break;
    case '!':
        display_mask = 0b01111101;
        break;
    default:
        display_mask = 0b11111111;
    }
    *displays = display_mask;
}

void display_string(char string[6]) {
    for (int i = 0; i < 6; i++) {
        set_displays(i, string[(5 - i)]);
    }
}
/*
 * labmain.c
 * Lab 3 - Assignment 1: I/O Programming
 */

#include <stdint.h>

//assembler functions from timetemplate.S
extern void display_string(char *str);
extern void delay(int ms);
extern void tick(int *timep);
extern void time2string(char *buf, int time);

// addresses for DTEK-V 
#define LED_BASE     0x04000000
#define SW_BASE      0x04000010
#define DISP_BASE    0x04000050
#define BTN_BASE     0x040000d0

//leads 10 first diods, 10 lowest bits
void set_leds(int led_mask) {
    volatile int *led_ptr = (volatile int *)LED_BASE;
    *led_ptr = led_mask & 0x3FF;
}

// reads switch, 10 lowest bits, cant read over 10
int get_sw(void) {
    volatile int *sw_ptr = (volatile int *)SW_BASE;
    return (*sw_ptr) & 0x3FF;
}

// reads switch 2, first usable button
int get_btn(void) {
    volatile int *btn_ptr = (volatile int *)BTN_BASE;
    return (*btn_ptr) & 0x1;
}

//controls one of 7 segment displays (index 0 to 5)
void set_displays(int display_number, int value) {
    volatile int *disp_ptr = (volatile int *)(DISP_BASE + (display_number * 0x10));
    *disp_ptr = value;
}

int main(void) {
    int mytime = 0x5957;  // Starttime
    char text_buf[10];

    // Startsequens, lights first 4 diods one by onee
    int led_val = 0;
    while (led_val <= 0xF) {
        set_leds(led_val);
        delay(1000);
        led_val++;
    }

    // infinite loop for clock I/O
    while (1) {
        tick(&mytime);
        time2string(text_buf, mytime);
        display_string(text_buf);

        // checks if button is pressed
        if (get_btn()) {
            int sw = get_sw();
            int sw_select = (sw >> 6) & 0x3; // De två mest signifikanta av de relevanta switcharna
            int sw_value = sw & 0x3F;        // De 6 lägsta switcharna för värdet

            if (sw_select == 1) {
                // Uppdate second
            } else if (sw_select == 2) {
                // Uppdatera minute
            } else if (sw_select == 3) {
                // Uppdatera hour
            }
        }

        delay(1000);
    }

    return 0;
}


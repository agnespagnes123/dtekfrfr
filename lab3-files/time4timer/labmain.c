/*
 * labmain.c
 * Lab 3 - Assignment 2: Timer Programming
 * DTEK-V / RISC-V
 */

#include <stdint.h>

//assembly functions from timetemplate.S
extern void display_string(char *str);
extern void tick(int *timep);
extern void time2string(char *buf, int time);

//mapped I/O addresses for DTEK-V
#define LED_BASE         0x04000000
#define SW_BASE          0x04000010
#define DISP_BASE        0x04000050
#define BTN_BASE         0x040000d0

// Timer mapped registers, 0x04000020 - 0x0400003F
#define TMR_CTRL         ((volatile uint32_t *) 0x04000020)
#define TMR_PERIOD       ((volatile uint32_t *) 0x04000024)
#define TMR_EVENT        ((volatile uint32_t *) 0x04000028)

// Global counter to track 10 timeouts (10 * 100 ms = 1 s)
int timeoutcount = 0;

// Control the 10 LEDs (10 LSBs)
void set_leds(int led_mask) {
    volatile int *led_ptr = (volatile int *)LED_BASE;
    *led_ptr = led_mask & 0x3FF;
}

// Read toggle switches (10 LSBs)
int get_sw(void) {
    volatile int *sw_ptr = (volatile int *)SW_BASE;
    return (*sw_ptr) & 0x3FF;
}

// Read push-button 2
int get_btn(void) {
    volatile int *btn_ptr = (volatile int *)BTN_BASE;
    return (*btn_ptr) & 0x1;
}

// Control one of six 7-segment displays with index 0 to 5
void set_displays(int display_number, int value) {
    volatile int *disp_ptr = (volatile int *)(DISP_BASE + (display_number * 0x10));
    *disp_ptr = value;
}

//start hardware devices, with timer for 100 ms timeouts
void labinit(void) {
    // Board frequency is 30 MHz, 30,000,000 cycles per s
    // so then for 100 ms timeout: 30,000,000 * 0.1 = 3,000,000 cycles
    *TMR_PERIOD = 3000000;
    
    // Start the timer and enable continuous mode (Control bits: bit 0 = start, bit 1 = continuous).
    *TMR_CTRL = 0x3;
}

int main(void) {
    int mytime = 0x5957;  // Initial time
    char text_buf[10];

    // Initialize timer and hardware peripherals
    labinit();

    // Infinite loop checking the timer event flag instead of the delay() func
    while (1) {
        // Check if the timer event flag is set (bit 0 of TMR_EVENT)
        if (*TMR_EVENT & 0x1) {
            // Acknowledge/reset the timer event flag by writing 0 to it
            *TMR_EVENT = 0;

            // Increment timeout counter (10 timeouts = 1 second gone)
            timeoutcount++;
            if (timeoutcount >= 10) {
                timeoutcount = 0;
                
                // Tick the clock and update display string once per s
                tick(&mytime);
                time2string(text_buf, mytime);
                display_string(text_buf);
            }
        }

        // Poll push-buttons and switches for time setting
        if (get_btn()) {
            int sw = get_sw();
            int sw_select = (sw >> 6) & 0x3; 
            int sw_value = sw & 0x3F;        

            if (sw_select == 1) {
                // Update seconds counter
            } else if (sw_select == 2) {
                // Update minutes counter
            } else if (sw_select == 3) {
                // Update hours counter
            }
        }
    }

    return 0;
}
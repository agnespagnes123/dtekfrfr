/*
   labmain.c
   Lab 3 - Assignment 3: Interrupts
   Based on course template
*/

//Below functions found in other files. '
extern void print(const char*);
extern void print_dec(unsigned int);
extern void display_string(char*);
extern void time2string(char*, int);
extern void tick(int*);
extern void delay(int);
extern int nextprime(int);

// Funktion deklarations f interruption
extern void enable_interrupt(void);

int mytime = 0x5957;
int prime = 1234567;
int timeoutcount = 0;

//function that will be called when an interrupt is triggered
void handle_interrupt(unsigned cause) {
    // 1. Acknowledge timer interupptions flags
    // timers address to reset flag
    volatile int *timer_event = (volatile int *)0x04000028; // Exempel på timer-adress för event-flagga
    *timer_event = 0;

    // 2. timer 10 breaks, once per second
    timeoutcount++;
    if (timeoutcount >= 10) {
        timeoutcount = 0;
        tick(&mytime); // clock ticks one second
    }

    //7-segment display code???
}

/* Add your code here for initializing interrupts. */
void labinit(void) {
    // 1.set period (100 ms / 30 MHz)
    volatile int *timer_ctrl = (volatile int *)0x04000020;
    volatile int *timer_cmp  = (volatile int *)0x04000024;
    
    // cofigure timer values, 300000 cykles for 100 ms by 30 MHz
    *timer_cmp = 3000000; 
    *timer_ctrl = 0x7; // Start timern, aktivate interrupt och automatic reload (timer-spec)

    // 2. global breaks and timer breaks
    enable_interrupt();
}

// code goes into main as well as any needed functions
int main(void) {
    // Call labinit()
    labinit();

    // Enter a forever loop running prime numbers in the background
    while (1) {
        print("Prime: ");
        prime = nextprime(prime);
        print_dec(prime);
        print("\n");
    }
}


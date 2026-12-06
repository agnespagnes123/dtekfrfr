/*
 * snake.c - Simple Snake Game for DTEK-V / IS1200
 */

#include <stdint.h> //includes fixed-width data types, esp uint8_t, 8-bit int

// Screen and Grid settings
#define VGA_BASE     0x08000000 // start adress in memory
#define SCREEN_WIDTH  320
#define SCREEN_HEIGHT 240
#define BLOCK_SIZE    10 // define every "block" as 10 pixels
#define GRID_WIDTH    (SCREEN_WIDTH / BLOCK_SIZE)
#define GRID_HEIGHT   (SCREEN_HEIGHT / BLOCK_SIZE) // divides screen as a grid
#define MAX_SNAKE_LEN (GRID_WIDTH * GRID_HEIGHT) //max snake lenght

// Board hardware addresses specific for dtek board
#define LED_BASE     0x04000000 //memory address for LEDs
#define SW_BASE      0x04000010 //memory address for physical toggle switches
#define BTN_BASE     0x040000d0 // memory address for buttons on the board

// Creating tructure to hold coordinates x and y on the grid
typedef struct { //basically creating a custom variable type to track everything
    int x;
    int y;
} Point; // x and y coordinate are bundled

// Helper functions declarations needed for compilor
void draw_block(int gx, int gy, uint8_t color);
void clear_screen(uint8_t color);
void set_leds(int led_mask);
int get_sw(void);
void delay(int ms);

// makes single 10x10 pixel colored block on the screen
void draw_block(int gx, int gy, uint8_t color) {
    volatile uint8_t *vga = (volatile uint8_t *)VGA_BASE; //pointer vga, volatile- memory can change externaly,prevents unwanted optimization (toggles etc)
    int start_x = gx * BLOCK_SIZE; //multiply by 10 to get block size/ pixel coordinates
    int start_y = gy * BLOCK_SIZE; 
    
    //nested loop that colors all pixels
    for (int y = 0; y < BLOCK_SIZE; y++) {
        for (int x = 0; x < BLOCK_SIZE; x++) {
            vga[(start_y + y) * SCREEN_WIDTH + (start_x + x)] = color; //calculate index in screen array, for 2D screen in 1D array
        }
    }
}

// Clears the whole screen with one color, eg black 0x00
void clear_screen(uint8_t color) {
    volatile uint8_t *vga = (volatile uint8_t *)VGA_BASE;
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++) {
        vga[i] = color;
    } //loops through all pixels on screen
}

// Turns on LEDs on the board
void set_leds(int led_mask) {
    volatile int *led_ptr = (volatile int *)LED_BASE;
    *led_ptr = led_mask & 0x3FF; //goes to memory address inside led_ptr and writes new value
} //dtek-v board only has 10 leds, can only understand 10 bits (0x3FF) - keeps only 10 lowest bits

// Reads the toggle switches on the board
int get_sw(void) {
    volatile int *sw_ptr = (volatile int *)SW_BASE;
    return (*sw_ptr) & 0x3FF; //reads state and masks
}

//delay function to control game speed
void delay(int ms) {
    for (int i = 0; i < ms * 1000; i++) {
        volatile int temp = i;
        (void)temp; 
    }
}

int main(void) {
    while (1) {
    Point snake[MAX_SNAKE_LEN]; //creates array of point stryuct to store coordinates of all snake parts
    int snake_len = 2;         // Start with length 2 for now
    int dir_x = 1;             // Start moving right (X = 1, Y = 0)
    int dir_y = 0;
    int score = 0;
    
    // Clear screen to black
    clear_screen(0x00);

    // Place the initial snake in the middle of the screen
    for (int i = 0; i < snake_len; i++) {
        snake[i].x = (GRID_WIDTH / 2) - i;
        snake[i].y = GRID_HEIGHT / 2;
    }

    // Sets initial apple position
    //is there better way to do this???
    Point apple = { 10, 10 };

    // Draw the starting snake (green) and apple (red)
    for (int i = 0; i < snake_len; i++) {
        draw_block(snake[i].x, snake[i].y, 0x1C); 
    }
    draw_block(apple.x, apple.y, 0xE0); 

    // Main game loop
    while (1) { //start infinite loop
        // Read switch inputs to change direction
        int sw = get_sw(); //reads switches
        if ((sw & 0x1) && dir_y == 0) {       // Switch 0: Up (checks if its on/off), also a spärr
            dir_x = 0; dir_y = -1; 
        } else if ((sw & 0x2) && dir_y == 0) { // Switch 1: Down
            dir_x = 0; dir_y = 1;  
        } else if ((sw & 0x4) && dir_x == 0) { // Switch 2: Left
            dir_x = -1; dir_y = 0; 
        } else if ((sw & 0x8) && dir_x == 0) { // Switch 3: Right
            dir_x = 1; dir_y = 0;  
        }

        //  Calculate new head position (temp variable) adds the change in direction
        Point new_head = { snake[0].x + dir_x, snake[0].y + dir_y };

        //  Check if snake goes outside grid/into wall which causes game over
        if (new_head.x < 0 || new_head.x >= GRID_WIDTH || new_head.y < 0 || new_head.y >= GRID_HEIGHT) {
            set_leds(0x3FF); 
            delay(2000);
            break;
        }

        // Check if snake hit itself causes game over
        int collision = 0;
        for (int i = 0; i < snake_len; i++) {
            if (new_head.x == snake[i].x && new_head.y == snake[i].y) {
                collision = 1;
                break; //go out from loop
            }
        }
        if (collision) {
            set_leds(0x3FF); //lights all
            delay(5000); //pauses game for 5 s until start of next game
            break;
        }

        // Check if snake eats the apple
        if (new_head.x == apple.x && new_head.y == apple.y) {
            score++;
            set_leds(score); // Show score on LEDs
            snake_len++;     // Grow longer!
            
            // Spawn a new apple position
            apple.x = (score * 7) % GRID_WIDTH;
            apple.y = (score * 13) % GRID_HEIGHT;
            draw_block(apple.x, apple.y, 0xE0); 
        } else {
            // If no apple eaten, erase the last tail block and shift body forward
            draw_block(snake[snake_len - 1].x, snake[snake_len - 1].y, 0x00);
            
           
        }
         for (int i = snake_len - 1; i > 0; i--) {
                snake[i] = snake[i - 1];
            }

        //Update head position on screen
        snake[0] = new_head;
        draw_block(snake[0].x, snake[0].y, 0x1C);

        // Control game speed (delay between frames)
        delay(1000);
    }
}
    return 0;
}
//outside main
void __attribute__((interrupt)) handle_interrupt(void) {
  
}

void labinit(void) {
    // Initiating
}
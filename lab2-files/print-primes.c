/*
 print-primes.c
 By David Broman.
 Last modified: 2015-09-15
 This file is in the public domain.
*/

#include <stdio.h>
#include <stdlib.h>

#define COLUMNS 6

int counter = 0;

// from assignment 1
int is_prime(int n) {
    if (n <= 1) return 0;
    for (int i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            return 0;
        }
    }
    return 1;
}

// 2. Hjälpfunktion för formatering och kolumnbrytning
void print_number(int n) {
    printf("%10d ", n);
    counter++;
    if (counter >= COLUMNS) {
        printf("\n");
        counter = 0;
    }
}

void print_primes(int n) {
    for (int i = 2; i <= n; i++) {
        if (is_prime(i)) {
            print_number(i);
        }
    }
}

// 'argc' contains the number of program arguments, and
// 'argv' is an array of char pointers, where each
// char pointer points to a null-terminated string.
int main(int argc, char *argv[]) {
    if (argc == 2) {
        print_primes(atoi(argv[1]));
    } else {
        printf("Please state an integer number.\n");
    }
    return 0;
}
/*
 sieves.c
 Lab 2 - Assignment 3
*/

#include <stdio.h>
#include <stdlib.h>

#define COLUMNS 6

int counter = 0;

// Hjälpfunktion för formatering och kolumnbrytning (från Assignment 2)
void print_number(int n) {
    printf("%10d ", n);
    counter++;
    if (counter >= COLUMNS) {
        printf("\n");
        counter = 0;
    }
}

// Assignment 3: Sieve of Eratosthenes med stack-allokering
void print_sieves(int n) {
    if (n < 2) return;

    // Allokera array på stacken med char (1 byte per element) 
    // så att totala minnet inte överstiger n + 8 bytes.
    char arr[n + 1];

    // Steg 1: Nollställ arrayen (0 = ej markerad / primtal)
    for (int i = 0; i <= n; i++) {
        arr[i] = 0;
    }

    arr[0] = 1;
    arr[1] = 1;

    // Steg 2-4: Sök igenom multiplar av p
    for (int p = 2; p * p <= n; p++) {
        if (arr[p] == 0) {
            for (int i = p * p; i <= n; i += p) {
                arr[i] = 1; // 1 = markerad (ej primtal)
            }
        }
    }

    // Steg 5: Skriv ut alla omarkerade tal
    for (int i = 2; i <= n; i++) {
        if (arr[i] == 0) {
            print_number(i);
        }
    }

    // Säkerställ radbrytning om sista raden inte är full
    if (counter != 0) {
        printf("\n");
        counter = 0;
    }
}

int main(int argc, char *argv[]) {
    if (argc == 2) {
        print_sieves(atoi(argv[1]));
    } else {
        printf("Please state an integer number.\n");
    }
    return 0;
}
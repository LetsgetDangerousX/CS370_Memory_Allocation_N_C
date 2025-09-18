/**
 * CS370 Fall 2025 : Amber Ferrell
 * HW1 : Dynamic Memory Allocation in C
 * Driver program that sets random seed & executes MemoryManager functions
 */

#include <stdio.h>
#include <stdlib.h>
#include "MemoryManager.h"

/**
 * Main Function - the entry point to the program
 * @param argc : argument count
 * @param argv : argument values -> seed value
 * @return : 0 upon success and 1 on error
 */
int main(int argc, char **argv) {

        if (argc !=2) {
            printf("Usage: %s <seed>\n",argv[0]);
            return 1;}

    int seed = atoi(argv[1]);
    srand(seed);
    printf("[Driver] With seed: %d\n",seed);

    float running_ratio = get_running_ratio();
    printf("[Driver] AVG perfect_sqr/non_perfect_sqr ratio: %f\n", running_ratio);

    return 0;
    
}
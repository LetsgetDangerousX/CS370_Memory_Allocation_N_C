/**
 * CS370 Fall 2025 : Amber Ferrell
 * HW1 : Dynamic Memory Allocation in C
 * Header files for the MemoryManager functions
 */

#ifndef MEMORYMANAGER_H
#define MEMORYMANAGER_H

// Function declarations 

int random_in_range(int lower_bound, int upper_bound);
int count_perfect_sqr(int *array, int arraySize);
float get_running_ratio();
int* safe_malloc(int size);
int* tracked_malloc(int size);
void tracked_free(void *ptr, int size);
void print_memory_summary();


#endif
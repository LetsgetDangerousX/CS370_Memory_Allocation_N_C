#ifndef MEMORYMANAGER_H
#define MEMORYMANAGER_H

// declarations

int random_int_range(int lower_bound, int upper_bound);
int count_perfect_sqr(int *array, int arraySize);
float get_running_ratio;
int* safe_malloc(int size);
int* tracked_malloc(void *ptr, int size);
void tracked_free(void *ptr, int size);
void print_memory_summary();


#endif
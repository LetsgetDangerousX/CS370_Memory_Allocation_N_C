#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "MemoryManager.h"

// global counter to track active mem allocations
static int memory_allocations = 0;

/**
 * FUNCTION: safe memory allocation for integer arrays
 * @param size the number of int elements to allocate
 * @return ptr to the allocate memory block
 * failure: EXIT_FAILURE
 */
int* safe_malloc(int size) {
    int *ptr = (int*)malloc(size * sizeof(int));

    // error check
    if (ptr == NULL) {
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
return ptr;
}


/**
 * FUNCTION: track memory allocation in real-time
 *           calls safe_malloc to allocate mem and increments 
 *           memory_allocations counter
 * @param size : # of int elements to allocate
 * @return a ptr to allocated mem block (inherits from safe_malloc^^)
 */ 
int* tracked_malloc(int size) {
    int *ptr = safe_malloc(size);
    memory_allocations++;
    return ptr;
}

/**
 * FUNCTION:  track mem deallocation that decrements internal 
 *              memory_allocations counter
 * @param ptr to the memory block to free it; handles NULL safely
 * @return void
 */
void tracked_free(void *ptr, int size){
    if(ptr != NULL) {
        free(ptr);
        memory_allocations--;
    }
}

/**
 * FUNCTION: generate final mem usage report
 *           indicates memory leaks or successful memory freed
 * OUTPUT:   summary to stdout showing count of remaining allocations and 
 *           warning if count is greater than zero 
 */

void print_memory_summary(){
    printf("[MemoryManager] Finaly summary - %d memory blocks still allocated\n", memory_allocations);

    if (memory_allocations > 0) 
        {printf("[MemoryManager] WARNING: Potential memory leak detected!\n")}
        else
        {printf("[MemoryManager] All memory successfully freed\n");}
}


// gen rand# in range 
int random_in_range(int lower_bound, int upper_bound) {
    return ((rand() % (upper_bound - lower_bound)) + lower_bound);
}
// check if # is perfect sqr
int is_perfect_square(int num){
    if (num < 0) return 0;
    int root = (int)sqrt(num);
    return (root * root == num);
}
// count perfect sqrs in array
int count_perfect_sqr(int *array, int arraySize) {
    int count = 0;
    for(int i = 0; i < arraySize; i++){
        if (is_perfect_sqr(array[i])) {
            count++;
        }
    }
    return count;
}

// implement get_running_ratio
float get_running_ratio() {
    int maxSquareCount = 0;
    int maxCountIteration = 0;
    float total_ratio = 0.0;
}

// gen # of iterations (50-200)
// print statement
// gen array size
// allocate on heap
// pop array w/rand# (50-199 inclusive; put 50-200)
// count perfect sqrs
// calc ratio ( avoid zero div) as float
// track iteration w/ max perfect sqrs
// free allocated mem
// print results
// return average ratio (total_ratio/ iterations)

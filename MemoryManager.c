/**
 * CS370 Fall 2025 : Amber Ferrell
 * HW1 : Dynamic Memory Allocation in C
 * Implementation of memory management, perfect square detection, and ratio calculations
 * 
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "MemoryManager.h"

// global counter to track active mem allocations
static int memory_allocations = 0;

/**
 * FUNCTION: safe_malloc()
 * @brief safe memory allocation & checks for failures
 * @param size : the number of int elements to allocate
 * @return ptr to the allocate memory block
 * @note : will terminate program with error message if it fails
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
 * FUNCTION: tracked_malloc()
 * @brief  : allocates and tracks memory
 * @param size : # of int elements to allocate
 * @return a ptr to allocated mem block
 * @note increments global memory_allocations counter
 */ 
int* tracked_malloc(int size) {
    int *ptr = safe_malloc(size);
    memory_allocations++;
    return ptr;
}

/**
 * FUNCTION: tracked_free
 * @brief : deallocates memory and updates tracking
 * @param ptr : pointer to memory block to free
 * @param size: size of memory block
 * @note decrements global memory_allocations counter; handles NULL pointers
 *  */
void tracked_free(void *ptr, int size){
    if(ptr != NULL) {
        free(ptr);
        memory_allocations--;
    }
}

/**
 * FUNCTION: print_memory_summary
 * @brief :  prints summary of memory allocations status
 * OUTPUT:   summary showing count of remaining allocations
 * OUTPUT:   warning if count is greater than zero 
 * OUTOUT:   success message if all memory is freed
 */

void print_memory_summary(){
    printf("[MemoryManager] Final summary - %d memory blocks still allocated\n", memory_allocations);

    if (memory_allocations > 0) 
        {printf("[MemoryManager] WARNING: Potential memory leak detected!\n");}
        else
        {printf("[MemoryManager] All memory successfully freed\n");}
}


/**
 * FUNCTION:random_in_range
 * @brief : Generate random number wthin the desired range. 
 * @param lower_bound : inclusive lower bound of range
 * @param upper_bound : exclusive upper bound of range
 * @return : a random integer within the range
 */
int random_in_range(int lower_bound, int upper_bound) {
    return ((rand() % (upper_bound - lower_bound)) + lower_bound);
}

/**
 * FUNCTON: is_perfect_square
 * @brief : checks if int is positive & a perfect square
 * @param num number to test
 * @return 1 if # is perfect square, 0 otherwise
 */
int is_perfect_square(int num){
    if (num < 0) return 0;
    int root = (int)sqrt(num);
    return (root * root == num);
}

/**
 * FUNCTION: count_perfect_sqr
 * @brief counts perfect squares in an int array
 * @param array : Pointer to int array
 * @param arraySize : Number of elements in array
 * @return count of perfect squares in array
 */
int count_perfect_sqr(int *array, int arraySize) {
    int count = 0;
    for(int i = 0; i < arraySize; i++){
        if (is_perfect_square(array[i])) {
            count++;
        }
    }
    return count;
}

/**
 * FUNCTION: get_running_ratio
 * @brief Main function performs dynamic mem allocation & perfect square check
 * @param void
 * @return average ratio of perfect sq to not perfect sqs, tracks max perfect squares
 */

float get_running_ratio() {

    int maxCountIteration = 0;
    float maxRatio = 0.0 ;
    float total_ratio = 0.0;

    // gen # of iterations (50-200)
    int iterations = random_in_range(50,200);
    printf("[MemoryManager] Number of iterations is: %d\n", iterations);


    // Loop: generate random size arrays within limits and analyze
    for (int i = 0; i < iterations; i++) {
        int arraySize = random_in_range(50,200);
    
        // allocate on heap
        int *array = tracked_malloc(arraySize);

            // input values of array w/rand# (50-199 inclusive; put 50-200)
            for(int a = 0; a < arraySize; a++){
                array[a] = random_in_range(50,200);
            }
        // count perfect sqrs and not perfect squares
        int perfect_squares = count_perfect_sqr(array, arraySize);
        int non_perfect_squares = arraySize - perfect_squares;

            // calc ratio ( avoid zero div) as float
            float ratio = 0.0;
            if (non_perfect_squares > 0) {
                ratio = (float)perfect_squares / non_perfect_squares;
            }
            total_ratio += ratio;
        
            // track iteration w/ max ratio
        if (ratio > maxRatio) {
            maxRatio = ratio;
            maxCountIteration = i; 
        }
        
        

        // free allocated mem
        tracked_free(array, arraySize);
    }
    
    printf("[MemoryManager] Iteration with MAX perfect_sqr/non_perfect_sqr ratio: %d\n", maxCountIteration);
    print_memory_summary();

    // return average ratio (total_ratio/ iterations)
    return total_ratio / iterations;
}
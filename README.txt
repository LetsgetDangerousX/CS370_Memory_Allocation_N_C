README
======



// scratch work:

┌─────────────────┐    ┌──────────────────────┐
│    Driver.c     │    │   MemoryManager.c    │
│─────────────────│    │──────────────────────│
│ - main()        │◄──►│ - get_running_ratio()│
│ - Parse args    │    │ - random_in_range()  │
│ - Set seed      │    │ - count_perfect_sqr()│
│ - Call MM       │    │ - safe_malloc()      │
│ - Print result  │    │ - tracked_malloc()   │
│                 │    │ - tracked_free()     │
└─────────────────┘    │ - print_memory_summary│
                       └──────────────────────┘

C functions:

Memory Mgmt:
malloc() allocate memory => OS gives memory & provides address
free() release memory
sizeof() get size of data types
int *array => holds addresses where integers live
array[i] => Go to that address + i steps & get int

======================================================
Memory Visualization
-----------------------------------------------------
Memory Address: 0x1000      0x1004      0x1008
DAta:           [ 64 ]      [ 81 ]      [ 121 ]
Array Index:     [0]          [1]          [2]

Pointer 'array' holds: 0x1000 (address of first element)
array[0] -> goes to 0x1000 -> gets 64
array[1] -> goes to 0x1004 -> gets 81
array[2] -> goes to 0x1008 -> gets 121
=======================================================


Random Numbers:
rand() gen rand numbers
srand() seed rand generator

Math:
sqrt() math.h

---------------------------------------------------------
Constrained random #s:

rand() % N give #s 0 to N-1
+ lower_bound shifts range to start where intended
to include upper_bound : random_in_range(min, max + 1)
desired range: 50-200 ; 200 - 50 = 150
rand() % 150 => 0 - 149
+ lower_bound => 0-149 -> 149+50 = 199 => (50-199)
random_in_range(50, 200)

--------------------------------------------------------
I/O 
printf() ourput results
atoi() convert string to int

--------------------------------------------------------
Dynamic Mem Allocations

// allocate mem => heap allocation : manual cleanup
int *array = (int*)malloc(size * sizeof(int));

check if allocation successful:
if (array == NULL) {
    printf("malloc failure");
    exit(EXIT_FAILURE);
}

// use mem
array[0] = 10; // int array[10]; => stack allocation auto cleanup

//free mem when done:
free(array);

-------------------------------------------------------------
random num gen

#include <stdlib.h, time.h>

seed rand # gen 
srand(seed_value);

// gen rand # between 0 and RAND_MAX
int rand_num = rand();

//gen rand # in range [min, max)
int random_in_range(int min, int max){
    return (rand() % (max - min)) + min;
}

-------------------------------------------------------------
perfect sq detect

#include <math.h, stdio.h>

int is_perfect_square(int num) {
    if (num < 0) return 0; // neg# cant be perfect sq

    // calc int sq rt
    int root = (int)sqrt(num);

    // check if sq rt gives back original #
    return(root*root == num);
}

-----------------------------------
-----------------------------------
Understanding Memory Mgmt functions
-----------------------------------
-----------------------------------
safe_malloc() => basic allocation w/ error checking
-------------------

// int* => this function will return a pointer to an int
// size is how many int to allocate
// int *ptr => creates ptr var that will hold mem address
// malloc(size * sizeof(int)) will allocate mem for size integers

int* safe_malloc(int size) {                            
    int *ptr = (int*)malloc(size * sizeof(int));


    if(ptr == NULL) { // means mem alloc failed
        printf("[MemoryManager] Error: Memory allocation failed!\n");
        exit(EXIT_FAILURE); // stops program w error code
    }
    return ptr; // return mem add where array starts
}

---------------------------
tracked_malloc => adds allocation tracking:
-----------------------------


static int memory_allocations = 0; // Global counter
// 'static' means this variable persists between function calls
// It's a counter that tracks how many blocks allocated


int* tracked_malloc(int size) {
    int *ptr = safe_malloc(size); // get mem safely 

    memory_allocations++; // Increment counter

    return ptr; //return mem address 
}

-------------------------
-------------------------
tracked_free() - Tracks deallocations / cleanup
-----------------------

void tracked_free(void *ptr, int size) {
    // void => function returns nothing
    // *ptr can accept any type of ptr


    if (ptr != NULL) {
        // free if ptr pts to something

        free(ptr);
        // release mem back to sys

        memory_allocations--; // decrement counter : freed one block
    }
}
----------------------------------------------
----------------------------------------------
 Helper functions
----------------------------------------------

int random_in_range(int lower_bound, int upper_bound) {
    //rand() gives rand # 0 * RAND_MAX
    //% (upper_bound-lower_bound) gives 0 => (range -1)
    //+ lower_bound shifts to desired range

    return ((rand() % (upper_bound - lower_bound)) + lower_bound);
}

----------------------------------------------
is_perfect_square() - math check
----------------------------
int is_perfect_square(int num) {
    if (num < 0 ) return 0; // no negs!
    
    int root = (int)sqrt(num);
    //sqrt() gives sqrt as double
    //(int) converts it to int (truncates dec)

    return(root * root == num);
    // check if int rt sq'd = original #

}

---------------------------
count_perfect_sqr() -- array processin
keeping count
--------------------------

int count_perfect_sqr(int *array, int arraySize) {
    int count = 0;

    for (int i = 0; i < arraySize; i++) {
        //loop thru every element in array
        // array[i] accesses ith element

        if (is_perfect_sqr(array[i])) {
            count++;

        }
    }
    return count;
}

------------------------------
------------------------------
Main Logic - get_running_ratio()
------------------------------

// this function returns a float 

float get_running_ratio() {

    int maxSqCount = 0;
    int maxCountItr= 0;
    float total_ratio= 0.0;
    // tracker var

    int iterations = random_in_range(50, 200);
    // get rand # of iterations (50-199)

    printf("[MemoryManager] Number of iterations is: %d\n", iterations);

    for(int i = 0; i < iterations; i++) {
        // main will loop iteration times

        int arraySize = random_in_range(50,200);
        // get rand arrsize (50-199)

        int *array = tracked_malloc(arraySize);
        //allocate mem for array
        //array now pts to start of mem block

        for(int j =0; j < arraySize; j++) {
            array[j] = random_in_range(50 , 200);

            // fill each array position w rand#
            // array[j] value at mem address (array + j)
        }

        int perfect_squares = count_perfect_sqr(array, arraySize);
        int non_perfect_squares = arraySize - perfect_squares;
        // result counting

        //convert float for dec division

        float ratio = 0.0;
        it ( non_perfect_squares > 0) {
            ratio = (float)perfect_squares / non_perfect_squares;
        }
        total_ratio += ratio;

        if (perfect_squares > maxSquareCount) {
            maxSquareCount = perfect_squares;
            maxCountIteration = i;

            //track which iteration had most perfect sq
        }

        tracked_free(array, arraySize);
        // free memory!
    }
    // loop completion:
    printf("[MemoryManger] Iteration with MAX ratio: %d\n");
    print_memory_summary();

    return total_ratio / iterations;
    // return avg ratio
}
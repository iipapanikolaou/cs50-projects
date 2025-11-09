// Simulate genetic inheritance of blood type
#define _DEFAULT_SOURCE
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>


int main(void) {
    // Seed random number generator
    srandom(time(0));

    int r = random() % 3 ;

    printf("%ld\n",random() % 3);
    printf("%ld\n",random() % 3);
}

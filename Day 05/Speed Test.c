#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#define RULE_COUNT 1176
#define MAX_ROWS 140
#define MAX_COLS 140


int main()
{
      int i,j,k=0;
      int count=0;
      long total=0;
     
 //  char buffer[4096];
//setvbuf(stdout, buffer, _IOFBF, sizeof(buffer));
            
    printf("Speed Test\n\n");

    

    
    // read entire file in a 2 dimensional array
    // Start in position (1,1) and look for a word starting with "x".  for the first 3 rows and 3 cols only look [down, down-right, right]
    // if found count ++ and move on.
    // if row > 3 you can start looking UP and up-diagonally
    // if col > 3 you can start looking left and left diagonally
    // if rows < max-rows - 2 then you can look up and up-diagonally

    // or just look in every place and if you hit a bounds before completing the word, then bail.  *****



    // ======================================
    // Read entire file of rules into a 2 dimensional array
    // ======================================
    for (k=0;k<3000;k++) { 
        for (i=0; i< 10000000; i++ ) {
            count++;
        }
        total = total + count;
        count = 0;
        printf(" Processed %u loops\n",k);
    }
    return 0;



}


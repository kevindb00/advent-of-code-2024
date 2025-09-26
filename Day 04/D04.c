#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#define MAX_COLS 140
#define MAX_ROWS 140

int find_xmas(char[][MAX_COLS], int, int);
int find_masx(char[][MAX_COLS], int, int);


int main()
{
      int i,j,k=0;
      int row_count=0;
      int char_count=0;
      char input_array[MAX_ROWS][MAX_COLS];
      int num_of_xmas_found=0;
      int num_of_xmas_found_total=0;
      int num_of_masx_found=0;
      int num_of_masx_found_total=0;
      char input_buf[MAX_COLS+5];
      int part_a_answer=0;
      int part_b_answer=0;


      int group1_val=0;
      int group2_val=0;
   
            
    printf("Advent 2024 -  Day 04\n\n");

    // Read in the initial dataset 
    FILE *pFile;
    pFile = fopen ("input_full.txt", "r");
    if (pFile == NULL)
    {
      printf ("error opening file");
      return 0;
    }

    
    // read entire file in a 2 dimensional array
    // Start in position (1,1) and look for a word starting with "x".  for the first 3 rows and 3 cols only look [down, down-right, right]
    // if found count ++ and move on.
    // if row > 3 you can start looking UP and up-diagonally
    // if col > 3 you can start looking left and left diagonally
    // if rows < max-rows - 2 then you can look up and up-diagonally

    // or just look in every place and if you hit a bounds before completing the word, then bail.  *****



    // ======================================
    // Read entire file into a 2 dimensional array
    // ======================================
    while (fgets(input_buf, sizeof(input_buf),pFile)!= NULL)
    {
        for(i=0;i<MAX_COLS;i++)
        {
            input_array[row_count][i] = input_buf[i];
        } 
        row_count++;
    }
    
    
    // Dump the array for debugging
    printf("DUMPING INPUT TABLE\n");
    for (i=0; i<
    row_count; i++ ) {
        for (j=0; j<MAX_COLS; j++) {
            printf("%c",input_array[i][j]);
        }
 //       printf("\n");
    }
 //   printf("\n\n");

    
    // Process starting in top left corner
    printf("\nBeginning processing XMAS...\n\n");
    for (i=0; i<row_count; i++ ) {
        for (j=0; j<MAX_COLS; j++) {
            if ( input_array[i][j] == 'X') {
                    num_of_xmas_found=find_xmas(input_array, i, j );
                    num_of_xmas_found_total = num_of_xmas_found_total + num_of_xmas_found;
            }
        }
    }

    // Process starting in top left corner
    printf("\nBeginning processing MASX...\n\n");
    for (i=0; i<row_count; i++ ) {
        for (j=0; j<MAX_COLS; j++) {
            if ( input_array[i][j] == 'A') {
                    num_of_masx_found=find_masx(input_array, i, j );
                    num_of_masx_found_total = num_of_masx_found_total + num_of_masx_found;
            }
        }
    }
    

    // ========================================================
    // FINAL ANSWERS
    // ========================================================
    part_a_answer = num_of_xmas_found_total;
    part_b_answer = num_of_masx_found_total;
    //part_b_answer = max_total_1+max_total_2+max_total_3;
    printf("\nAnswer to part A is =:%d\n",part_a_answer);
    printf("\nAnswer to part B is =:%d\n",part_b_answer);
    return 0;



}


int find_xmas(char input_array[][MAX_COLS], int row, int col) {

    int num_of_xmas=0;

    // look in all directions. if you pass bounds then fail
    // Look N, NE, E, SE, S, SW, W, NW
    printf("\n== Processing (%d,%d)== ",row,col);
    // ================ Check North
    //printf("Checking North\n");
    if (row<3) {
      //  printf("out of bounds\n");
    } else {
        if (( input_array[row-1][col] == 'M') && ( input_array[row-2][col] == 'A') && ( input_array[row-3][col] == 'S') ) {
            printf("Found xmas in pos %d,%d going north",row,col);
            num_of_xmas++;
        }
    }
    
    // ================ Check NE
    //printf("Checking North-East\n");
    if ( (row<3) || (col>MAX_COLS-4) ) {
      //  printf("out of bounds\n");
    } else {
        if (( input_array[row-1][col+1] == 'M') && ( input_array[row-2][col+2] == 'A') && ( input_array[row-3][col+3] == 'S') ) {
            printf("Found xmas in pos %d,%d going north-east",row,col);
            num_of_xmas++;
        }
    }

    // ================ Check E
    //printf("Checking East\n");
    if ( (col>MAX_COLS-4) ) {
      //  printf("out of bounds\n");
    } else {
        if (( input_array[row][col+1] == 'M') && ( input_array[row][col+2] == 'A') && ( input_array[row][col+3] == 'S') ) {
            printf("Found xmas in pos %d,%d going east",row,col);
            num_of_xmas++;
        }
    }

    // ================ Check sE
    //printf("Checking South-East\n");
    if ( (row > MAX_ROWS-4) || (col > MAX_COLS-4) ) {
      //  printf("out of bounds\n");
    } else {
        if (( input_array[row+1][col+1] == 'M') && ( input_array[row+2][col+2] == 'A') && ( input_array[row+3][col+3] == 'S') ) {
            printf("Found xmas in pos %d,%d going south-east", row, col);
            num_of_xmas++;
        }
    }

    // ================ Check S
    //printf("Checking South\n");
    if ( (row > MAX_ROWS-4)  ) {
      //  printf("out of bounds\n");
    } else {
        if (( input_array[row+1][col] == 'M') && ( input_array[row+2][col] == 'A') && ( input_array[row+3][col] == 'S') ) {
            printf("Found xmas in pos %d,%d going south", row, col);
            num_of_xmas++;
        }
    }

    // ================ Check sW
    //printf("Checking South-West\n");
    if ( (row > MAX_ROWS-4) || (col < 3) ) {
       // printf("out of bounds\n");
    } else {
        if (( input_array[row+1][col-1] == 'M') && ( input_array[row+2][col-2] == 'A') && ( input_array[row+3][col-3] == 'S') ) {
            printf("Found xmas in pos %d,%d going south-west", row, col);
            num_of_xmas++;
        }
    }

    // ================ Check W
    //printf("Checking West\n");
    if ( (col <  3)  ) {
       // printf("out of bounds\n");
    } else {
        if (( input_array[row][col-1] == 'M') && ( input_array[row][col-2] == 'A') && ( input_array[row][col-3] == 'S') ) {
            printf("Found xmas in pos %d,%d going west", row, col);
            num_of_xmas++;
        }
    }

    // ================ Check NW
    //printf("Checking North-West\n");
    if ( (row < 3) || (col < 3) ) {
      //  printf("out of bounds\n");
    } else {
        if (( input_array[row-1][col-1] == 'M') && ( input_array[row-2][col-2] == 'A') && ( input_array[row-3][col-3] == 'S') ) {
            printf("Found xmas in pos %d,%d going north-west", row, col);
            num_of_xmas++;
        }
    }



    return num_of_xmas;
}


int find_masx(char input_array[][MAX_COLS], int row, int col) {

    int num_of_masx=0;

    // look for the "X".
    //printf("\n== Processing (%d,%d)== ",row,col);
    

    
    // ================ Check NE
    //printf("Checking North-East\n");
    if ( (row ==0) || (col == 0) || (col == MAX_COLS-1) || (row == MAX_ROWS-1) ) {
      //  printf("out of bounds\n");
    } else {
        if (
            ( ( (input_array[row+1][col-1] == 'M') && ( input_array[row-1][col+1] == 'S' ) ) || ( (input_array[row-1][col+1] == 'M') && ( input_array[row+1][col-1] == 'S') ) ) &&
            ( ( (input_array[row-1][col-1] == 'M') && ( input_array[row+1][col+1] == 'S' ) ) || ( (input_array[row+1][col+1] == 'M') && ( input_array[row-1][col-1] == 'S') ) )
           )  
        
            {
 //               printf("Found masx in pos %d,%d\n",row,col);
                num_of_masx++;
            }
    }

    


    return num_of_masx;
}





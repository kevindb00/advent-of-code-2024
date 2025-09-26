#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#include <conio.h>
#define MAX_COLS 130
#define MAX_ROWS 130

int move_ahead(char[][MAX_COLS], int, int, char, int*);


int main()
{
      int i,j,k=0;
      int turn_count = 0;
      int row_count=0;
      int char_count=0;
      int steps_taken=0;
      int total_unique_steps=0;
      char input_array[MAX_ROWS][MAX_COLS];
      int total_steps_taken=0;
      int num_of_xmas_found_total=0;
      int num_of_masx_found=0;
      int num_of_masx_found_total=0;
      char input_buf[MAX_COLS+5];
      int part_a_answer=0;
      int part_b_answer=0;
      int start_row=0;
      int start_col=0;
      

      int current_row=0;
      int current_col=0;
     char current_direction;
      bool STILL_PATROLING=true;


      int group1_val=0;
      int group2_val=0;
   

    printf("Advent 2024 -  Day 06\n\n");

    // Read in the initial dataset 
    FILE *pFile;
    pFile = fopen ("input_full.txt", "r");
    if (pFile == NULL)
    {
      printf ("error opening file");
      return 0;
    }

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
    
    // Dump the array for good keeping
    printf("DUMPING INPUT TABLE\n");
    for (i=0; i<
    row_count; i++ ) {
        for (j=0; j<MAX_COLS; j++) {
            printf("%c",input_array[i][j]);
        }
        printf("\n");
    }
    printf("\n\n");


    // ===
    // Find starting starting position
    // ===
    for (i=0; i< row_count; i++ ) {
        for (j=0; j<MAX_COLS; j++) {
            if(input_array[i][j]=='^') {
                start_row = i;
                start_col = j;
                current_row = start_row;
                current_col = start_col;
                current_direction = 'N';
                printf ("Start Position found at: (%d,%d)\n", start_row, start_col);
            }
        }
    }

    // Loop through each empty location on the board and insert a block.  See if it causes an infinite loop or ends.
    // Keep count of the infinate loops.

    while (STILL_PATROLING) {
        turn_count++;
        //total_unique_steps = 789;
        steps_taken = move_ahead(input_array, current_row, current_col, current_direction, &total_unique_steps);
        printf("< +++++++++++++++  Total Unique Steps = %d ++++++++++++++++\n", total_unique_steps);
        switch (current_direction) {
            
            case 'N' : {
                current_row = current_row - steps_taken;
                current_direction = 'E';
                break;
            }
            case 'E' : {
                current_col = current_col + steps_taken;
                current_direction = 'S';
                break;
            }
            case 'S' : {
                current_row = current_row + steps_taken;
                current_direction = 'W';
                break;
            }
            case 'W' : {
                current_col = current_col - steps_taken;
                current_direction = 'N';
                break;
            }
        }

        
        
        if (
            ( current_row < 0) ||
            ( current_row > MAX_ROWS-1) ||
            ( current_col < 0) ||
            ( current_col > MAX_COLS-1) 
        ) {
            STILL_PATROLING = false;
        } else {

// Dump new array
 //       printf("\033[12A");
 //       sleep(.5);
 //       printf("Dumping new position after %d turns:\n", turn_count );
            for (i=0; i< row_count; i++ ) {
                for (j=0; j<MAX_COLS; j++) {
                    if ((current_row ==i) && (current_col == j)){
                        switch (current_direction) {
                            case 'N' : {
                                input_array[i][j] = '^';
                                break;
                            }
                            case 'E' : {
                                input_array[i][j] = '>';
                                break;
                            }
                            case 'S' : {
                                input_array[i][j] = 'v';
                                break;
                            }
                            case 'W' : {
                                input_array[i][j] = '<';
                                break;
                            }
                        }
                    }
//                   printf("%c",input_array[i][j]);
                }
//               printf("\n");
            }
//            printf("\n\n");

        }

        total_steps_taken = total_steps_taken + steps_taken;
    }

    printf("ENDING POSITION: (%d,%d)\n", current_row, current_col);

  

    // ========================================================
    // FINAL ANSWERS
    // ========================================================
    part_a_answer = total_steps_taken +1;
    //part_b_answer = num_of_masx_found_total;
    //part_b_answer = max_total_1+max_total_2+max_total_3;
    printf("\nAnswer to part A is =:%d\n",part_a_answer);
    printf("\nAnswer to part B is =:%d\n",part_b_answer);
    return 0;



}


int move_ahead(char input_array[][MAX_COLS], int row, int col, char direction, int *new_steps) {

    int steps=0;
    //int new_steps=0;

    //input_array[0][0] = 'G';
    printf("\n== Processing (%d,%d)== ",row,col);
    switch (direction) {
            
            case 'N' : {
                printf("DEBUG.  Looking at: %c  -> (%d,%d)\n", input_array[row-1][col], row-1, col );
                while (
                    (input_array [row-1][col] != '#') &&  (row>0)
                ) {
                    // good step
                    if (input_array[row][col] != 'X') {
                        input_array[row][col] = 'X';
                        (*new_steps)++;
                    }
                    row--;
                    steps++;
                } 
                break;
            }
            case 'E' : {
                while (
                    ( input_array[row][col+1] != '#') &&  (col < MAX_COLS)
                 ) {
                    // good step
                    if (input_array[row][col] != 'X') {
                        input_array[row][col] = 'X';
                        (*new_steps)++;
                    }
                    col++;
                    steps++;
                } 
                break;
            }
            case 'S' : {
                while (
                    (input_array[row+1][col] != '#') &&  (row < MAX_ROWS)
                ) {
                    // good step
                    if (input_array[row][col] != 'X') {
                        input_array[row][col] = 'X';
                        (*new_steps)++;
                    }
                    row++;
                    steps++;
                } 
                break;
            }
            case 'W' : {
                while (
                    (input_array[row][col-1] != '#') &&  (col > 0)
                 ) {
                    // good step
                    if (input_array[row][col] != 'X') {
                        input_array[row][col] = 'X';
                        (*new_steps)++;
                    }
                    col--;
                    steps++;
                } 
                break;
            }

        }


    return steps;
}


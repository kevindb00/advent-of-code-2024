#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#include <conio.h>
#define MAX_COLS 10
#define MAX_ROWS 10
#define MAX_STEPS 6000 

int move_ahead(char[][MAX_COLS], int, int, char, int*, bool*);


int main()
{
      int i,j,k,x,y=0;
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
      int total_loops=0;
      

      int current_row=0;
      int current_col=0;
     char current_direction;
      bool STILL_PATROLING=true;
      bool IN_PATH=false;


      int group1_val=0;
      int group2_val=0;
   
    //clrscr();
    //clrscr();
    //    system("clear");
    //system("cls");

    printf("Advent 2024 -  Day 06\n\n");

    // Read in the initial dataset 
    FILE *pFile;
    pFile = fopen ("input copy.txt", "r");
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





    // ===
    // Find starting starting position
    // ===


    for (x=0;x<MAX_ROWS; x++) {
       for(y=0;y<MAX_COLS;y++) {     
            // ======================================
            // Read entire file into a 2 dimensional array
            // ======================================
            fseek(pFile, 0, SEEK_SET);
            
            while (fgets(input_buf, sizeof(input_buf),pFile)!= NULL)
            {
                for(i=0;i<MAX_COLS;i++)
                {
                    input_array[row_count][i] = input_buf[i];
                } 
                row_count++;
            }
            
            for (i=0; i< row_count; i++ ) {
                for (j=0; j<MAX_COLS; j++) {
                    if(input_array[i][j]=='^') {
                        start_row = i;
                        start_col = j;
                        current_row = start_row;
                        current_col = start_col;
                        current_direction = 'N';
      //                  printf ("Start Position found at: (%d,%d)\n", start_row, start_col);
                        }
                    }
            }


            // Dump the array for good keeping
            input_array[x][y] = 'O';
            printf("DUMPING INPUT TABLE\n");
            for (i=0; i< row_count; i++ ) {
                for (j=0; j<MAX_COLS; j++) {
                    printf("%c",input_array[i][j]);
                }
                printf("\n");
            }
            printf("\n\n");



            row_count=0;
            total_steps_taken=0;
            total_unique_steps=0;
            STILL_PATROLING=true;
            IN_PATH=false;
            





            
            
            while (STILL_PATROLING) {
                if (total_steps_taken > MAX_STEPS) {
                    
                    STILL_PATROLING=false;
                    // check if new barrier is in path. Only count it if it is.
                    if (IN_PATH) {
                        total_loops ++;
                        printf("< +++++++ Found a loop - new barrier at position = (%d,%d) ++++++++++++++++\n", x,y);
                        for (i=0; i< row_count; i++ ) {
                                for (j=0; j<MAX_COLS; j++) {
                                    printf("%c",input_array[i][j]);
                                }
                                printf("\n");
                            }
                            printf("\n\n");
                        }

                }
                
                turn_count++;
                //total_unique_steps = 789;
                steps_taken = move_ahead(input_array, current_row, current_col, current_direction, &total_unique_steps, &IN_PATH);
                total_steps_taken = total_steps_taken + steps_taken;
                //printf("< +++++++++++++++  Total Unique Steps = %d with new barrier at position = (%d,%d) ++++++++++++++++\n", total_unique_steps,x,y);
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
                        }
                    }
                }

             } 
            //   printf("< +++++++++++++++  Total  Steps = %d with new barrier at position = (%d,%d) ++++++++++++++++\n", total_steps_taken,x,y);
               
        }    
    }

    //printf("ENDING POSITION: (%d,%d)\n", current_row, current_col);

  

    // ========================================================
    // FINAL ANSWERS
    // ========================================================
    part_a_answer = total_steps_taken +1;
    part_b_answer = total_loops;
    //part_b_answer = max_total_1+max_total_2+max_total_3;
    //printf("\nAnswer to part A is =:%d\n",part_a_answer);
    printf("\nAnswer to part B is =:%d\n",part_b_answer);
    return 0;



}


int move_ahead(char input_array[][MAX_COLS], int row, int col, char direction, int *new_steps, bool *IN_PATH) {

    int steps=0;
    //printf("\n== Processing (%d,%d)== ",row,col);
    switch (direction) {
            
            case 'N' : {
  //              printf("DEBUG.  Looking at: %c  -> (%d,%d)\n", input_array[row-1][col], row-1, col );
                while (
                    ( (input_array [row-1][col] != '#') && (input_array [row-1][col] != 'O')  ) &&  (row>0)
                ) {
                    // good step
                    if (input_array[row-1][col] == 'O') {
                        *IN_PATH=true;
                    }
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
                    (( input_array[row][col+1] != '#') && (input_array [row][col+1] != 'O') )  &&  (col < MAX_COLS)
                 ) {
                    // good step
                    if (input_array[row][col+1] == 'O') {
                        *IN_PATH=true;
                    }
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
                    ((input_array[row+1][col] != '#') && (input_array [row+1][col] != 'O')) &&  (row < MAX_ROWS)
                ) {
                    // good step
                    if (input_array[row+1][col] == 'O') {
                        *IN_PATH=true;
                    }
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
                    ((input_array[row][col-1] != '#') && (input_array [row][col-1] != 'O') ) &&  (col > 0)
                 ) {
                    // good step
                    if (input_array[row][col-1] == 'O') {
                        *IN_PATH=true;
                    }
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


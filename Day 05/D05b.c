#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#define RULE_COUNT 1176
#define MAX_ROWS 140
#define MAX_COLS 140

int check_row(int[50], int, int[50], int[50]);


int main()
{
      int i,j,k=0;
      int count=0;
      int rule_count=0;
      int char_count=0;
      int current_value=0;
      int valid_print_row_total=0;
      char separator;
      char ch;
      //char input_array[MAX_ROWS][MAX_COLS];
      char input_buf[100];
      int pages_to_print[100];
      int part_a_answer=0;
      int part_b_answer=0;
      bool VALID_PRINT_ROW=false;



      int rule_print_before_val=0;
      int rule_print_after_val=0;

      int before_val=0;
      int after_val=0;

      char before_val_char;
      char after_val_char;
      
      int rule_print_before_array[RULE_COUNT];
      int rule_print_after_array[RULE_COUNT];
   
            
    printf("Advent 2025 -  Day 04\n\n");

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
    // Read entire file of rules into a 2 dimensional array
    // ======================================
    for (i=0; i< RULE_COUNT; i++ ) {
        fscanf(pFile,"%d%c%d", &rule_print_before_val, &separator, &rule_print_after_val);
        rule_print_before_array[i] = rule_print_before_val;
        rule_print_after_array[i] = rule_print_after_val;
        printf("Rule %d -  print page %d before page %d\n", i, rule_print_before_val, rule_print_after_val);
    }


    while(fscanf(pFile, "%d%c", &current_value, &ch)!=EOF)
    {
        pages_to_print[count] = current_value;
        count++;
        
        if(ch=='\n') 
        {
            valid_print_row_total = check_row(pages_to_print, count, rule_print_before_array, rule_print_after_array);
            printf("Valid Row total = %d\n",valid_print_row_total);
            count = 0;
            part_a_answer= part_a_answer + valid_print_row_total ;

        }

    }
    // Process the last row
            valid_print_row_total = check_row(pages_to_print, count, rule_print_before_array, rule_print_after_array);
//            printf("Valid Row total = %d\n",valid_print_row_total);
            part_a_answer= part_a_answer + valid_print_row_total ;
    


    // ========================================================
    // FINAL ANSWERS
    // ========================================================
    //part_a_answer = num_of_xmas_found_total;
    //part_b_answer = num_of_masx_found_total;
    //part_b_answer = max_total_1+max_total_2+max_total_3;
    printf("\nAnswer to part A is =:%d\n",part_a_answer);
    //printf("\nAnswer to part B is =:%d\n",part_b_answer);
    return 0;



}


int check_row(int input_array[], int size, int print_before[], int print_after[]) {

    int i,j,z=0;
    bool BAD_ROW=false;
    
    for(i = 0; i < size; i++) 
    {
        printf("%d ", input_array[i]);
    }
    printf("\n");

    for (i=0; i< size; i++){
        for (j=i+1; j< size; j++){
 //           printf("processing val #%d and val#%d\n", input_array[i],input_array[j]);
            // look up before value in after array
            // if found then look up corresponding after value in before array.
            // if found then its a bad row
            for (z=0; z<RULE_COUNT;z++) {
                if ((print_after[z] == input_array[i]) && (print_before[z] == input_array[j])){
                    printf("*** bad row by rule %d.   Exchanging values %d and %d\n",z, input_array[i], input_array[j]);
                    int tmp = input_array[i];
                    input_array[i] = input_array[j];
                    input_array[j] = tmp;
                    BAD_ROW=true;
                }
            }
        }

    }
   
    //DUMP the input array.
    //    printf("Input Array:\n");
     //   for(i=0; i< size; i++ ) {
     //      printf("%d ", input_array[i]);
     //   }
     if (BAD_ROW == true) {
            return input_array[((size+1)/2) -1];
     } else { 
        return 0;
     }
}

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define MAX 20

bool second_chance(int, int[MAX]);
bool validate_row(int, int, int[MAX]);

int main()
{
      int i,j,k=0;
      char c;
      int spec_count=0;
      bool FREEBEE_AVAILABLE=true;
      bool VALID_ROW=false;
      bool FIRST_VAL_IN_ROW=true;
      bool VALID_ON_SECOND_CHANCE=false;
      int previous_val_minus1=0;
      int row_count=0;
      int col_count=0;
      int input_val=0;
      int input_array[MAX-1];
      int total_distance=0;
      int total_sim_score=0;
      int num_of_occurances=0;
      int num_of_safe_reports=0;
      int part_a_answer=0;
      int part_b_answer=0;
      char buf[255];



            
    printf("Advent 2024 -  Day 02\n\n");

    // Read in the initial dataset 
    FILE *pFile;
    pFile = fopen ("input_full.txt", "r");
    if (pFile == NULL)
    {
      printf ("error opening file");
      return 0;
    }

    row_count++;
    col_count++;
    //while (fgets(pFile, &buf) != EOF)
    while (fscanf(pFile,"%u%c", &input_val, &c) != EOF)
    {
 
        input_array[col_count-1]= input_val;
        
        
        
        if (c=='\n') {
            printf("END OF LINE\n");
            
            if (validate_row(col_count, row_count, input_array)==true) {
                num_of_safe_reports++;
                VALID_ROW=true;
            }
            else {
                if(second_chance(col_count, input_array)==true) {
                    num_of_safe_reports++;
                    VALID_ROW=true;
                }
            }
            printf("Num of safe reports=:%d\n",num_of_safe_reports);
            
            row_count++;
            col_count = 1;
        } else {
            col_count++;
        }
        

    }

    //=========
    // No more input
    // process last row
    //=========
    if (validate_row(col_count-1, row_count, input_array)==true) {
                num_of_safe_reports++;
                VALID_ROW=true;
            }
            else {
                if(second_chance(col_count-1, input_array)==true) {
                    num_of_safe_reports++;
                    VALID_ROW=true;
                }
            }
    printf("Num of safe reports=:%d\n",num_of_safe_reports);




    // ========================================================
    // FINAL ANSWERS
    // ========================================================
    part_a_answer = num_of_safe_reports;
    //part_b_answer = total_sim_score;
    //part_b_answer = max_total_1+max_total_2+max_total_3;
    printf("\nAnswer to part A is =:%d\n",part_a_answer);
    printf("\nSpecial count is =:%d\n",spec_count);
    //printf("\nAnswer to part B is =:%d\n",part_b_answer);

    return 0;
}



bool validate_row(int col_count, int row_count, int input_array[]) {

    int i;
    int current_val=0;
    int previous_val=0;
    bool DECREASING=false;
    bool VALID_ROW=true;


    for (i=1;i<=col_count;i++){
        current_val= input_array[i-1];
        //printf ("value=:%u \n",current_val);

        //=========
        // Decide if its increasing or decreasing
        //=========
        if (i == 2) {
            if (current_val < previous_val) {
                DECREASING=true;
                printf("row decreasing... \n");
            } 
            else {
                DECREASING=false;
                printf("row increasing... \n");
            }
        }

        //=========
        // is it a duplicate of the previous?
        //=========
        if (current_val == previous_val) {
                VALID_ROW=false;  
                printf("Kicking out row #%d based on 2 consecutive values\n", row_count); 
        }
        
        //=========
        // is the number heading in the right direction?
        //=========
        if (i > 2) {
                if ((DECREASING==true) && (current_val > previous_val)){
                    VALID_ROW=false;
                    printf("Kicking out row #%d based on was decreasing now increasing\n", row_count); 
                } else {
                    if ((DECREASING==false) && (current_val < previous_val)){
                        VALID_ROW=false;
                        printf("Kicking out row #%d based on was increasing now decreasing\n", row_count);  
                    }
                }
            }

        //=========
        // is the gap too big?
        //=========        
         if(i >= 2 ) {
                if (abs(current_val-previous_val) > 3) {
                        VALID_ROW=false;
                        printf("Kicking out row #%d based on too much distance between\n", row_count); 
                }
         }

        previous_val = current_val;
        //col_count++;
        //previous_val = 99999;
        //VALID_ROW=true;

    }
        
       return VALID_ROW;

}



bool second_chance(int col_count, int input_array[]) {
    
    int i=0;
    int j=0;
    int k=0;
    int z=0;
    int new_array[MAX-1];
    bool SECOND_CHANCE = false;

    printf("Dumping Second Chance Array\n");
    for(z=0;z<=col_count-1;z++) {
        printf("Value # %d = %d\n", z, input_array[z]);
    }
    
    
    for(i=0; i<col_count; i++) {
      k=0;
      printf("Dropping col # %d \n", i+1);
      // drop the i'th value and retry
                for (j=0; j<=col_count-1; j++) {
                    if (j == i) {
                        k++;
                    } 
                    new_array[j]=input_array[k];
                    k++;
                }
    
        printf("Dumping *** NEW Second Chance Array\n");
            for(z=0;z<=col_count-2;z++) {
                printf("Value # %d = %d\n", z, new_array[z]);
            }

        if (validate_row(col_count-1, 999, new_array)==true) {
                return true;
            }

  
    }

    return false;
}



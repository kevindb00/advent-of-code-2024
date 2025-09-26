#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define MAX 1000

int comp(const void* a, const void* b) {
      
      // If a is smaller, positive value will be returned
    return (*(int*)a - *(int*)b);
}

int main()
{
      int i,j,k=0;
      char c;
      int spec_count=0;
      bool FREEBEE_AVAILABLE=true;
      bool VALID_ROW=true;
      bool DECREASING=false;
      bool DECREASING_23=false;
      bool DECREASING_34=false;
      bool FIRST_VAL_IN_ROW=true;
      int current_val=0;
      int previous_val=0;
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
    pFile = fopen ("input.txt", "r");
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
        current_val= input_val;
        printf ("value=:%u \n",current_val);

        //=========
        // Decide if its increasing or decreasing
        //=========
        if (col_count == 2) {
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
                if (FREEBEE_AVAILABLE==true) {
                    FREEBEE_AVAILABLE=false;
                    printf("*** Used a freebee *** and ignored col#%d\n",col_count);
                } else {
                    VALID_ROW=false;  
                    printf("Kicking out row #%d based on 2 consecutive values\n", row_count); 
                }          
        }

        // if col=3 and 4 do something special
        if (col_count == 3) {
            if (current_val > previous_val) { 
                DECREASING_23= false;
                } else {
                    DECREASING_23=true;
                }
        }

        if (col_count == 4) {
            if (current_val > previous_val) { 
                DECREASING_34= false;
                } else {
                    DECREASING_34=true;
                }

                if ((DECREASING==true) && (DECREASING_23==
                false) && (DECREASING_34==true)) {
                    if (FREEBEE_AVAILABLE==true) {
                        FREEBEE_AVAILABLE=false;
                            spec_count++;
                            printf("SPECIAL CASE DECREASING-INCREASING-DECREASING.  dropping COL 1\n");
                            printf("*** Used a freebee *** and ignored col# 1\n",col_count);
                            //DECREASING = false;
                             if (abs(current_val-previous_val) > 3) {
                                    VALID_ROW=false;
                                    printf("Kicking out row #%d based on too much distance between\n", row_count); 
                                }
                    } else {
                        VALID_ROW=false;
                        printf("Kicking out row #%d based on was decreasing now increasing\n", row_count); 
                    }
                } else {
                    if ((DECREASING==false) && (DECREASING_23==true) && (DECREASING_34==false)) {
                            if (FREEBEE_AVAILABLE==true) {
                                FREEBEE_AVAILABLE=false;
                                printf("SPECIAL CASE INCREASING-DECREASING-INCREASING. dropping col 1\n");
                                spec_count++;
                                printf("*** Used a freebee *** and ignored col#%d\n",col_count);
                                //DECREASING=true;
                                if (abs(current_val-previous_val) > 3) {
                                        VALID_ROW=false;
                                        printf("Kicking out row #%d based on too much distance between\n", row_count); 
                                    }
                            } else {
                                    VALID_ROW=false;
                                    printf("Kicking out row #%d based on was increasing now decreasing\n", row_count);  
                                }
                            }
                }
            }

        

        //=========
        // is the number heading in the right direction?
        //=========
        if (col_count > 4) {
                if ((DECREASING==true) && (current_val > previous_val)){
                    if (FREEBEE_AVAILABLE==true) {
                        FREEBEE_AVAILABLE=false;
                            previous_val=previous_val_minus1;
                            col_count--;
                            printf("*** Used a freebee *** and ignored col#%d\n",col_count);
                    } else {
                        VALID_ROW=false;
                        printf("Kicking out row #%d based on was decreasing now increasing\n", row_count); 
                    }
                } else {
                    if ((DECREASING==false) && (current_val < previous_val)){
                        if (FREEBEE_AVAILABLE==true) {
                            FREEBEE_AVAILABLE=false;
                            previous_val=previous_val_minus1;
                            col_count--;
                            printf("*** Used a freebee *** and ignored col#%d\n",col_count);

                        } else {
                            VALID_ROW=false;
                            printf("Kicking out row #%d based on was increasing now decreasing\n", row_count);  
                        }
                            
                    }
                }
            }
            
        //=========
        // is the gap too big?
        //=========        
         if(col_count >= 2 ) {
                if (abs(current_val-previous_val) > 3) {
                    //if (FREEBEE_AVAILABLE==true) {
                    //    FREEBEE_AVAILABLE=false;
                    //    previous_val=previous_val_minus1;
                    //    col_count--;
                    //    printf("*** Used a freebee *** and ignored col#%d\n",col_count);
                    //} else {
                        VALID_ROW=false;
                        printf("Kicking out row #%d based on too much distance between\n", row_count); 
                    //}
                }
         }

        
        //=========
        // re-evaluate increasing or decreasing if we used a freebee
        //=========
        if (FREEBEE_AVAILABLE==false) {
            if (col_count == 2) {
                if (current_val < previous_val) {
                    DECREASING=true;
                    printf("row decreasing... \n");
                } 
                else {
                    DECREASING=false;
                    printf("row increasing... \n");
                }
            }
        }
        
            previous_val_minus1 = previous_val; // go back in time
            previous_val = current_val;
            col_count++;

        
        //=========
        // Process the end of line
        //=========
        if (c=='\n') {
            printf("END OF LINE\n");
            if (VALID_ROW==true) {
                num_of_safe_reports++;
            }
            printf("Num of safe reports=:%d\n",num_of_safe_reports);
            VALID_ROW=true;
            FREEBEE_AVAILABLE=true;
            row_count++;
            col_count = 1;
            previous_val = 99999;
        }

    }



    //=========
    // No more input
    // add count if last row was valid
    //=========
    if (VALID_ROW==true) {
        num_of_safe_reports++;
        printf("Num of safe reports=:%d\n",num_of_safe_reports);
    }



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




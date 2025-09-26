#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#define MAX 1000


int main()
{
      int i,j,k=0;
      int row_count=0;
      int char_count=0;
      int group1_val=0;
      int group2_val=0;
      int group1_array[MAX-1];
      int group2_array[MAX-1];

      int total_sim_score=0;
      int num_of_occurances=0;
      int part_a_answer=0;
      int part_b_answer=0;
      char buf[255];
      char input_char1;
      char input_char2;
      char input_char3;
      char input_char4;
      char input_char5;
      char digit_a;
      int digit_a_count=0;
      char digit_a_string[10];
      int digit_a_value=0;
      
      char digit_b;
      int digit_b_count=0;
      char digit_b_string[10];
      int digit_b_value=0;

      int total_value=0;  
      bool ENABLED=true;    
            
    printf("Advent 2024 -  Day 03\n\n");

    // Read in the initial dataset 
    FILE *pFile;
    pFile = fopen ("input_full.txt", "r");
    if (pFile == NULL)
    {
      printf ("error opening file");
      return 0;
    }

    
    while (fscanf(pFile,"%c%c%c%c", &input_char1, &input_char2, &input_char3, &input_char4 ) != EOF)
    //while (fscanf(pFile,"%d ", &input_calories) != EOF)
    {
        
        //row_count++;
        char_count++;
        if (ENABLED) {     
  //              printf("read #%u =  %c%c%c%c\n",char_count, input_char1, input_char2, input_char3, input_char4);
                if (( input_char1 == 'm') && ( input_char2 == 'u') && ( input_char3 == 'l') && ( input_char4 == '(') ) {
                        printf("YIPPIE - cound mul( in position # %d\n", char_count);

                        // Looking for a number of digits next
                        fseek(pFile, char_count+3, SEEK_SET);
                        fscanf(pFile,"%c", &digit_a);
                        while (isdigit(digit_a)) {
     //                       printf("reading digits: %c\n",digit_a);
                            digit_a_string[digit_a_count]=digit_a;
                            digit_a_count++;                        
                            fscanf(pFile,"%c", &digit_a);
                        }       
                
                        sscanf(digit_a_string, "%d", &digit_a_value);
                        printf("found this first Multipland = %d\n", digit_a_value);

                        if (digit_a == ',') {
    //                        printf("still on track, found a comma\n");

                            fscanf(pFile,"%c", &digit_b);
                            while (isdigit(digit_b)) {
    //                            printf("reading digits: %c\n",digit_b);
                                digit_b_string[digit_b_count]=digit_b;
                                digit_b_count++;                        
                                fscanf(pFile,"%c", &digit_b);
                            }       
                    
                            sscanf(digit_b_string, "%d", &digit_b_value);
                            printf("found this second Multipland = %d\n", digit_b_value);

                            if (digit_b == ')') {
                                printf("done!, found a closing bracket\n");
                                total_value = total_value + (digit_a_value * digit_b_value);
   //                             printf("**** Total Value = %d\n",total_value);
                                char_count = char_count + 3 + digit_a_count + 1 + digit_b_count + 1;

                            } 
                            fseek(pFile, char_count, SEEK_SET);


                        } else {
                            fseek(pFile, char_count+ 3 + digit_a_count + 1, SEEK_SET);
                        }




                        } else {
                            // did not find "mul("
                            // check for "don't"
                            fseek(pFile, char_count-1, SEEK_SET);
                            //fscanf(pFile,"%c%c%c%c%c", &input_char1, &input_char2, &input_char3, &input_char4, &input_char5); 
                            fscanf(pFile,"%c%c%c%c%c", &input_char1, &input_char2, &input_char3, &input_char4, &input_char5); 
  //                          printf("checking for DONT: read #%u =  %c%c%c%c%c\n",char_count, input_char1, input_char2, input_char3, input_char4, input_char5);
                            if (( input_char1 == 'd') && ( input_char2 == 'o') && ( input_char3 == 'n')  && ( input_char4 == '\'') && ( input_char5 == 't')) { 
                                printf("Found a DONT\n");
                                ENABLED=false;
                            } else {
                               //char_count= char_count - 4;
                                fseek(pFile, char_count, SEEK_SET); 
                            }
                        }

       }  else {
        // currently disabled. check for Do
            fscanf(pFile,"%c%c%c%c%c", &input_char1, &input_char2, &input_char3, &input_char4, &input_char5); 
            printf("checking for DONT: read #%u =  %c%c%c%c%c\n",char_count, input_char1, input_char2, input_char3, input_char4, input_char5);
            if ((( input_char1 == 'd') && ( input_char2 == 'o') ) && (( input_char3 != 'n') && ( input_char4 != '\'')  ) ) { 
                printf("Found a DO\n");
                ENABLED=true;
            } else {
                //char_count= char_count - 4;
                fseek(pFile, char_count, SEEK_SET); 
            }
       }
            digit_a_count = 0;
            digit_b_count = 0;
            memset(digit_a_string, 0, sizeof(digit_a_string));
            memset(digit_b_string, 0, sizeof(digit_b_string));

    }
        


    

    // ========================================================
    // FINAL ANSWERS
    // ========================================================
    part_a_answer = total_value;
    part_b_answer = total_sim_score;
    //part_b_answer = max_total_1+max_total_2+max_total_3;
    printf("\nAnswer to part A is =:%d\n",part_a_answer);
    printf("\nAnswer to part B is =:%d\n",part_b_answer);
    return 0;
}




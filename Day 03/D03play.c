#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>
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
      int total_distance=0;
      int total_sim_score=0;
      int num_of_occurances=0;
      int part_a_answer=0;
      int part_b_answer=0;
      char buf[255];
      char input_char1;
      char input_char2;
      char input_char3;
      char input_char4;
      char digit_a;
      int digit_a_count=0;
      char digit_a_string[10];
      int input_both=0;
            
            
    printf("Advent 2024 -  Day 03\n\n");

    input_char1 = '3';
    input_char2 = '4';

    digit_a_string[0]=input_char1;
    digit_a_string[1]=input_char2;

    sscanf(digit_a_string, "%d", &input_both);
    

    printf("value = %d", input_both *2);


    return 0;
}




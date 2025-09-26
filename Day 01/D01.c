#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define MAX 1000

int comp(const void* a, const void* b) {
      
      // If a is smaller, positive value will be returned
    return (*(int*)a - *(int*)b);
}

int main()
{
      int i,j,k=0;
      int row_count=0;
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
            
            
    printf("Advent 2024 -  Day 01\n\n");

    // Read in the initial dataset 
    FILE *pFile;
    pFile = fopen ("input_full.txt", "r");
    if (pFile == NULL)
    {
      printf ("error opening file");
      return 0;
    }

    while (fscanf(pFile,"%d %d", &group1_val, &group2_val) != EOF)
    //while (fscanf(pFile,"%d ", &input_calories) != EOF)
    {
        group1_array[row_count] = group1_val;
        group2_array[row_count] = group2_val;
        row_count++;
        //printf ("value=:%d %d\n",group1_val, group2_val);
    }

    // Sort the array using qsort
    int n = sizeof(group1_array) / sizeof(group1_array[0]);
    qsort(group1_array, n, sizeof(int), comp);

    // Sort the array using qsort
    int m = sizeof(group2_array) / sizeof(group2_array[0]);
    qsort(group2_array, m, sizeof(int), comp);

    for(i=0; i<row_count; i++) {
       total_distance = total_distance + abs(group2_array[i] - group1_array[i]); 
       //printf ("value=:%d %d\n",group1_array[i], group2_array[i]);
    }

    // =======
    // Part 2
    // =======
    for(i=0; i<row_count; i++) {
        for(j=0; j<row_count; j++) {
            if( group1_array[i] == group2_array[j]) {
                num_of_occurances++;                
            }
            total_sim_score = total_sim_score + (num_of_occurances * group1_array[i]);
            num_of_occurances =0;
            //printf ("value=:%d %d\n",group1_array[i], group2_array[i]);
        }
    }





    // ========================================================
    // FINAL ANSWERS
    // ========================================================
    part_a_answer = total_distance;
    part_b_answer = total_sim_score;
    //part_b_answer = max_total_1+max_total_2+max_total_3;
    printf("\nAnswer to part A is =:%d\n",part_a_answer);
    printf("\nAnswer to part B is =:%d\n",part_b_answer);
    return 0;
}




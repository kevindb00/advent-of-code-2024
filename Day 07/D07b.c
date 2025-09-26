#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>
#define MAX 20

bool check_row(unsigned long long, int, int[]);
bool check_row2(unsigned long long, int, int[]);
void decToBinary(int); 
unsigned long long calculate (int, int[], int );
unsigned long long calculate2 (int, int[], int );


int main()
{
      int i,j,k=0;
      int row_count=0;
      int value_count=0;
      unsigned long long line_total_input=0;
      unsigned long long summed_total=0;
      int line_total_calc=0;
      int line_num_of_values=0;
      int input_totals_array[MAX];
      int input_values_array[MAX];
      int input_value;

      char *token;


      int total_sim_score=0;
      int num_of_occurances=0;
      unsigned long long part_a_answer=0;
      unsigned long long part_b_answer=0;
      char buf[255];
      long total_valid_rows=0;  
      bool VALID_ROW=false;    
            
    printf("Advent 2024 -  Day 07\n\n");

    // Read in the initial dataset 
    FILE *pFile;
    pFile = fopen ("input_full.txt", "r");
    if (pFile == NULL)
    {
      printf ("error opening file");
      return 0;
    }

     
    while (fgets(buf, sizeof(buf),pFile) != NULL)
    {  
        
        printf("processing row # %d\n", row_count);
        token = strtok(buf,":");
        line_total_input = atoll(token);
        while (token) {
            // printf("token = %s\n", token);
            token = strtok(NULL, " ");
            input_value = atoi(token);
            if (input_value != 0) {
                input_values_array[value_count] = input_value;
                value_count++;
            }
        }
        // First row read in. now process it.
 //       printf("\nProcessing Row #%d.  What totals to %llu?\n",row_count+1, line_total_input);
        VALID_ROW = check_row2(line_total_input, value_count, input_values_array);
        if (VALID_ROW) { 
            total_valid_rows++;
            VALID_ROW=false;
            summed_total = summed_total + line_total_input;
        }
        
        // reset values for next row.
        value_count=0;
        row_count++;
    }


    // ========================================================
    // FINAL ANSWERS
    // ========================================================
    part_b_answer = summed_total;
    printf("\nAnswer to part B is =:%llu\n",part_b_answer);
    return 0;
}

bool check_row(unsigned long long total, int num_of_values, int input_array[]) {

    int i,j, k=0;
    unsigned long long temp_total=0;


    // try 3^n combinations
    for (i=0;i< pow(2,num_of_values-1); i++) {
        temp_total = calculate(i, input_array, num_of_values);
 //       printf("Attempt # %d of %d at totalling to %llu.  The result that came back is: %llu\n", i+1, (pow(2,num_of_values-1))+1, total , temp_total);
        if (temp_total == total) {
 //           printf(" *** SUCCESS *** \n");
            return true;
        }
    
    }   

    return false;
}

bool check_row2(unsigned long long total, int num_of_values, int input_array[]) {

    int i,j, k=0;
    unsigned long long temp_total=0;


    // try 3^n combinations
    int loop_limit = 4 << (num_of_values *2);
    for (i=0;i< loop_limit; i++) {
        temp_total = calculate2(i, input_array, num_of_values);
  //      printf("Attempt # %d of %d at totalling to %llu.  The result that came back is: %llu\n", i+1, (pow(2,num_of_values-1))+1, total , temp_total);
        if (temp_total == total) {
   //         printf(" *** SUCCESS *** \n");
            return true;
        }
    
    }   

    return false;
}

unsigned long long calculate( int c, int input_array[], int num_of_values) {

    unsigned long long result = input_array[0];
    int d = c;
    int j = 1;
    while (j<num_of_values) {
        long next = input_array[j];
        if ((d & 1) == 1) {
            result *= next;
        } else {
            result += next;
        }
        d = d >> 1;
        j++;
    }


    return result;
}

unsigned long long calculate2( int c, int input_array[], int num_of_values) {

    unsigned long long result = input_array[0];
    int d = c;
    int j = 1;
    char tmp_string[10];
    char tmp_string2[10];
    long next = 0;
    while (j<num_of_values) {
        next = input_array[j];
        //int operator;
        int xoperator = (d & 3);
        switch (xoperator) {
            case 0:
                result += next;
                break;
            case 1:
                result *= next;
                break;
            case 2:
                sprintf(tmp_string, "%i", result);
                sprintf(tmp_string2, "%i", next);
                strcat(tmp_string, tmp_string2);
                result = atoll(tmp_string);
                break;
            case 3:
                return 0;
        }   
        d = d / 4;
        j++;
    }


    return result;
}




void decToBinary(int n) 
{ 
    // array to store binary number 
    int binaryNum[32]; 

    // counter for binary array 
    int i = 0; 
    while (n > 0) { 

        // storing remainder in binary array 
        binaryNum[i] = n % 2; 
        n = n / 2; 
        i++; 
    } 

    // printing binary array in reverse orader 
    for (int j = i - 1; j >= 0; j--) 
        printf("%d",binaryNum[j]); 
} 

// revenue_pc.c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>   // for timing - maybe use later
#include <string.h> // not needed but left in

// returns the max of 2 numbers
int max(int a, int b) {
    return (a > b) ? a : b;
}

// finds max of 3 nums and sets index to which one was max
int max3WithIndex(int a, int b, int c, int* index) {
    if (a >= b && a >= c) {
        *index = 0;
        return a;
    } else if (b >= a && b >= c) {
        *index = 1;
        return b;
    } else {
        *index = 2;
        return c;
    }
}

// Helper function to convert choice numbers to strings
char* choiceToString(int choice) {
    switch (choice) {
        case 0: return "None";
        case 1: return "Repairs";
        case 2: return "Construction";
        default: return "Unknown";
    }
}

// TODO: make this function more efficient someday
void solveRevenueOptimization(int* r, int* c, int n, const char* outputFileName) {
    FILE* outputFile = fopen(outputFileName, "w");
    if (outputFile == NULL) {
        printf("Error opening output file.\n");
        return;
    }
    
    int DEBUG = 0;  // for debugging
    
    // Create a DP table
    int** OPT = (int**)malloc((n+1) * sizeof(int*));
    for (int i = 0; i <= n; i++) {
        OPT[i] = (int*)malloc(3 * sizeof(int));
    }
    
    // Create a choices table
    int** choices = (int**)malloc((n+1) * sizeof(int*));
    for (int i = 0; i <= n; i++)
    {
        choices[i] = (int*)malloc(3 * sizeof(int));
    }
    
    // Base cases for day 1
    OPT[1][0] = 0;          // No job on day 1
    OPT[1][1] = r[0];       // Repairs on day 1
    OPT[1][2] = c[0];       // Construction on day 1
    
    // For day 1, we don't have previous choices - initialize with -1
    choices[1][0] = -1;
    choices[1][1] = -1;
    choices[1][2] = -1;
    
    for (int i = 2; i <= n; i++) {
        int index;
        int prev = i-1;  // redundant but makes code clearer
        
        // If no job on day i
        OPT[i][0] = max3WithIndex(OPT[prev][0], OPT[prev][1], OPT[prev][2], &index);
        choices[i][0] = index;
        
        // If repairs on day i
        OPT[i][1] = max3WithIndex(OPT[prev][0], OPT[prev][1], OPT[prev][2], &index) + r[i-1];
        choices[i][1] = index;
        
        // If construction on day i (can only choose 'none' for day i-1)
        OPT[i][2] = OPT[prev][0] + c[i-1];
        choices[i][2] = 0;  // Always 'none' for the previous day
        
        //printf("Processed day %d\n", i);  // debugging
    }
    
    // Write the DP table
    fprintf(outputFile, "DP Table:\n");
    fprintf(outputFile, "Day\tNone\tRepairs\tConstruction\n");
    
    for (int i = 1; i <= n; i++) {
        fprintf(outputFile, "%d\t%d\t%d\t%d\n", i, OPT[i][0], OPT[i][1], OPT[i][2]);
    }
    
    // Write choices table with character strings instead of integers
    fprintf(outputFile, "\nChoices Table (previous day choice):\n");
    fprintf(outputFile, "Day\tIf None\tIf Repairs\tIf Construction\n");
    
    // Include day 1 (which has no previous day) - using dash instead of N/A
    fprintf(outputFile, "1\t-\t-\t-\n");
    
    // Continue with days 2 through n
    for (int i = 2; i <= n; i++) {
        fprintf(outputFile, "%d\t%s\t%s\t%s\n", 
                i, 
                choiceToString(choices[i][0]), 
                choiceToString(choices[i][1]), 
                choiceToString(choices[i][2]));
    }
    
    // Still calculate the optimal solution (but don't print it)
    int finalDay = n;
    int finalChoice;
    int maxRev = max3WithIndex(OPT[finalDay][0], OPT[finalDay][1], OPT[finalDay][2], &finalChoice);
    
    // Clean up
    fclose(outputFile);
    for (int i = 0; i <= n; i++) {
        free(OPT[i]);
        free(choices[i]);
    }
    free(OPT);
    free(choices);
    
    printf("Results saved to %s\n", outputFileName);
}

int main() {
    // Given values
    int n = 4; // 4 days
    
    int r[] = {1000, 100, 1000, 1000}; // Repair revenues
    int c[] = {500, 5000, 500, 100};   // Construction revenues
    
    // Solve and save
    solveRevenueOptimization(r, c, n, "revenue_pc_out.txt");
    
    return 0;
}
// revenue_pb.c - calculates optimal revenue 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>  // not really needed but I may use later

// returns max of two numbers
int max(int a, int b) {
    return (a > b) ? a : b;
}

// Function to find the maximum of three integers
int max3(int a, int b, int c) {
    return max(max(a, b), c);
}

// Function to solve the revenue optimization problem and save results
void solveRevenueOptimization(int* r, int* c, int n, const char* outputFileName) {
    FILE* outputFile = fopen(outputFileName, "w");
    if (outputFile == NULL) {
        printf("Error opening output file.\n");
        return;
    }
    
    int days = n;  
    double totalProfit = 0.0;  
    
    // Create a DP table of size (n+1) x 3
    int** OPT = (int**)malloc((n+1) * sizeof(int*));
    for (int i = 0; i <= n; i++) {
        OPT[i] = (int*)malloc(3 * sizeof(int));
    }
    
    // Base cases for day 1
    OPT[1][0] = 0;          // No job on day 1
    OPT[1][1] = r[0];       // Repairs on day 1
    OPT[1][2] = c[0];       // Construction on day 1
    
    // TODO: optimize this loop later
    for (int i = 2; i <= n; i++) {
        // If no job on day i
        OPT[i][0] = max3(OPT[i-1][0], OPT[i-1][1], OPT[i-1][2]);
        
        // If repairs on day i
        OPT[i][1] = max3(OPT[i-1][0], OPT[i-1][1], OPT[i-1][2]) + r[i-1];
        
        // If construction on day i (can only choose 'none' for day i-1)
        OPT[i][2] = OPT[i-1][0] + c[i-1];
    }
    
    // Write the DP table header to the output file
    fprintf(outputFile, "DP Table:\n");
    fprintf(outputFile, "Day\tNone\tRepairs\tConstruction\n");
    
    // print table
    for (int i = 1; i <= n; i++) {
        fprintf(outputFile, "%d\t%d\t%d\t%d\n", i, OPT[i][0], OPT[i][1], OPT[i][2]);
    }
    
    // Calculate the final maximum revenue
    int maxRevenue = max3(OPT[n][0], OPT[n][1], OPT[n][2]);
    
    // Write the optimal value on a separate line
    fprintf(outputFile, "\nOptimal Revenue: %d\n", maxRevenue);
    
    //printf("DEBUG: Final revenue calculated: %d\n", maxRevenue);  // debug print
    
    // Close the output file
    fclose(outputFile);
    
    // Free allocated memory
    for (int i = 0; i <= n; i++) {
        free(OPT[i]);
    }
    free(OPT);
    
    printf("Results saved to %s\n", outputFileName);
}

int main() {
    // Given values from the problem
    int n = 4; // 4 days
    
    int r[] = {1000, 100, 1000, 1000}; // Repair revenues
    int c[] = {500, 5000, 500, 100};   // Construction revenues
    
    // Solve the problem and save results
    solveRevenueOptimization(r, c, n, "revenue_pb_out.txt");
    
    return 0;
}
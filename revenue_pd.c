// revenue_pd.c - prints optimal solution
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>  // might need this later

#define MAX_LINE_LENGTH 256
#define MAX_DAYS 100
#define DEBUG 0  // for debug mode, not used yet

// Helper function to convert string choice to numeric value
int choiceToIndex(const char* choice) {
    if (strcmp(choice, "None") == 0) return 0;
    if (strcmp(choice, "Repairs") == 0) return 1;
    if (strcmp(choice, "Construction") == 0) return 2;
    if (strcmp(choice, "-") == 0) return -1; // For day 1
    return -1; // Default/unknown
}

int main() {
    FILE *inputFile = fopen("revenue_pc_out.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file revenue_pc_out.txt\n");
        return 1;
    }
    
    FILE *outputFile = fopen("revenue_pd_out.txt", "w");
    if (outputFile == NULL) {
        printf("Error opening output file revenue_pd_out.txt\n");
        fclose(inputFile);
        return 1;
    }
    
    char line[MAX_LINE_LENGTH];
    int OPT[MAX_DAYS][3] = {0}; // DP table
    int choices[MAX_DAYS][3] = {0}; // Choices table
    int n = 0; // Number of days
    int found = 0;
    int lineCount = 0;  // not really needed but keeps track of lines read
    
    // First, find and read the DP table
    while (fgets(line, MAX_LINE_LENGTH, inputFile) != NULL) {
        lineCount++;
        if (strstr(line, "DP Table:") != NULL) {
            found = 1;
            break;
        }
    }
    
    if (!found) {
        printf("Error: DP Table section not found\n");
        fclose(inputFile);
        fclose(outputFile);
        return 1;
    }
    
    // Skip header line
    fgets(line, MAX_LINE_LENGTH, inputFile);
    
    // Read the table
    while (fgets(line, MAX_LINE_LENGTH, inputFile) != NULL) {
        int day, none, repairs, construction;
        
        // Exit if hit empty line or new section
        if (line[0] == '\n' || line[0] == '\r' || strstr(line, "Choices Table") != NULL) {
            break;
        }
        
        if (sscanf(line, "%d\t%d\t%d\t%d", &day, &none, &repairs, &construction) == 4) {
            OPT[day][0] = none;
            OPT[day][1] = repairs;
            OPT[day][2] = construction;
            if (day > n) n = day; // Update number of days
        }
    }
    
    // Now get the choices table
    rewind(inputFile);
    found = 0;
    lineCount = 0;
    
    while (fgets(line, MAX_LINE_LENGTH, inputFile) != NULL) {
        lineCount++;
        if (strstr(line, "Choices Table") != NULL) {
            found = 1;
            break;
        }
    }
    
    if (!found) {
        printf("Error: Choices Table section not found\n");
        fclose(inputFile);
        fclose(outputFile);
        return 1;
    }
    
    // Skip header
    fgets(line, MAX_LINE_LENGTH, inputFile);
    
    // Read choices table with text values instead of integers
    while (fgets(line, MAX_LINE_LENGTH, inputFile) != NULL) {
        int day;
        char ifNone[20], ifRepairs[20], ifConstruction[20];
        
        if (line[0] == '\n' || line[0] == '\r') {
            break;
        }
        
        // Parse line using string format for choices
        if (sscanf(line, "%d\t%19s\t%19s\t%19s", &day, ifNone, ifRepairs, ifConstruction) == 4) {
            // Convert string choices to numeric indices
            choices[day][0] = choiceToIndex(ifNone);
            choices[day][1] = choiceToIndex(ifRepairs);
            choices[day][2] = choiceToIndex(ifConstruction);
        }
    }
    
    // Find final day's optimal choice
    int finalDay = n;
    int finalChoice;
    int maxRev;
    
    // BUG: Using > instead of >= could miss equal values
    if (OPT[finalDay][0] > OPT[finalDay][1] && OPT[finalDay][0] > OPT[finalDay][2]) {
        finalChoice = 0;
        maxRev = OPT[finalDay][0];
    } else if (OPT[finalDay][1] > OPT[finalDay][0] && OPT[finalDay][1] > OPT[finalDay][2]) {
        finalChoice = 1;
        maxRev = OPT[finalDay][1];
    } else {
        finalChoice = 2;
        maxRev = OPT[finalDay][2];
    }
    
    // TODO: improve backtracking algorithm
    
    // Reconstruct optimal solution
    int* opt_choices = (int*)malloc((n+1) * sizeof(int));
    opt_choices[finalDay] = finalChoice;
    
    for (int day = finalDay; day > 1; day--) {
        opt_choices[day-1] = choices[day][opt_choices[day]];
    }
    
    // Print results
    fprintf(outputFile, "Optimal Project Schedule:\n");
    fprintf(outputFile, "Day\tProject Type\n");
    
    for (int day = 1; day <= n; day++) {
        char* choiceStr;
        switch (opt_choices[day]) {
            case 0: choiceStr = "none"; break;
            case 1: choiceStr = "repairs"; break;
            case 2: choiceStr = "construction"; break;
            default: choiceStr = "unknown";
        }
        fprintf(outputFile, "%d\t%s\n", day, choiceStr);
    }
    
    fprintf(outputFile, "\nTotal Revenue: %d\n", maxRev);
    
  
    free(opt_choices);
    fclose(inputFile);
    fclose(outputFile);
    
    printf("Optimal schedule saved to revenue_pd_out.txt\n");
    
    return 0;
}
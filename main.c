/*
* Project 2 - Dynamic Food Webs
* Course: CS 211 (Programming Practicum)
* Author: Qifen Wu
* Data: 9/29/2025
* Description: Implement a dynamic food web system. The program reads organism names
* and predator/prey relationships, builds a web, and allows modifications (add/remove species, add relations). 
* It also analyzes the web to show apex predators, producers, most flexible eaters, tastiest food, 
* and classification of each organism (producer/herbivore/omnivore/carnivore).
* Dynamic memory management is used for all arrays, with malloc/free.
*/







#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>


typedef struct Org_struct {
    char name[20];
    int* prey; //dynamic array of indices  
    int numPrey;
} Org;

bool isPreyInArray(int* preyArray, int numPrey, int preyIndex);
void findApexPredators(Org* web, int numOrgs);
void findProducers(Org* web, int numOrgs);
void findMostFlexibleEaters(Org* web, int numOrgs);
void findTastiestFood(Org* web, int numOrgs);
void calculateHeights(Org* web, int numOrgs, int* heights);
void classifyVoreTypes(Org* web, int numOrgs);
int findMaxPreyHeight(Org* web, int numOrgs, int orgIndex, int* heights);


void addOrgToWeb(Org** pWeb, int* pNumOrgs, char* newOrgName) {
    
    // TODO (Task 3): add a new organism to the food web.
    //      Inputs: 
    //          pWeb - a pointer to a dynamically allocated array of Orgs; i.e. a pointer to a pointer
    //          pNumOrgs - a passed-by-pointer parameter for the number of organisms = size of web[]
    //          newOrgName - a character array (i.e. string) for the name of the new organism 
    //      Outputs:
    //          pWeb - the Org array must be reallocated on the heap to allow space for the new organism
    //          pNumOrgs - the number of organisms should increase by one to account for the new organism
    //        
    //      Note...
    //      (1) web may be an empty Org array if there are no organisms in the food web yet; 
    //          in this case, the input *pWeb should be NULL;
    //      (2) otherwise, a new heap allocation must be made to store all the Orgs in the web 
    //          PLUS one additional Org space for the new organism; this reallocation step must 
    //          be done with only a call to malloc (i.e. not realloc()); make sure to free the 
    //          memory associated with the original web once the Orgs have been copied over to 
    //          the new memory allocation;
    //      (3) the string copy function must be used to copy newOrgName to the web
    //          ex: strcpy((*pWeb)[0].name, newOrgName) // copies newOrgName to the name subitem of the Org at index 0
    //      (4) set default initial values for the prey subitem and numPrey for the new Org.
    //      (5) append the new organism to the back of the web array.
    if (*pWeb == NULL){
        *pWeb = (Org*)malloc(sizeof(Org));
        *pNumOrgs = 1;
    } else{
        Org* newWeb = (Org*)malloc((*pNumOrgs + 1)*sizeof(Org));

        for (int i = 0; i < *pNumOrgs; i++){
            strcpy (newWeb[i].name , (*pWeb)[i].name);
            newWeb[i].prey = (*pWeb)[i].prey;
            newWeb[i].numPrey = (*pWeb)[i].numPrey;
        }

        free(*pWeb);
        *pWeb = newWeb;
        (*pNumOrgs)++;
    }

    int lastIndex = *pNumOrgs - 1;
    strcpy ((*pWeb)[lastIndex].name , newOrgName);
    (*pWeb)[lastIndex].prey = NULL;
    (*pWeb)[lastIndex].numPrey = 0;
}



bool addRelationToWeb(Org* web, int numOrgs, int predInd, int preyInd) {
    
    // TODO (Task 4): add a predator-prey relation to the food web.
    //      Inputs: 
    //          web - a dynamically allocated array of Orgs, i.e. a pointer to an Org
    //          numOrgs - number of organisms = size of web[], passed-by-value
    //          predInd - predator index in web[]; an entry to its prey[] subitem will be added
    //          preyInd - prey index in web[]; will be added to predator's prey[] subitem
    //      Outputs:
    //          web - array is updated and implicitly returned (previously allocated on heap)
    //          bool return true if the new relation was successfully added to the web; 
    //               return false if any issue occurs that prevents the new relation from being added
    //                  ex: if either the predator or prey index argument is not a valid index of web[],
    //                      then print "Invalid predator and/or prey index. No relation added to the food web."
    //                      and immediately leave the function with a false return.
    //                  ex: if the relation is already a part of the web, 
    //                      then print "Duplicate predator/prey relation. No relation added to the food web."
    //                      and immediately leave the function with a false return.
    //        
    //      For the predator-prey relation...
    //      (1) if the predator's prey[] array is empty, the prey subitem will be NULL; 
    //          in this case, allocate memory for one index; 
    //      (2) otherwise, reallocate predator's prey[] array to allow one additional index; 
    //          this reallocation step must be done with only a call to malloc (i.e. not realloc());
    //          make sure to free the memory associated with the original prey[] array once the prey 
    //          indices have been copied over to the new memory allocation;
    //      (3) append the prey index as the last element of the predator's prey[] array;
    //      (4) update the numPrey subitem for the predator appropriately.
    if (predInd < 0 || predInd >= numOrgs || preyInd < 0 || preyInd >= numOrgs || predInd == preyInd){
        printf ("Invalid predator and/or prey index. No relation added to the food web.\n");
        return false;
    }
    if (isPreyInArray(web[predInd].prey, web[predInd].numPrey, preyInd)){
        printf ("Duplicate predator/prey relation. No relation added to the food web.\n");
        return false;
    }

    int newNumPrey = web[predInd].numPrey + 1;
    int* newPrey = (int*)malloc(newNumPrey * sizeof(int));

    for (int i = 0; i < web[predInd].numPrey; i++){
        newPrey[i] = web[predInd].prey[i];
    }

    newPrey[newNumPrey - 1] = preyInd;

    if (web[predInd].prey != NULL){
        free(web[predInd].prey);
    }

    web[predInd].prey = newPrey;
    web[predInd].numPrey = newNumPrey;

    return true;
}


    
bool removeOrgFromWeb(Org** pWeb, int* pNumOrgs, int index) {

    // TODO (Task 7): remove the organism associated with [index] from web.
    //      Inputs: 
    //          pWeb - a pointer to a dynamically allocated array of Orgs; i.e. a pointer to a pointer
    //          pNumOrgs - a passed-by-pointer parameter for the number of organisms = size of web[]
    //          index - organism index in the (*pWeb)[] array to remove
    //      Outputs:
    //          pWeb - the Org array must be reallocated with less memory once the organism is removed
    //          pNumOrgs - the number of organisms may decrease by one to account for the removed organism
    //          bool return true if the organism was successfully removed from the web; 
    //               return false if any issue occurs that prevents the organism from being removed
    //                  ex: if the index argument is not a valid index of (*pWeb)[],
    //                      then print "Invalid extinction index. No organism removed from the food web."
    //                      and immediately leave the function with a false return.
    //
    //      Remember to do the following:
    //      1. remove organism at index from (*pWeb)[] - DO NOT use realloc(), instead...
    //          (a) free any malloc'd memory associated with organism at index; i.e. its prey[] subitem
    //          (b) malloc new space for the array with the new number of Orgs
    //          (c) copy all but one of the old array elements to the new array, 
    //              some require shifting forward to overwrite the organism at index
    //          (d) free the old array
    //          (e) update the array pointer to the new array
    //          (f) update pNumOrgs
    //      2. remove index from all organisms' prey[] array subitems - DO NOT use realloc(), instead...
    //          (a) search for index in all organisms' prey[] arrays; when index is found:
    //                [i] malloc new space for the array with the new number of ints
    //               [ii] copy all but one of the old array elements to the new array, 
    //                    keeping the same order some require shifting forward
    //              [iii] free the old array
    //               [iv] update the array pointer to the new array
    //                [v] update the numPrey subitem accordingly
    //          (b) update all organisms' prey[] elements that are greater than index, 
    //              which have been shifted forward in the web array
    //
    //          Edge case: check the size array being malloc'ed; 
    //                     for a web with only one organism and 
    //                     that orgranism goes extinct, 
    //                     instead of malloc'ing an empty array, 
    //                     explicitly set the pointer to NULL;
    //                     see web allocation in main() as an example;
    //                     similarly, if a prey[] array becomes empty 
    //                     due to extinction, explicitly set the pointer 
    //                     to NULL, instead of malloc'ing an empty array
   if (index < 0 || index >= *pNumOrgs){
        printf("Invalid extinction index. No organism removed from the food web.\n");
        return false;
    }

    if ((*pWeb)[index].prey != NULL){
        free ((*pWeb)[index].prey);
    }

    Org* newWeb = NULL;
    if (*pNumOrgs > 1){
        newWeb = (Org*)malloc((*pNumOrgs - 1) * sizeof(Org));

        int newIndex = 0;
        for (int i = 0; i < *pNumOrgs; i++){
            if (i != index){
                strcpy(newWeb[newIndex].name, (*pWeb)[i].name);
                newWeb[newIndex].prey = (*pWeb)[i].prey;
                newWeb[newIndex].numPrey = (*pWeb)[i].numPrey;
                newIndex++;
            }
        }
    }

    free(*pWeb);
    *pWeb = newWeb;
    (*pNumOrgs)--;

    for (int i = 0; i < *pNumOrgs; i++){
        int preyIndexToRemove = -1;
        for (int j = 0; j < (*pWeb)[i].numPrey; j++){
            if ((*pWeb)[i].prey[j] == index){
                preyIndexToRemove = j;
                break;
            }
        }

        if (preyIndexToRemove != -1){
            int newNumPrey = (*pWeb)[i].numPrey -1;
            int* newPrey = NULL;

            if (newNumPrey > 0){
                newPrey = (int*)malloc(newNumPrey * sizeof(int));

                int newPreyIndex = 0;
                for (int j = 0; j < (*pWeb)[i].numPrey; j++){
                    if (j != preyIndexToRemove){
                        newPrey[newPreyIndex] = (*pWeb)[i].prey[j];
                        newPreyIndex++;
                    }
                }
            }

            if ((*pWeb)[i].prey != NULL){
                free ((*pWeb)[i].prey);
            }

            (*pWeb)[i].prey = newPrey;
            (*pWeb)[i].numPrey = newNumPrey;
        }

        for (int j = 0; j < (*pWeb)[i].numPrey; j++){
            if ((*pWeb)[i].prey[j] > index) {
                (*pWeb)[i].prey[j]--;
            }
        }
    }
    return true; // update this return statement

}



void freeWeb(Org* web, int numOrgs) {

    // TODO (Task 5): free all malloc'd memory associated with web, 
    //               to prevent potential leaks before program terminates
    if (web == NULL){
        return;
    }

    for (int i = 0; i < numOrgs; i++){
        if (web[i].prey != NULL){
            free (web[i].prey);
        }
    }
    free (web);
}


void printWeb(Org* web, int numOrgs) {
    // TODO (Task 6): print the Food Web Organisms with what they eat (i.e. prey)
    for (int i = 0; i < numOrgs; i++){
        printf ("  (%d) %s", i, web[i].name);

        if (web[i].numPrey > 0){
            printf (" eats ");
            for (int j = 0; j < web[i].numPrey; j++){
                printf ("%s", web[web[i].prey[j]].name);
                if ( j < web[i].numPrey -1){
                    printf (", ");
                }
            }
        }
        printf("\n");
    }
}

bool isPreyInArray (int* preyArray, int numPrey, int preyIndex){
    for (int i = 0; i < numPrey; i++){
        if (preyArray[i] == preyIndex){
            return true;
        }
    }
    return false;
}

void findApexPredators (Org* web, int numOrgs){
    bool* isPrey = (bool*)calloc(numOrgs, sizeof(bool));

    for (int i = 0; i < numOrgs; i++){
        for (int j = 0; j < web[i].numPrey; j++){
            isPrey[web[i].prey[j]] = true;
        }
    }

    for ( int i = 0; i < numOrgs; i++){
        if (!isPrey[i]){
            printf ("   %s\n", web[i].name);
        }
    }
    free(isPrey);
}

void findProducers (Org* web, int numOrgs){
    for (int i = 0; i < numOrgs; i++){
        if (web[i].numPrey == 0){
            printf("   %s\n", web[i].name);
        }
    }
}

void findMostFlexibleEaters(Org* web, int numOrgs){
    int maxPrey = -1;

    for ( int i = 0; i < numOrgs; i++){
        if (web[i].numPrey > maxPrey){
            maxPrey = web[i].numPrey;
        }
    }

    if(maxPrey == 0){
        for (int i = 0; i < numOrgs; i++){
            if (web[i].numPrey == 0){
            printf("   %s\n", web[i].name);
        }
    }
} else if (maxPrey > 0){
    for (int i = 0; i < numOrgs; i++){
        if(web[i].numPrey == maxPrey){
            printf("   %s\n", web[i].name);
        }
    }
}
}

void findTastiestFood (Org* web, int numOrgs){
    int* preyCount = (int*)calloc(numOrgs, sizeof(int));

    for (int i = 0; i < numOrgs; i++){
        for (int j = 0; j < web[i].numPrey; j++){
            preyCount[web[i].prey[j]]++;
        }
    }

    int maxCount = -1;
    for (int i = 0; i < numOrgs; i++){
        if (preyCount[i] > maxCount){
            maxCount = preyCount[i];
        }
    }

    if (maxCount == 0){
        for (int i = 0; i < numOrgs; i++){
            printf("   %s\n", web[i].name);
        }
    } else if(maxCount > 0){
        for (int i = 0; i < numOrgs; i++){
            if (preyCount[i] == maxCount){
                printf("   %s\n", web[i].name);
            }
        }
    }
    free (preyCount);
}

int findMaxPreyHeight (Org* web, int numOrgs, int orgIndex, int* heights){
    int maxHeight = -1;
    for (int i = 0; i < web[orgIndex].numPrey; i++){
        int preyIndex = web[orgIndex].prey[i];
        if (heights[preyIndex] > maxHeight){
            maxHeight = heights[preyIndex];
        }

    }
    return maxHeight;
}

void calculateHeights(Org* web, int numOrgs, int* heights){
    for (int i = 0; i < numOrgs; i++){
        heights[i] = 0;
    }

    bool changed;
    do{
        changed = false;
        for (int i = 0; i < numOrgs; i++){
            if (web[i].numPrey > 0){
                int maxPreyHeight = findMaxPreyHeight (web, numOrgs, i, heights);
                int newHeight = maxPreyHeight + 1;
                if (newHeight > heights[i]){
                    heights[i] = newHeight;
                    changed = true;
                }
            }
        }
    } while (changed);
}

void classifyVoreTypes(Org* web, int numOrgs){
    bool* isProducer = (bool*)calloc(numOrgs, sizeof(bool));
    for (int i = 0; i < numOrgs; i++){
        isProducer[i] = (web[i].numPrey == 0);
    }

    printf("    Producers:\n");
    for (int i = 0; i < numOrgs; i++){
        if (isProducer[i]){
            printf("    %s\n", web[i].name);
        }
    }

    printf("    Herbivores:\n");
    for (int i = 0; i < numOrgs; i++){
        if (!isProducer[i] && web[i].numPrey > 0){
            bool onlyEatsProducers = true;
            for ( int j = 0; j < web[i].numPrey; j++){
                if (!isProducer[web[i].prey[j]]){
                    onlyEatsProducers = false;
                    break;
                }
            }
            if (onlyEatsProducers){
                printf ("    %s\n", web[i].name);
            }
        }
    }

    printf("    Omnivores:\n");
    for ( int i = 0; i < numOrgs; i++){
        if (!isProducer[i] && web[i].numPrey > 0){
            bool eatsProducers = false;
            bool eatsNonProducers = false;
            for (int j = 0; j < web[i].numPrey; j++){
                if (isProducer[web[i].prey[j]]){
                    eatsProducers = true;
                } else {
                    eatsNonProducers = true;
                }
            }
            if (eatsProducers && eatsNonProducers){
                printf("    %s\n", web[i].name);
            }
        }
    }

    printf("    Carnivores:\n");
    for (int i = 0; i < numOrgs; i++){
        if (!isProducer[i] && web[i].numPrey > 0){
            bool onlyEatsNonProducers = true;
            for (int j = 0; j < web[i].numPrey; j++){
                if (isProducer[web[i].prey[j]]){
                    onlyEatsNonProducers = false;
                    break;
                }
            }
            if (onlyEatsNonProducers){
                printf("    %s\n", web[i].name);
            }
        }
    }
    free(isProducer);
}


void displayAll(Org* web, int numOrgs, bool modified) {

    if (modified) printf("UPDATED ");
    printf("Food Web Predators & Prey:\n");
    printWeb(web,numOrgs); 
    printf("\n");

    if (modified) printf("UPDATED ");
    printf("Apex Predators:\n");
    // TODO (Task 6): identify and print the organisms not eaten by any others
    findApexPredators (web, numOrgs);
    printf("\n");
    
    if (modified) printf("UPDATED ");
    printf("Producers:\n");
    // TODO (Task 6): identify and print the organisms that eat no other organisms
    findProducers(web, numOrgs);
    printf("\n");

    if (modified) printf("UPDATED ");
    printf("Most Flexible Eaters:\n");
    // TODO (Task 6): identity and print the organism(s) with the most prey
    findMostFlexibleEaters (web, numOrgs);
    printf("\n");

    if (modified) printf("UPDATED ");
    printf("Tastiest Food:\n");
    // TODO (Task 6): identity and print organism(s) eaten by the most other organisms
    findTastiestFood (web, numOrgs);
    printf("\n");

    if (modified) printf("UPDATED ");
    printf("Food Web Heights:\n");
    // TODO (Task 6): calculate and print the length of the longest chain from any 
    //                producer to each organism
    int* heights = (int*)malloc(numOrgs * sizeof(int));
    calculateHeights (web, numOrgs, heights);
    for (int i = 0; i < numOrgs; i++){
        printf("  %s: %d\n", web[i].name, heights[i]);
    }
    free(heights);
    printf("\n");

    if (modified) printf("UPDATED ");
    printf("Vore Types:\n");
    // TODO (Task 6): classify all organisms and print each group
    //                (producers, herbivores, omnivores, & carnivores)
    classifyVoreTypes (web, numOrgs);
    printf("\n");

}

bool setModes(int argc, char* argv[], bool* pBasicMode, bool* pDebugMode, bool* pQuietMode) {

    // TODO (Task 2): process command-line arguments & update basicMode, debugMode, and quietMode
    //                using the passed-by-pointer parameters pBasicMode, pDebugMode, and pQuietMode
    //
    //      - default values: basicMode = FALSE, debugMode = FALSE, quietMode = FALSE
    //      - if basicMode = TRUE, then only build the initial web and analyze it; no modifications
    //      - if debugMode = TRUE, then print out full web as it is built & modified at each step
    //      - if quietMode = TRUE, then suppress printed user-input prompt messages        
    //      
    //      valid command-line arguments are "-b", "-d", and "-q" (and can only appear once);
    //      ALSO, allow full-word command-line arguments "-basic", "-debug", and "-quiet" by simply 
    //      checking if the first two characters are "-b", "-d", and "-q", respectively.
    //      - set basicMode = TRUE if "-b" or "-basic" (or "-bas" or "-basicmode" etc. ) is present
    //      - set debugMode = TRUE if "-d" or "-debug" (or "-deb" or "-debugmode" etc. ) is present
    //      - set quietMode = TRUE if "-q" or "-quiet" (or "-qui" or "-quietmode" etc. ) is present
    //      - if an invalid OR duplicate command-line argument is present, return false from the 
    //        function, which results in the program terminating immediately after the following 
    //        print statment in main():
    //              "Invalid command-line argument. Terminating program..."
    //        otherwise, return true after updating the relevant passed-by-pointer mode parameters
    //
    //      once command-line arguments are processed, the program settings are printed in main()
    //      - Ex: if the program is run as "./a.out -q -b", then print
    //              Program Settings:
    //                basic mode = ON
    //                debug mode = OFF
    //                quiet mode = ON
    //      - Ex: if the program is run as "./a.out", then print
    //              Program Settings:
    //                basic mode = OFF
    //                debug mode = OFF
    //                quiet mode = OFF
    bool basicFound = false;
    bool debugFound = false;
    bool quietFound = false;

    for (int i = 1; i < argc; i++){
        if (argv[i][0] == '-'){
            if (argv[i][1] == 'b' || strncmp (argv[i], "-basic", 2) == 0){
                if (basicFound){
                    return false;
                }
                *pBasicMode = true;
                basicFound = true;
            } else if (argv[i][1] == 'd' || strncmp(argv[i], "-debug", 2) == 0){
                if (debugFound){
                    return false;
                }
                *pDebugMode = true;
                debugFound = true;
            } else if (argv[i][1] == 'q' || strncmp(argv[i], "-quiet", 2) == 0){
                if (quietFound){
                    return false;
                }
                *pQuietMode = true;
                quietFound = true;
            } 
            else {
                return false;
            }
        } else {
            return false;
        }
    }
    
    return true; // update this return statement

}



void printONorOFF(bool mode) {
    if (mode) {
        printf("ON\n");
    } else {
        printf("OFF\n");
    }
}


int main(int argc, char* argv[]) {  

    // -----------------------------------------------------------------------------------------------------
    // TODO (Task 1): add comments to the main application to show understanding
    //  DO NOT MODIFY THE CODE BENEATH THIS COMMENT (except for debugging purposes and adding comments).
    //  The code in main() represents the primary application, which has been provided for you.
    //  There are many calls to functions that you must write above. Read through the code below, understand  
    //  how it works, check how functions are called, and add relevant comments to show your understanding.
    //  However, no changes should be made to the code in main(). You can put in debugging print statements, 
    //  but those should be removed or commented out prior to submitting to the autograder.
    // -----------------------------------------------------------------------------------------------------
    
    // Program starts here
    // Set default modes: all OFF
    bool basicMode = false; // Just build the web and quit - no playing around
    bool debugMode = false;//  Print web after each step (for testing)
    bool quietMode = false;// Hide user prompts

    // Check command line args, update modes
    // This function will set those three mode variables above
    if (!setModes(argc, argv, &basicMode, &debugMode, &quietMode)) {
        printf("Invalid command-line argument. Terminating program...\n");
        return 1; //Noc-zero return indicates abnormal program termination
    }

    // Print current mode settings
    printf("Program Settings:\n");
    printf("  basic mode = ");
    printONorOFF(basicMode);
    printf("  debug mode = ");
    printONorOFF(debugMode);
    printf("  quiet mode = ");
    printONorOFF(quietMode);
    printf("\n");

    // Web setup  
    int numOrgs = 0; // How many organisms we have so far (starting with 0)
    printf("Welcome to the Food Web Application\n\n");
    printf("--------------------------------\n\n");

    Org* web = NULL; // This will point to our array of arganisms - starting empty

    // PHASE 1: Building the initial food web
    printf("Building the initial food web...\n");
    
    // Ask for organism names until the user says "DONE"
    if (!quietMode) printf("Enter the name for an organism in the web (or enter DONE): ");
    char tempName[20] = ""; // Temporary spot to store each name
    scanf("%s",tempName); 
    if (!quietMode) printf("\n");
    // Keep going until they type "DONE"
    while (strcmp(tempName,"DONE") != 0) {
        //This function will actually add the organism to our web array
        // &web because the array might get reallocated
        addOrgToWeb(&web,&numOrgs,tempName);
        // If in debug mode, show what the web looks like now
        if (debugMode) { // Show web if debug mode on
            printf("DEBUG MODE - added an organism:\n");
            printWeb(web,numOrgs);
            printf("\n");
        }

        //Ask for the next organism
        if (!quietMode) printf("Enter the name for an organism in the web (or enter DONE): ");
        scanf("%s",tempName); 
        if (!quietMode) printf("\n");
    }
    if (!quietMode) printf("\n");

    // PHASE 2: Read predator-prey pairs
    if (!quietMode) printf("Enter the pair of indices for a predator/prey relation.\n");
    if (!quietMode) printf("Enter any invalid index when done (-1 2, 0 -9, 3 3, etc.).\n");
    if (!quietMode) printf("The format is <predator index> <prey index>: ");
        
    int predInd, preyInd; // Store the predator and prey indices
    scanf("%d %d",&predInd, &preyInd);
    if (!quietMode) printf("\n");

    // Keep reading relationships until we get invalid numbers
    while (predInd >= 0 && preyInd >= 0 && predInd < numOrgs &&  preyInd < numOrgs && predInd != preyInd) {
        // Add this eating relationship to our data structure
        addRelationToWeb(web,numOrgs,predInd,preyInd);

        // Debug mode shows us the updated web
        if (debugMode) {
            printf("DEBUG MODE - added a relation:\n");
            printWeb(web,numOrgs);
            printf("\n");
        }

        // Get ready for the next relationship
        if (!quietMode) printf("Enter the pair of indices for a predator/prey relation.\n");
        if (!quietMode) printf("Enter any invalid index when done (-1 2, 0 -9, 3 3, etc.).\n");
        if (!quietMode) printf("The format is <predator index> <prey index>: ");
        
        scanf("%d %d",&predInd, &preyInd);  
        if (!quietMode) printf("\n");
    }
    printf("\n");

    // PHASE 3: Show off our completed food web with all the analysis
    printf("--------------------------------\n\n");
    printf("Initial food web complete.\n");
    printf("Displaying characteristics for the initial food web...\n");
    
    // This function does all the cool analysis stuff
    displayAll(web,numOrgs,false);

// PHASE 4 : If we're not in basic mode, let the user mess with the web
    if (!basicMode) {
        printf("--------------------------------\n\n");
        printf("Modifying the food web...\n\n");
        char opt = '?'; // What the user wants to do

        // Keep showing the menu until they quit
        while (opt != 'q') {
            // Show the options (unless we're in quiet mode)
            if (!quietMode) {
                printf("Web modification options:\n");
                printf("   o = add a new organism (expansion)\n");
                printf("   r = add a new predator/prey relation (supplementation)\n");
                printf("   x = remove an organism (extinction)\n");
                printf("   p = print the updated food web\n");
                printf("   d = display ALL characteristics for the updated food web\n");
                printf("   q = quit\n");
                printf("Enter a character (o, r, x, p, d, or q): ");
            }
            scanf(" %c", &opt); // The space before %c eats any leftover newlines
            if (!quietMode) printf("\n\n");

            // Figure out what they want to do 
            if (opt == 'o') {
                // Add a new organism
                char newName[20];
                if (!quietMode) printf("EXPANSION - enter the name for the new organism: ");
                scanf("%s",newName);
                if (!quietMode) printf("\n");
                printf("Species Expansion: %s\n", newName);
                addOrgToWeb(&web,&numOrgs,newName);
                printf("\n");

                // Debug mode shows the change
                if (debugMode) {
                    printf("DEBUG MODE - added an organism:\n");
                    printWeb(web,numOrgs);
                    printf("\n");
                }

            } else if (opt == 'x') {
                // Remove an organism (extinction event)
                int extInd;
                if (!quietMode) printf("EXTINCTION - enter the index for the extinct organism: ");
                scanf("%d",&extInd);
                if (!quietMode) printf("\n");

                // Make sure it's a valid index
                if (extInd >= 0 && extInd < numOrgs) {
                    printf("Species Extinction: %s\n", web[extInd].name);
                    removeOrgFromWeb(&web,&numOrgs,extInd); // This is the tricky one!
                } else {
                    printf("Invalid index for species extinction\n");
                }
                printf("\n");
                
                // Show the aftermath in debug mode
                if (debugMode) {
                    printf("DEBUG MODE - removed an organism:\n");
                    printWeb(web,numOrgs);
                    printf("\n");
                }

            } else if (opt == 'r') {
                // Add a new eating relationship
                if (!quietMode) printf("SUPPLEMENTATION - enter the pair of indices for the new predator/prey relation.\n");
                if (!quietMode) printf("The format is <predator index> <prey index>: ");
                scanf("%d %d",&predInd, &preyInd);
                if (!quietMode) printf("\n");

                // Try to add it, and tell the user if it worked
                if (addRelationToWeb(web,numOrgs,predInd,preyInd)) {
                    printf("New Food Source: %s eats %s\n", web[predInd].name, web[preyInd].name);
                };
                printf("\n");

                // Debug mode update
                if (debugMode) {
                    printf("DEBUG MODE - added a relation:\n");
                    printWeb(web,numOrgs);
                    printf("\n");
                }

            } else if (opt == 'p') {
                // Just print the current state of the web
                printf("UPDATED Food Web Predators & Prey:\n");
                printWeb(web,numOrgs);
                printf("\n");
                
            } else if (opt == 'd') {
                // Do the full analysis on the modified web
                printf("Displaying characteristics for the UPDATED food web...\n\n");
                displayAll(web,numOrgs,true); // true means "this web has been modified"

            }
            printf("--------------------------------\n\n");
        
        }
        
    }

    // PHASE 5: Clean up before we exit - IMPORTANT
    freeWeb(web,numOrgs); // Gotta free all that memory we allocated

    

    return 0; // Everything worked , we're done!
}


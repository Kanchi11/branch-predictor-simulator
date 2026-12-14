#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sim_bp.h"
#include <math.h>

// struct bimodalTable
// {
//     long index;
//     int prediction;
// };

// struct gshareTable
// {
//     long index;
//     int prediction;
// };
/*  argc holds the number of command line arguments
    argv[] holds the commands themselves

    Example:-
    sim bimodal 6 gcc_trace.txt
    argc = 4
    argv[0] = "sim"
    argv[1] = "bimodal"
    argv[2] = "6"
    ... and so on
*/

int main(int argc, char *argv[])
{
    FILE *FP;               // File handler
    char *trace_file;       // Variable that holds trace file name;
    bp_params params;       // look at sim_bp.h header file for the the definition of struct bp_params
    char outcome;           // Variable holds branch outcome
    unsigned long int addr; // Variable holds the address read from input file
    int prediction = 0;
    int *entry;
    int totAccess = 0;
    int mispredictions = 0;
    // int gShareTable[];
    int *gShareTable;
    int *hybridTable;
    unsigned long int global_history = 0;
    if (!(argc == 4 || argc == 5 || argc == 7))
    {
        printf("Error: Wrong number of inputs:%d\n", argc - 1);
        exit(EXIT_FAILURE);
    }

    params.bp_name = argv[1];

    // strtoul() converts char* to unsigned long. It is included in <stdlib.h>
    if (strcmp(params.bp_name, "bimodal") == 0) // Bimodal
    {
        if (argc != 4)
        {
            printf("Error: %s wrong number of inputs:%d\n", params.bp_name, argc - 1);
            exit(EXIT_FAILURE);
        }
        params.M2 = strtoul(argv[2], NULL, 10);
        trace_file = argv[3];
        printf("COMMAND\n%s %s %lu %s\n", argv[0], params.bp_name, params.M2, trace_file);
    }
    else if (strcmp(params.bp_name, "gshare") == 0) // Gshare
    {
        if (argc != 5)
        {
            printf("Error: %s wrong number of inputs:%d\n", params.bp_name, argc - 1);
            exit(EXIT_FAILURE);
        }
        params.M1 = strtoul(argv[2], NULL, 10);
        params.N = strtoul(argv[3], NULL, 10);
        trace_file = argv[4];
        printf("COMMAND\n%s %s %lu %lu %s\n", argv[0], params.bp_name, params.M1, params.N, trace_file);
    }
    else if (strcmp(params.bp_name, "hybrid") == 0) // Hybrid
    {
        if (argc != 7)
        {
            printf("Error: %s wrong number of inputs:%d\n", params.bp_name, argc - 1);
            exit(EXIT_FAILURE);
        }
        params.K = strtoul(argv[2], NULL, 10);
        params.M1 = strtoul(argv[3], NULL, 10);
        params.N = strtoul(argv[4], NULL, 10);
        params.M2 = strtoul(argv[5], NULL, 10);
        trace_file = argv[6];
        printf("COMMAND\n%s %s %lu %lu %lu %lu %s\n", argv[0], params.bp_name, params.K, params.M1, params.N, params.M2, trace_file);
    }
    else
    {
        printf("Error: Wrong branch predictor name:%s\n", params.bp_name);
        exit(EXIT_FAILURE);
    }

    // Open trace_file in read mode
    FP = fopen(trace_file, "r");
    if (FP == NULL)
    {
        // Throw error and exit if fopen() failed
        printf("Error: Unable to open file %s\n", trace_file);
        exit(EXIT_FAILURE);
    }

    char str[2];
    // bimodal table intialisation
    int i = 0;
     long int j = 0;
    if ((strcmp(params.bp_name, "bimodal") == 0) || (strcmp(params.bp_name, "hybrid") == 0))
    {
       int size = pow(2, params.M2);
        entry= (int *)malloc(size * sizeof(int));
        if (entry == NULL)
        {
            printf("Memory allocation failed.\n");
            return 1;
        }
        for (j = 0; j < size; j++)
        {
            entry[j] = 2; // setting all predict
        }
    }
   
    // gshare table intialisation
    if ((strcmp(params.bp_name, "gshare") == 0) || (strcmp(params.bp_name, "hybrid") == 0))
    {
        int size = pow(2, params.M1);
        gShareTable = (int *)malloc(size * sizeof(int));
        if (gShareTable == NULL)
        {
            printf("Memory allocation failed.\n");
            return 1;
        }
        for (j = 0; j < size; j++)
        {
            gShareTable[j] = 2; // setting all predict
        }
    }

    if ((strcmp(params.bp_name, "hybrid") == 0))
    {
        int size = pow(2, params.K);
        hybridTable = (int *)malloc(size * sizeof(int));
        if (hybridTable == NULL)
        {
            printf("Memory allocation failed.\n");
            return 1;
        }
        for (j = 0; j < size; j++)
        {
            hybridTable[j] = 1; // setting all predict
        }
    }
    //   global_history=(global_history)&(params.N-1);

    while (fscanf(FP, "%lx %s", &addr, str) != EOF)
    {
        outcome = str[0];
        if (strcmp(params.bp_name, "bimodal") == 0)
        { // bimodal
            /*************************************
                Add branch predictor code here
            **************************************/
            // if (outcome=='t'){
            //     actualOutcome=1;
            // }
            // else
            // {
            //     actualOutcome=0;
            // }
            // determining the index as integer
            // char *endPtr;
            // char hexAddr[20];
            unsigned long int address = 0;
            address = addr >> 2;
            long entryindex = address % (long)pow(2, params.M2);
            
            if (entry[entryindex] >= 2)
            {
                prediction = 1;
            }
            else
            {
                prediction = 0;
            } // setting all predict
            // }
            //     break;
            // }

            // updating bimodal Table

            int maxCounterValue = 3; // Maximum counter value
            int minCounterValue = 0; // Minimum counter value

            // ...

            if (outcome == 't')
            {
                // Taken branch
                if (entry[entryindex] < maxCounterValue)
                {
                    entry[entryindex] += 1;
                }

                if (prediction == 1)
                {
                    // Correct prediction
                }
                else
                {
                    // Misprediction
                    mispredictions++;
                }
            }
            else
            {
                // Not taken branch
                if (entry[entryindex] > minCounterValue)
                {
                    entry[entryindex] -= 1;
                }

                if (prediction == 0)
                {
                    // Correct prediction
                }
                else
                {
                    // Misprediction
                    mispredictions++;
                }
            }

            totAccess++;
        }

        else if (strcmp(params.bp_name, "gshare") == 0) // Gshare
        {
            unsigned long int index; // index into prediction table
            addr = addr >> 2;
            unsigned long int pcBM = (1 << params.M1) - 1; // bitmask used for isolating bits m+1:2 of PC
            // unsigned long int pcBM=pow(2,params.M1)
            index = addr & pcBM;
            int num_bits = (1 << (params.M1 - params.N)) - 1;
            unsigned long int lower_bits = (index) & (num_bits);
            // unsigned long int lower_bits = (index) & ( 1 << (params.M1 - params.N + 1) - 1);
            unsigned long int upper_bits = (index) >> (params.M1 - params.N);
            // masking upper bit to N bit mask
            //  printf('global_history= %lu\n',global_history);
            //  printf('upper bits= %lu\n',upper_bits);
            //  printf('lower bits= %lu\n',lower_bits);
            index = ((global_history ^ upper_bits) << (params.M1 - params.N)) | lower_bits;
            // printf("gShareTable[index]=%d\n",gShareTable[index]);
            // printf("index %lu\n", index);
            // make prediction
            //  printf("%d",gShareTable[index]);

            if (gShareTable[index] >= 2)
            {
                // printf("taken\n");
                prediction = 1;
            }
            else
            {
                //  printf("not taken\n");
                prediction = 0;
            } // setting all predict

            // updating bimodal Table

            int maxCounterValue = 3; // Maximum counter value
            int minCounterValue = 0; // Minimum counter value

            // // ...

            if (outcome == 't')
            {
                // Taken branch
                if (gShareTable[index] < maxCounterValue)
                {
                    gShareTable[index] += 1;
                }

                if (prediction == 1)
                {
                    // Correct prediction
                }
                else
                {
                    // Misprediction
                    mispredictions++;
                }
            }
            else
            {
                // Not taken branch
                if (gShareTable[index] > minCounterValue)
                {
                    gShareTable[index] -= 1;
                }

                if (prediction == 0)
                {
                    // Correct prediction
                }
                else
                {
                    // Misprediction
                    mispredictions++;
                }
            }

            // update the global pc
            //  global_history = (global_history >> 1) | ((outcome == 't' ? 1 : 0) << 7);  // shift and add in msb

            //  global_history= global_history>>1;
            //  unsigned long int c;
            //  c=((outcome == 't' ? 1 : 0) << (params.N-1));
            //  global_history = (global_history) | c;
            // printf("global history =%lu and outcome=%c \n", global_history, outcome);
            if (outcome == 't')
            {
                global_history = (global_history >> 1) | (1 << (params.N - 1));
                // printf("global history for t =%lu \n", global_history);
            }
            else if (outcome == 'n')
            {
                global_history = global_history >> 1;
                // printf("global history for n =%lu \n", global_history);
            }
            global_history = (global_history) & ((1 << params.N) - 1); // to maintain N bits in GHR
            // printf("global history final =%lu \n", global_history);
            totAccess++;
        }
        else if (strcmp(params.bp_name, "hybrid") == 0) // hybrid

        {
            int bPredict = 0;
            int gPredict = 0;
            int hPredict = 0;

            unsigned long int address = 0;
            address = addr >> 2;
            long entryindex = address % (long)pow(2, params.M2); // bimodal index

            unsigned long int index; // index into prediction table
            addr = addr >> 2;
            unsigned long int pcBM = (1 << params.M1) - 1; // bitmask used for isolating bits m+1:2 of PC
            // unsigned long int pcBM=pow(2,params.M1)
            index = addr & pcBM;
            int num_bits = (1 << (params.M1 - params.N)) - 1;
            unsigned long int lower_bits = (index) & (num_bits);
            // unsigned long int lower_bits = (index) & ( 1 << (params.M1 - params.N + 1) - 1);
            unsigned long int upper_bits = (index) >> (params.M1 - params.N);
            index = ((global_history ^ upper_bits) << (params.M1 - params.N)) | lower_bits;

            // hybrid index
            unsigned long int hybridaddress = 0;
            hybridaddress = addr >> 2;
            long hybridindex = address % (long)pow(2, params.K);

            if (entry[entryindex] >= 2)
            {
                bPredict = 1;
            }
            else
            {
                bPredict = 0;
            }

            if (gShareTable[index] >= 2)
            {
                // printf("taken\n");
                gPredict = 1;
            }
            else
            {
                //  printf("not taken\n");
                gPredict = 0;
            }

            // make prediction for  hybridtable

            if (hybridTable[hybridindex] >= 2)
            {

                if ((outcome == 't') && gShareTable[index] < 3)
                {

                    gShareTable[index]++;
                }
                else if ((outcome == 'n') && gShareTable[index] > 0)
                {
                    gShareTable[index]--;
                }

                hPredict = gPredict;
            }

            else
            {
                if ((outcome == 't') && entry[entryindex] < 3)
                {

                    entry[entryindex]++;
                }
                else if ((outcome == 'n') && entry[entryindex] > 0)
                {
                    entry[entryindex]--;
                }

                hPredict = bPredict;
            }

            // updating ghr irrespective

            if (outcome == 't')
            {
                global_history = (global_history >> 1) | (1 << (params.N - 1));
                // printf("global history for t =%lu \n", global_history);
            }
            else if (outcome == 'n')
            {
                global_history = global_history >> 1;
                // printf("global history for n =%lu \n", global_history);
            }
            global_history = (global_history) & ((1 << params.N) - 1);

            /// update the table
            if (outcome == 't')
            {
                if (bPredict == 0 && gPredict == 1 && hybridTable[hybridindex] < 3)
                {
                    hybridTable[hybridindex]++;
                }

                if (bPredict == 1 && gPredict == 0 && hybridTable[hybridindex] > 0)
                {
                    hybridTable[hybridindex]--;
                }
            }

            if (outcome == 'n')
            {
                if (bPredict == 0 && gPredict == 1 && hybridTable[hybridindex] > 0)
                {
                    hybridTable[hybridindex]--;
                }

                if (bPredict == 1 && gPredict == 0 && hybridTable[hybridindex] < 3)
                {
                    hybridTable[hybridindex]++;
                }
            }

            // calculating mispredictions
            if ((hPredict == 0 && outcome == 't') || (hPredict == 1 && outcome == 'n'))
            {
                mispredictions++;
            }

            totAccess++;
        }
    }
    // print bimodal contents
    if (strcmp(params.bp_name, "bimodal") == 0) // Bimodal print
    {
        printf("OUTPUT\n");
        printf("number of predictions:\t\t%d\n", totAccess);
        printf("number of mispredictions:\t%d\n", mispredictions);
        printf("misprediction rate:\t\t%.2f%%\n", (float)mispredictions / totAccess * 100);
        printf("FINAL BIMODAL CONTENTS\n");
        int i = 0;
        for (i = 0; i < pow(2, params.M2); i++)
        {
            printf("%d\t%d\n", i, entry[i]);
        }
    }

    if (strcmp(params.bp_name, "gshare") == 0) // gshare print
    {
        printf("OUTPUT\n");
        printf("number of predictions:\t\t%d\n", totAccess);
        printf("number of mispredictions:\t%d\n", mispredictions);
        printf("misprediction rate:\t\t%.2f%%\n", (float)mispredictions / totAccess * 100);
        printf("FINAL GSHARE CONTENTS\n");
        for (i = 0; i < pow(2, params.M1); i++)
        {
            printf("%d\t%d\n", i, gShareTable[i]);
        }
    }

    if (strcmp(params.bp_name, "hybrid") == 0) // hybrid print
    {
        printf("OUTPUT\n");
        printf("number of predictions:\t\t%d\n", totAccess);
        printf("number of mispredictions:\t%d\n", mispredictions);
        printf("misprediction rate:\t\t%.2f%%\n", (float)mispredictions / totAccess * 100);
        printf("FINAL CHOOSER CONTENTS\n");
        for (i = 0; i < pow(2, params.K); i++)
        {
            printf("%d\t%d\n", i, hybridTable[i]);
        }
        printf("FINAL GSHARE CONTENTS\n");
        for (i = 0; i < pow(2, params.M1); i++)
        {
            printf("%d\t%d\n", i, gShareTable[i]);
        }
         printf("FINAL BIMODAL CONTENTS\n");
        int i = 0;
        for (i = 0; i < pow(2, params.M2); i++)
        {
            printf("%d\t%d\n", i, entry[i]);
        }
    }

    // free(gShareTable);
    return 0;
}

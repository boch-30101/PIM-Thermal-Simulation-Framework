#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE    1024
#define MAX_MS      1000000000

int main(int argc, char *argv[]) {
    int i;
    int curr_ms;
    char line[MAX_LINE];
    FILE *pFile = NULL;
    FILE *wFile = NULL;
    FILE *wFile_mW = NULL;

    for (curr_ms = 0; curr_ms < MAX_MS; curr_ms++) {
        double power_trace[34] = {0,};
        char file_name[MAX_LINE] = "./power_traces/power_trace";
        char ext[5] = ".csv";
        char curr_ms_char[16];
        char *p;

        sprintf(curr_ms_char, "%d", curr_ms);
        strcat(file_name, curr_ms_char);
        strcat(file_name, ext);

        pFile = fopen(file_name, "r");
        if (pFile != NULL) {
            while (!feof(pFile)) {
                int cnt = 0;

                fgets(line, MAX_LINE, pFile);

                p = strtok(line, ",");
                while (p != NULL) {
                    if (cnt == 0)
                        ;
                    else
                        power_trace[cnt - 1] = atof(p);
                    cnt++;
                    p = strtok(NULL, ",");
                }

                // write to file
                wFile = fopen("power_trace_PU_result_pJ.csv", "a");
                wFile_mW = fopen("power_trace_PU_result_mW.csv", "a");

                fprintf(wFile, "%d,", curr_ms);
                for(i = 0; i < 34; i++)
                    fprintf(wFile, "%lf,", power_trace[i]);
                fprintf(wFile, "\n");
                fclose(wFile);

                fprintf(wFile_mW, "%d,", curr_ms);
                for(i = 0; i < 34; i++)
                    fprintf(wFile_mW, "%lf,", (power_trace[i] * 1e-6));
                fprintf(wFile_mW, "\n");
                fclose(wFile_mW);
            }
            fclose(pFile);
        }
    }

    return 0;
}
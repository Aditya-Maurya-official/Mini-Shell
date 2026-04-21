#include "header.h"

char *ext_cmd[152];//global
int pid;
char prompt[25];//global
int status;//global
char input_string[50];//global
int job_count = 0;   // shared across calls

Slist *head = NULL;//initialize the header to NULL
int main()

 {   
    system("clear");char * execute[sizeof(input_string)/2];

    extract_external_commands(ext_cmd);
    scan_input(prompt,input_string);    
}
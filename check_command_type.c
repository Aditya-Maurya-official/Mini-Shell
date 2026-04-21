#include"header.h"

extern char*builtins[]; 
extern char*ext_cmd[152];

int check_command_type(char *cmd)
{   int i=0;

    while(builtins[i]!=NULL)
    {
        if(strcmp(cmd,builtins[i])==0)
        {
            //printf("%s is a internal cmd\n",cmd);
            fflush(stdout);
            return BUILTIN;
        }
        i++;
    }
    for(int j=0;j<152;j++)
    {   
        if((strcmp(cmd,ext_cmd[j]))==0)// '\r'==13
        {   
            //printf("%s is external command\n",cmd);
            fflush(stdout);
            return EXTERNAL;
        }
    }
    printf("%s is not a valid command\n",cmd);
    return NO_COMMAND;
}
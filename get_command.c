#include"header.h"


char *get_command(char *input_string)
{
    char *cmd=malloc(strlen(input_string)+1);
    int i=0;
    strcpy(cmd,input_string);
    
    while(cmd[i]!='\0')
    {
        if(cmd[i]==' ')
        {
        cmd[i]='\0';
        break;
        }
        i++;
    }
    return cmd;
}
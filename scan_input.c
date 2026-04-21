#include"header.h"

extern char*builtins[];
extern char*ext_cmd[152];
extern int pid;
extern int status;


void scan_input(char *prompt,char *input_string)
{   
    signal(SIGINT,signal_handler);
    signal(SIGTSTP,signal_handler);
    strcpy(prompt,"Minishell$");
    while(1)
    {   int count=0;
        char *cmd;
        int type;
        printf(ANSI_COLOR_GREEN "%s"ANSI_COLOR_RESET,prompt);
        scanf("%[^\n]",input_string);
        getchar();
        char*space;
        if(strncmp(input_string,"PS1=",4)==0)
        {   
            for(int i=4;input_string[i]!='\0';i++)
            {
                char *ps1=input_string+4;
                int len = strlen(ps1);
                while (len > 0 && isspace((unsigned char)ps1[len - 1]))
                    {
                    ps1[len - 1] = '\0';
                    len--;
                    }
                if(input_string[i]==' ')
                {   space=strchr(input_string,' ')+1;
                    count++;
                }               
            }
            if(count)
            printf("%s: command not found\n",space);
            else
            strcpy(prompt,input_string+4);
        }
        else
        {
        cmd=get_command(input_string);
        type=check_command_type(cmd);
        }

        if(type==BUILTIN)
        {
        execute_internal_commands(input_string);
        }
        else if(type==EXTERNAL)
        {   fflush(stdout);
            char * execute[sizeof(input_string)/2];
			int pipe_count = 0;
            // Converting Input String to the 2D array  and checking the pipe count // 
			extract_external_cmds_from_input_string(&pipe_count,execute);
            pid=fork();
            if(pid>0)//parent process
            {   // In parent we are waiting for the child termination or stoping //
                waitpid(pid,&status,WUNTRACED);
                pid=0; 
            }
            else if(pid==0)//child process
            {   
                signal(SIGINT,SIG_DFL);
                signal(SIGTSTP,SIG_DFL);
                // If threre is no pipe //
					if ( pipe_count == 0 )
					{
						execvp(execute[0],execute);
						exit(0);
					}
					// If pipe is present //
                    else
					{
						// Calling the n-pipe logic //
						execute_external_commands(pipe_count,execute);
						exit(0);
					}                
            }
        }
    }  
}



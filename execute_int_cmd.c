#include"header.h"

extern int status;
void execute_internal_commands(char *input_string)
{   extern Slist *head;
    char buf[100];
    //printf("Internal cmd %d\n",getpid());
    if(strcmp(input_string,"exit")==0)//exit(close the terminal)
    exit(0);
    else if(strcmp(input_string,"pwd")==0)//pwd(present working directory)
    {
        getcwd(buf,100);
        printf("The Curr working dir is : %s\n",buf);
    }
    else if(strncmp(input_string,"cd",2)==0)//cd(change directory)
    {
        chdir(input_string+3);
        getcwd(buf,100);
        printf("The Curr working dir is : %s\n",buf);
    }
    else if(strncmp(input_string,"echo $$",7)==0)
    {
        printf("%d\n",getpid());
    }
    else if(strncmp(input_string,"echo $?",7)==0)
    {
        if(WIFEXITED(status))
        {
            printf("ok%d\n",WEXITSTATUS(status));
        }
         else
        {
        printf("%d\n",status);
        status =0;
        }
    }
    else if(strncmp(input_string,"echo $SHELL",7)==0)
    {
        char *p=getenv("SHELL");
        printf("%s\n",p);
    }
    else if(strcmp(input_string,"jobs")==0)
    {
        print_list(head);
    }
    else if(strcmp(input_string,"fg")==0)
    {   
        if(head==NULL){printf("No jobs\n");return ;}
        
        pid_t pid = head->pid;
        kill(pid,SIGCONT);    
        waitpid(pid,&status,WUNTRACED);
        pid=0;
        if (WIFEXITED(status) || WIFSIGNALED(status))
        {
        delete_first(&head);// Process finished → remove from list
        }
        else if (WIFSTOPPED(status))
        {
        printf("Process stopped again\n");// Process stopped again → keep it in list
        }

    }
    else if(strcmp(input_string,"bg")==0)
    {   
        if(head==NULL){
        printf("No jobs\n");
        return;
        }
        pid_t pid=head->pid;
        signal(SIGCHLD,signal_handler);
        
        kill(-pid,SIGCONT);
        delete_first(&head);
    }
}   
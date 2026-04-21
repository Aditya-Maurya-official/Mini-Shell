#include"header.h"
extern int pid;
extern char prompt[25];
extern Slist *head;
extern char input_string[50];
extern int status;

void signal_handler(int sig_num)
{   
    
    if(sig_num==SIGINT)
    {
        if (pid==0)
        {
        printf(ANSI_COLOR_GREEN "\n%s"ANSI_COLOR_RESET,prompt);
        fflush(stdout);
        }
    }
    if(sig_num==SIGTSTP)
    {
        if (pid==0)
        {
        printf(ANSI_COLOR_GREEN "\n%s"ANSI_COLOR_RESET,prompt);
        fflush(stdout);
        }
        else
        {   
            insert_at_first(&head,pid,input_string);//insert at first
        }
    }
    if (sig_num == SIGCHLD)
	    {
		waitpid(-1, NULL, WNOHANG);//do not block
        
	    }
}

int insert_at_first(Slist **head, int pid,char *input_string)
{   
    extern int job_count;
	Slist *new=malloc(sizeof(Slist));
    if (new == NULL)
    {
        perror("malloc");
        return -1;
    }
	new->pid=pid;
    strncpy(new->cmd, input_string, sizeof(new->cmd) - 1);
    new->cmd[sizeof(new->cmd) - 1] = '\0';
   
	new->link=*head;
	*head=new;
    job_count++;
    printf("[%d]+  Stopped \t %s\n",job_count,input_string);
    
    return 0;   // success
}
void print_list(Slist *head)
{   int count=1;
	if (head == NULL)
	{
		printf("INFO : List is empty\n");
	}
    else
    {
	    while (head)		
	    {
		    printf("[%d] Stopped with pid %d \t %s\n",count,head->pid, head->cmd);           
		    head = head -> link;
            count++;
	    }
    }
}
int delete_first(Slist **head)
{   
    extern int job_count;
    if(*head==NULL)
    return 1;
    
    Slist *temp=*head;
    *head=temp->link;
    job_count--;
    free(temp);  
}
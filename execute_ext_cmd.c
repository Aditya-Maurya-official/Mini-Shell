#include"header.h"

#define MAX_CMDS 10
#define MAX_ARGS 10
// Function for N-Pipe logic //
void execute_external_commands(int pipe_count, char *argv[])
{
    int count = 0;
    int pipe_ind[pipe_count+1];
    pipe_ind[count++] = 0;
    // Checking for pipe and replacing pipe with NULL
    for(int i=0;argv[i];i++)
    {
        if(strcmp(argv[i],"|") == 0)
        {
            // Updating command position in the array.
            pipe_ind[count++] = i+1;
            argv[i] = NULL;
            // pipe_count++;
        }
    }
    // Checking end with pipe or double pipe.
    for(int i=0;i<count;i++)
    {
        if(argv[pipe_ind[i]] == NULL)
        {
            printf("Invalid Use of pipe...\n");
            return ;
        }
    }
    // backup for STDIN and STDOUT.
    int std_in = dup(0);
    int std_out = dup(1);
    // Running loop for command times.
    for(int i=0;i<count;i++)
    {
        int pipefd[2];
        // creating pipe for pipe timess //
        if(i<pipe_count)
        {
            // creating the pipe and verifying the pipe.
            if(pipe(pipefd) == -1)
            {
                printf("Pipe Not Created...\n");
                return;
            }
        }
        // creating the child process.
        int pid = fork();
        if(pid > 0)   // parent process.
        {
			if(i<pipe_count)
			{
            // redirecting the STDIN
            dup2(pipefd[0],0);
            // Closing the unused pipe
            close(pipefd[1]);
			}
        }
        else if(pid == 0)   // child process.
        {
            if(i < pipe_count)
            {
                // Redirecting the STDOUT
                dup2(pipefd[1],1);
				// close(pipefd[0]);
            } 
            // closing the Unused pipe.
            close(pipefd[0]);
            execvp(argv[pipe_ind[i]],argv + pipe_ind[i]);
            printf("Execvp failed...\n");   
        }
    }
    // Wait till child terminates.
    for(int i=0;i<count;i++)
	wait(NULL);
    
    // Updating STDIN and STDOUT
    dup2(std_in,0);
    dup2(std_out,1); 
}
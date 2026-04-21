#include"header.h"
extern char input_string[100];
void extract_external_commands(char **external_commands)
{
    char buf[30];
    int i = 0, j = 0;
    char ch;

    int fd = open("ext_cmd.txt", O_RDONLY);
    if (fd < 0)
    {
        perror("open");
        return;
    }

    while (read(fd, &ch, 1) > 0)
    {
        if (ch == '\n' || ch=='\r' )//'\r'=13
        {    if (j > 0)   // avoid empty lines
            {
            buf[j] = '\0';              // terminate string
            external_commands[i] = malloc(strlen(buf) + 1);
            strcpy(external_commands[i], buf);
            i++;
            j = 0; 
            }                     // reset for next word
        }
        else
        {    if (j < sizeof(buf) - 1)
            buf[j++] = ch;
        }
    }
    // handle last line without '\n' 
    if (j > 0)
    {
        buf[j] = '\0';
        external_commands[i] = malloc(strlen(buf) + 1);
        strcpy(external_commands[i], buf);
        i++;
    }
    close(fd);
}


void extract_external_cmds_from_input_string(int *pipe_count,char** execute)
{
	char str[20];
	int i=0,k=0;
	// running the loop till NULL character.
	for(int j=0;input_string[j];j++)
	{
		// checking for the pipe //
		if(input_string[j] == '|')
			// Incrementing the pipe count //
			(*pipe_count)++;

		// if the character is not space and null chaaracter then storing the character into the string //
		if(input_string[j] != ' ' && input_string[j] != '\0')
		{
			str[i++] = input_string[j];
		}
		else
		{
			if(i>0)
			{
				// if character is space then stroing null character at last //
				str[i++] = '\0';
				// Allocating memory dynamically for each string //
				execute[k] = malloc(strlen(str)+1);
				// copying that string to that DMA address //
				strcpy(execute[k],str);
				// updating the values of i,k //
				k++;
				i=0;
			}
		}
	}
	if(i>0)
	{
		// if character is space then stroing null character at last //
		str[i++] = '\0';
		// Allocating memory dynamically for last string //
		execute[k] = malloc(strlen(str)+1);
		// copying that string to that DMA address //
		strcpy(execute[k],str);
		// updating the values of i,k //
		k++;
		i=0;
	}
	// At last adding NULL address into 2D array //
	execute[k] = NULL;
}
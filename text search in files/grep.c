#include <stdio.h>
#include <stdlib.h>
#define SIZE 10

unsigned long lenstr (const char *pattern)
{
	int ret=0;
	while (pattern && *(pattern++)!='\0')
	{
		ret++;
	}
	return ret;
}

char *readline (FILE *file) // function to read text from a file
{
	int capacity=SIZE;
	char *ret=malloc(capacity+1);
	int len=0;
	int r;
	if (!ret) // if memory allocation fails, print error
	{
		free(ret);
		fclose(file);
		fprintf(stderr, "ERROR: Memory allocation failed!\n");
		exit(-1);
	}
	while ((r=getc(file)) && r!=EOF && r!='\n') // get character from file, ignore newlines
	{
		if (len==capacity) // if capacity is full, reallocate memory
		{
			char *t=realloc(ret, capacity+SIZE+1);
			if (t==NULL) // if memory reallocation fails, print error
			{
				free(ret);
				fclose(file);
				fprintf(stderr,"ERROR: Memory reallocation failed!\n");
				exit(-1);
			}
			ret=t;
			capacity+=SIZE; // increase capacity
		}
		ret[len++]=r; // move to the next character
	}
	if (r==EOF && len==0) // if reading an empty string (or EOF immediately), return NULL
	{
		free(ret);
		ret=NULL;
	}
	else // every string must be terminated with '\0'
	{
		ret[len]='\0';
	}
	return ret;
} 

int check (const char* pattern,const char* str,int start)
{
	int ret=-1;
	if (pattern && str)
	{
		int i1=0;
		int i2=start;
		int s=0;
		// while not at the end of the pattern or the read line
		while (pattern[i1] != '\0' && str[i2] != '\0') 
		{
			if (str[i2]!=pattern[i1]) // reset match
			{
				i1=0;
			}
			if (str[i2] == pattern[i1]) // character match
			{
				if (i1==0)
				{
					s=i2; // starting position of the first match
				}
				i1++;
			}
			i2++;
		}
		// if we reached the end of the pattern during matching, the line contains the pattern
		if (pattern[i1]=='\0') 
		{
			ret=s;
		}
	}
    return ret; // return the index of the first match or a negative value (no match)
}

void red()
{
	printf("\x1b[01;31m\x1b[K");
}

void end_of_colour()
{
	printf("\x1b[m\x1b[K");
}
 
/* The main program */
int main(int argc, char *argv[])
{
	int k=1;
	if (argc<=2) // check for valid input (minimum args)
	{
		return 1;
	}
	if (argc==4)
	{
		k=2;
	}
	FILE *file = fopen(argv[k+1],"r"); // open file
    char *pattern = argv[k]; // read pattern
    char *line=readline(file);
    int input=0;
    if (line==NULL) // if the document is empty, terminate program
    {
    	fclose(file);
    	free(line);
    	return 1;
    }
    else
    {
    	while(line!=NULL) // read line by line; if a match is found, print the line
    	{
    		int m=check(pattern,line,0);
    		if (m>=0)
    			{
    				input=1;
    				if (argc==3)
    				{
    					printf("%s\n",line);
    				}
    				if (check(argv[1],"--color=always",0)==0)
    				{
    					for (int x=0; line[x]!='\0'; x++)
    					{
    						if (x==m)
    						{
    							red();
    						}
    						if (x==m+lenstr(pattern))
    						{
    							end_of_colour();
    							m=check(pattern,line,m+lenstr(pattern));
    						}
    						printf("%c", line[x]);
    					}
    					printf("\n");
    				}
				}
			free(line);
			line=readline(file);
    	}
	}
	free(line);
	fclose(file);
	if (input==0) // if nothing was printed, return 1 (non-zero exit code)
	{
		return 1;
	}
	return 0;
}
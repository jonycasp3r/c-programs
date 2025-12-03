#include <stdio.h>
#include <stdlib.h>
#define defsize 10
#define count_of_letters 52

int error (char a)
{
	// Checks if the character is outside the range of letters (A-Z, a-z)
	if ((int)'A'>(int)a || (int)'z'<(int)a)
	{
		return 1;
	}
	// Checks for non-letter characters between 'Z' and 'a' in ASCII table
	if ((int)'Z'<(int)a && (int)'a'>(int)a)
	{
		return 1;
	}
	return 0;

}

char rotate(char original, int offset)
{
	int new=0;
	if ((int)original<=(int)'Z' && (int)original+offset<=(int)'Z') // Letter remains uppercase
	{
		new=(int)original+offset;
	}
	if ((int)original<=(int)'Z' && (int)original+offset>(int)'Z') // Letter transitions from uppercase to lowercase
	{
		new=(int)original+offset+6;
	}
	if ((int)original>=(int)'a' && (int)original+offset<=(int)'z') // Letter remains lowercase
	{
		new=(int)original+offset;
	}
	if ((int)original>=(int)'a' && (int)original+offset>(int)'z') // Letter transitions from lowercase to uppercase
	{
		new=(int)original+offset-58;
	}
	return (char)new;
}

int compare(char str1[], char str2[], int size1) // Compares strings, returns count of matching characters
{
	int sum=0;
	for (int i=0;i<size1;i++)
	{
		if (str1[i]==str2[i])
		{
			sum++;
		}
	}
	return sum;
}

char* input () // Reads a line from input
{
	char* word=(char*)malloc(sizeof(char)*defsize);
	if (!word)
	{
		fprintf(stderr, "ERROR: Memory allocation failed!\n");
		exit(-1);
	}
	int word_size=0;
	while (1)
	{	
		char x;
		int a=scanf("%c",&x);
		if (a==-1 || a==0) // EOF = invalid input
		{
			free(word);
			return NULL;
		}
		if (a==1)
		{
			word[word_size]=x;
			if (x=='\n')
			{
				word[word_size]='\0';
				return word;
			}
			if (error(x)==1) // If a non-letter is read, return NULL (later evaluated as error)
			{
				free(word);
				return NULL;
			}
			word_size++;
			word=(char*)realloc(word, sizeof(char)*(defsize+word_size));
			if (word==NULL)
			{
				free(word);
				fprintf(stderr, "ERROR: Memory reallocation failed!\n");
				exit(-1);
			}
		}
	}
	free(word);
	return NULL;
}

int size(char* word) // Assumption: NULL is never passed here
{
	int word_size=0;
	while (word[word_size]!='\0')
	{
		word_size++;
	}
	return word_size;
}

int comparevalue (char* str1, char *str2, int size)
{
	int same_char=0; // Count of matching chars at a specific shift
	int move=0; // The best shift amount found so far
	for (int i=1;i<=count_of_letters;i++)
	{
		for (int j=0;j<size;j++)
		{
			str1[j]=rotate(str1[j],1);
		}
		if (compare(str1,str2,size)>same_char)
		{
			move=i;
			same_char=compare(str1,str2,size);
		}
	}
	return move;
}

char* rotation (char* str, int str_size, int value) // 'value' is the offset to shift all letters by
{
	for (int k=0;k<str_size;k++)
	{
		for (int l=0;l<value;l++)
		{
			str[k]=rotate(str[k],1);
		}
	}
	return str;
}

int main(int argc, char *argv[])
{
	char* first=input();
	if (first==NULL)
	{
		fprintf(stderr, "Error: Invalid input!\n");
		return 100;
	}
	int first_size=size(first);
	
	char* second=input();
	if (second==NULL)
	{
		free(first);
		fprintf(stderr, "Error: Invalid input!\n");
		return 100;
	}
	int second_size=size(second);
	
	if (first_size!=second_size)
	{
		free(first);
		free(second);
		fprintf(stderr,"Error: Invalid input length!\n");
		return 101;
	}
	
	int compare_value=comparevalue(first,second,first_size); // Determine the optimal shift value
	first=rotation(first, first_size, compare_value); // Apply the final shift
	
	fprintf(stdout,"%s\n",first);
	
	free(first);
	free(second);
	return 0;
}
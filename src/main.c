#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define AMOUNT_ALLOWABLE_FLAGS 2
#define OPTION_SEP "="

#define ERROR_PRINT(...) \
fprintf(stderr, __VA_ARGS__); \
fprintf(stderr, "\n")

char* get_lvalue(char* arg, char* sep){
	size_t str_len = sep - arg;

	char* st = malloc(sizeof(char) * (str_len + 1));
	strncpy(st, arg, str_len);
	st[str_len] = '\0';

	return st;
}

int main(int argc, char* argv[]){
	argc--; // don't count a first path argument

	if(argc <= 0){
		printf("No flags found.\n");
		return 1;
	}
	if(argc >= 3){
		printf("Too many flags is found (need %d, put %d)\n", AMOUNT_ALLOWABLE_FLAGS, argc);
		return 1;
	}

	long lower_bound = 0;
	bool lower_exist = 0;

	long upper_bound = 0;
	bool upper_exist = 0;

	for(int i = 1; i <= argc; i++) { 

		// i to argc(including) because in first-line ...
		// ... of main procedure we decremented him
		
		char* arg = argv[i];
		char* sep_ptr = strstr(arg, OPTION_SEP);

		if(sep_ptr == NULL){
			ERROR_PRINT("Missed `%s` in option `%s`", OPTION_SEP, arg);
			return 1;
		}

		if(sep_ptr + 1 == arg + strlen(arg)){
			// it means after equals is nothing
			ERROR_PRINT("After '%s' in argument '%s' is nothing.", OPTION_SEP, arg);
		}

		char* lvalue = get_lvalue(arg, sep_ptr);
		long rvalue = strtol(sep_ptr + 1, NULL, 10);

		if(!lower_exist && strcmp(lvalue, "--lower_bound") == 0){
			lower_bound = rvalue;
			lower_exist = 1;
		}
		
		else if(!upper_exist && strcmp(lvalue, "--upper_bound") == 0){
			upper_bound = rvalue;
			upper_exist = 1;
		}
		free(lvalue);
	}

	if(!lower_exist && !upper_exist){
		ERROR_PRINT("No flags found.");
		return 1;	
	}

	if(!lower_exist){
		ERROR_PRINT("Flag --lower_bound is missing.");
		return 1;
	}

	if(!upper_exist){
		ERROR_PRINT("Flag --upper_bound is missing.");
		return 1;
	}

	if(lower_bound > upper_bound){
		ERROR_PRINT("The lower bound is greater than the upper bound.");
		return 1;
	}

	printf("%ld", lower_bound);
	for(long i = lower_bound+1; i <= upper_bound; i += 1l){
		printf(" %ld", i);
	}
	putchar('\n');

	return 0;
}

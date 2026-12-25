#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>



/* pump input k times */
char* pump(char* input, int k){
	size_t input_length = strlen(input);
	char output[input_length + 1] = {};
	
	for (size_t i=0; i < k; i++){
		strcat(output, input);
	}
	char *m_output = malloc(strlen(output));
	strcpy(m_output, output);
	return m_output;
}


bool check_include(char* a, char* b){
	if (strlen(a) < strlen(b)){
		return false;
	}


	printf("checking: %s, %s\n", a, b);
	
	/* check if a includes b */
	for (size_t i=0; i<strlen(b); i++){
		if (a[i] != b[i]) return false;
	}
	return true;
}

int get_shortest_str(char* input){

	for (size_t i = 1; i <= strlen(input); i++){
		/* obtain sliced string */
		char sliced_str[i + 1] = {};
		strncpy(sliced_str, input, i);  
		printf("sliced_str = %s\n", sliced_str);

		/* pump sliced string */
		int k = 1;
		while (k*strlen(sliced_str) <= strlen(input)){
			k++;
		}
		char* pumped_str = pump(sliced_str, k);
		if (check_include(pumped_str, input)){
			free(pumped_str);
			printf("FOUND: %s\n", sliced_str);
			return strlen(sliced_str);
		}
		free(pumped_str);

		/* ending print */
		printf("\n");
	}
		/* error: no valid found? */
	return -1;
}

int main(){

	char* t = "rgbrgbrgbr";

	int result = get_shortest_str(t);
	printf("\nresult is: %d\n", result);
	return 0;
}

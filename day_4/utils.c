
#include "utils.h"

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
	printf("checking: %s (%ld), %s (%ld)\n",a,strlen(a),b,strlen(b));
	
	/* check if a includes b */
	for (size_t i=0; i<strlen(b); i++){
		if (a[i] != b[i]){
			printf("CHECK: doesn't fit: at [%ld]\n\n", i);
			return false;
		} 
	}
	return true;
}

int get_shortest_str(char* input){
	
	printf("LENGTH: %ld\n", strlen(input));

	for (size_t i = 1; i <= strlen(input); i++){
		/* slice string */
		char sliced_str[i + 1] = {};
		strncpy(sliced_str, input, i);  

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
	}
		/* error: no valid found? */
	printf("ERROR: ========== NO VALID FOUND\n");
	return -1;
}

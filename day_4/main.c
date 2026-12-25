#include "utils.h"


int main(){

	int count = 0;

	/* --- File Reading line by line */

	char* filename = "sample.txt";

	FILE* file = fopen(filename, "r");
	char line[256] = {};
	while(fgets(line, sizeof(line),file)){
		
		line[strlen(line)-1] = '\0'; // convert \n at the end

		int result = get_shortest_str(line);
		
		break;
		
	}
	fclose(file);

	return 0;
}

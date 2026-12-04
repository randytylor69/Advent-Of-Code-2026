#include<stdio.h>
#include<stdlib.h>


char filename[256] = "sample.txt";
char waypoints[6] = "roygbv";
int input_count = 0;
int program_size = 0;
int temp = 0;

void get_program_size(char*filename){
    /* should've used dynamic array but too lazy */

    FILE* file = fopen(filename, "r");
    while(1){
	char c = fgetc(file);
	if (feof(file)) break;
	program_size++;
	temp = c;
    }

    fclose(file);
}


void readfile_bychar(char* filename, char* program){

    FILE* file = fopen(filename, "r");
    while(1){
	char c = fgetc(file);
	if (feof(file)) break;
	program[input_count] = c;
	input_count++;
    }

    fclose(file);
}

int read_program(char* program){
    int tapehead = 0; // --- "roygbv" (waypoints)
    int count = 0;

    for (size_t i=0; i<program_size; i++){
	char target = program[i];
	tapehead++;


	/* loop the waypoints */
	for (size_t step=1; step<7; step++){
	    
	/*print every step*/
	    printf("reading %c, step %ld, tapehead [%d], want %c\n", waypoints[tapehead], step, tapehead, target);

	    /* found waypoint */
	    if (waypoints[tapehead]==target){
		printf("---> found waypoint [%c] after %ld steps\n", target, step);
		count += step;
		if (tapehead==5) tapehead = -1;	
		break;
	    
	    /* didn't found one, move to next */
	    } else {
		if (tapehead == 5) tapehead = 0;
		else tapehead++;
	    }
	}
    }

    return count;

}

int main(){
    /* ------- some vars */

    get_program_size(filename);
    program_size--; // remove trailing empty space
    char program[program_size];
    readfile_bychar(filename, program);

    int count = read_program(program);

    /* --------- final print */
	//    for(size_t i=0; i<program_size; i++){ 
	// printf("%c ", program[i]);
	//    }
    printf("count: %d\nprogram_size:%d\n", count, program_size);
    return 0;
}

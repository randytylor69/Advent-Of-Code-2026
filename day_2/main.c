#include<stdio.h>
#include<stdlib.h>


char filename[256] = "input.txt";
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

/* ==== STRAT ====
 *	
 * 1. While program isn't empty, read every symbol on
 *    the program.
 *
 * 2. For each symbol, calculate and record distance from 	current tapehead. Finally, record <symbol> with most      distance. 
 *
 * 3. Move robot to next <symbol>.
 *
 * 4. Remove the first instance of <symbol> from program. 
 *
 * 5. Loop 1.
 *
 */

int program_is_empty(char* program){
    /* return empty ? 1 : 0 */
    for (size_t i=0; i<program_size; i++){
	if (program[i] != 'X') return 0;
    }
    return 1;
}

// roygbv roygbv roygbv roygbv

// (3, o) 

int move_tapehead_to_next(int tapehead){
    if (tapehead==5) tapehead = 0;
    else tapehead++;
    return tapehead;
}

int calculate_distance(int tapehead, char target){
    int distance = 1;
    
    tapehead = move_tapehead_to_next(tapehead);

    for (size_t step = 1; step < 7; step++){
	if (waypoints[tapehead]==target) {
	    /* found! */
	    printf("next [%c] in [%d] steps\n",
		    target, distance);
	    return distance;
	}
	else {
	    /* update (tapehead, distance) */
	    tapehead = move_tapehead_to_next(tapehead);
	    distance++;
	}
    }
    
    fprintf(stderr, "ERR: calculate_distance\n");
    return distance;
}

int move_tapehead(int tapehead, int distance){
    if (distance==0) {
	fprintf(stderr, "ERR: move_tapehead\n");
    }
    int distance_copy = distance;

    while(distance!=0){
	tapehead=move_tapehead_to_next(tapehead);
	distance--;
    }

    printf("move_tapehead(): moved %d steps\n", distance_copy);
    return tapehead;
}

void remove_first_instance(char* program, char target){
    
    /* remove instance */
    for (size_t i=0; i<program_size; i++){
	if (program[i]==target) {
	    program[i] = 'X';
	    printf("-- removed %c at index %ld\n", target, i);
	    break;
	}
    }

    /* print result */
    printf("remove_first_instance(): removed %c\n", target);
    printf("---> result program: ");
    for (size_t i=0; i<program_size; i++){
	printf("%c ", program[i]);
    }
    printf("\n");
}

int read_program(char* program){
    int tapehead = 0;
    int steps = 0;
    int temp_counter = 2;

    while (!program_is_empty(program)){
    // while (temp_counter != 0){
	/* 2. read every symbol in program and determine the farthest distance to move */

	int most_distance = 0;
	char most_distance_symbol;

	for (size_t i=0; i<program_size; i++){
	    if (program[i]=='X') continue;
	    char target = program[i];

	    /* calculate distance from tapehead */
	    int next_distance = calculate_distance(
		    tapehead, target
	    );
	    
	    if (next_distance > most_distance){
		most_distance = next_distance;
		most_distance_symbol = target;
	    }
	}

	/* 3. move tape head accordingly */
	tapehead=move_tapehead(tapehead, most_distance);
	
	/* 4. remove first instance of that symbol */
	remove_first_instance(program, most_distance_symbol);

	/* 5. add result distance to total steps */
	steps += most_distance;

	/* TEMP TEST */
	temp_counter--;
	printf("\n");
    }
    

    return steps;

}

int main(){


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

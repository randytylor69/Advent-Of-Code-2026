#ifndef MAIN_H
#define MAIN_H

#include<stdio.h>

// get array size
void freaky_readfile(int* grid_height, int* grid_width, char filename[]){

	FILE *file = fopen(filename, "r");
	char line[256];

	/* 1st read: set array size */
	while(fgets(line, sizeof(line),file)){
		for (size_t i=0; i< 256; i++){
			if(line[i]=='\0') break;
			else{
				*grid_width += 1;
			}
		}
		break;
	} 			
	*grid_width-=1;
	fclose(file);

	/* 2nd read: get grid height */
	file = fopen(filename, "r");	
	while(fgets(line, sizeof(line),file)){
		*grid_height+= 1; 
	}
	fclose(file);

}

// populate array width file info
void populate_grid(int grid_height, int grid_width, char grid[][grid_width],  char filename[]){

	int height_count = 0;

	FILE* file = fopen(filename, "r");	
	char line[256];
	while(fgets(line, sizeof(line),file)){		
		for (size_t i=0; i<grid_width; i++){
			grid[height_count][i] = line[i];
		}
		height_count++;
	}
	fclose(file);
	
	/* ------ print the grid */
	for (size_t i=0; i<grid_height; i++){
		printf("    ");
		for (size_t j=0; j<grid_width; j++){
			printf("%c", grid[i][j]);
		}
		printf("\n");
	}
	printf("\n");
}


int solution(int grid_height, int grid_width, char grid[][grid_width]){
	int count = 0;
    int hash_count = 0;
	int step = 0;  // dimensions of the square

	/* first loop: check all # */
	for (size_t row=0; row<grid_height; row++){
		for (size_t col=0; col<grid_width; col++){
			step = 1; // reset step

			if (grid[row][col]=='#'){
                hash_count++;
				/* 2nd loop: search for another # in the same row */
				for (size_t i=col+1; i<grid_width; i++){

                    if(grid[row][i]== '#'){
                        /* found a match. go down [STEP] for another.*/
                        if (grid[row+step][i]=='#'
                                && grid[row+step][i-step]=='#'){
                            count++;
                            printf("(%d)Found one at [%ld][%ld]  [%ld][%ld]  [%ld][%ld]  [%ld][%ld] of size: %d\n", 
                                    hash_count,
                                    row,col,row,i, row+step,i,row+step,i-step,                                step+1);
                        }
                    }
                    step++;
                }
			}
		}

	}
	return count;
}


#endif

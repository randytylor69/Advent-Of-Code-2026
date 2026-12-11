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
		for (size_t j=0; j<grid_width; j++){
			printf("%c", grid[i][j]);
		}
		printf("\n");
	}
}




#endif

#include"main.h"

/* ====== DEFINES ======= */
char filename[256]= "sample.txt";
int grid_height = 0;
int grid_width  = 0;

/* ====== FUNCTIONS ====== */

/*
   1. Search for # in current row
   2. If found -> search for a 2nd # in same row, keep count of [STEPS] 
   3. If found -> go down [STEPS] rows to find the 3rd #
   4. If found -> go left [STEPS] 
   5. If, for any above steps, no # is found on the ideal spot -> abandon the current search and loop for the next #. 
 */
int main(){
	
	/* --- test --- */
	freaky_readfile(&grid_height, &grid_width, filename);
	char grid[grid_width][grid_height];
	populate_grid(grid_height, grid_width, grid, filename );
	int count = solution(grid_height, grid_width, grid);
	printf("Count: %d\n", count);
	return 0;
}

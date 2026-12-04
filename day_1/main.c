#include<stdio.h>
#include<stdlib.h>

char filename[256] = "input.txt";

typedef struct{
    int id;
    int count;
} id_group;

int cmp(const void* a, const void* b){
    const id_group* x = a;
    const id_group* y = b;

    if (x->count < y->count) return -1;
    if (x->count > y->count) return 1;
    return 0;
}

int main(){
    int id_count = 0;
    
    /* ----------- read file */
    FILE* file = fopen(filename, "r");
    char line[256];
    while(fgets(line, sizeof(line), file)){
	id_count++;
    }

    fclose(file);
    /* ------------ declare fixed sized array */
    id_group ids[id_count];
    for(size_t i=0; i<id_count;i++){
	ids[i].id = -1;
	ids[i].count = 0;
    }

    file = fopen(filename, "r");
    while(fgets(line, sizeof(line), file)){
	int found = 0;
	int iline = atoi(line);
	/* loop through ids to check for dups */
	for (size_t i=0; i < id_count; i++){
	    if (ids[i].id == iline){
		ids[i].count++;
		found = 1;
		
		printf("FOUND! [%d] at [%d]\n", ids[i].id, ids[i].count);
    
		break;
	    }
	}
	/* if we didn't find a dup */
	if (found == 0){
	    for (size_t i=0; i< id_count; i++){
		if (ids[i].id == -1){
		    ids[i].id = iline;
		    ids[i].count++;
		    break;
		}
	    }
	}
    }
    
    /* ------- sort ids by count */
    qsort(ids, id_count, sizeof(ids[0]), cmp);
    
    /* print array */
    for (size_t i =0; i<id_count;i++){
	printf("--> id[%ld]: {%d, %d}\n", i, ids[i].id, ids[i].count);
    }


    printf("Product: %d\n", ids[id_count-1].id * ids[id_count-2].id * ids[id_count-3].id);

    fclose(file);
    return 0;
}

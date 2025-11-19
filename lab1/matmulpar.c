/***************************************************************************
 *
 * Parallelized version of Matrix-Matrix multiplication using pthreads
 *
 ***************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define SIZE 2048
#define PROCESSORS 16

static double a[SIZE][SIZE];
static double b[SIZE][SIZE];
static double c[SIZE][SIZE];

struct threadArgs {
	unsigned int id;
};

void* init_child(void* params) {
    struct threadArgs *args = (struct threadArgs*) params;
    unsigned int id = args->id;

    int j, row;

    for (j = 0; j < SIZE; j++) {
        /* Simple initialization, which enables us to easy check
            * the correct answer. Each element in c will have the same
            * value as SIZE after the matmul operation.
            */
        for (row = id * (SIZE / PROCESSORS); row < (id + 1) * (SIZE / PROCESSORS); row++) {
            a[row][j] = 1.0;
            b[row][j] = 1.0;
        }
    }
}
static void
init_matrix(pthread_t* children, struct threadArgs* args)
{
    int id;

    for (id = 0; id < PROCESSORS; id++) {
        // create threads
        args[id].id = id;
        pthread_create(&(children[id]), // our handle for the child
			NULL, // attributes of the child
			init_child, // the function it should run
			(void*)&args[id]); // args to that function
    }
    for (unsigned int id = 0; id < SIZE; id++) {
		pthread_join(children[id], NULL);
	}
}

void* child(void* params) {
    struct threadArgs *args = (struct threadArgs*) params;
    unsigned int id = args->id;

    int j, k, row;

    for (j = 0; j < SIZE; j++) {
        for (row = id * (SIZE / PROCESSORS); row < (id + 1) * (SIZE / PROCESSORS); row++) {

            c[row][j] = 0.0;
            for (k = 0; k < SIZE; k++)
                c[row][j] = c[row][j] + a[row][k] * b[k][j];
        }
    }
}

static void
matmul_par(pthread_t* children, struct threadArgs* args)
{
    int id;

    for (id = 0; id < PROCESSORS; id++) {
        // create threads
        args[id].id = id;
        pthread_create(&(children[id]), // our handle for the child
			NULL, // attributes of the child
			child, // the function it should run
			(void*)&args[id]); // args to that function
        
    }
    for (unsigned int id = 0; id < SIZE; id++) {
		pthread_join(children[id], NULL);
	}
}

static void
print_matrix(void)
{
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++)
	        printf(" %7.2f", c[i][j]);
	    printf("\n");
    }
}

int
main(int argc, char **argv)
{
    pthread_t* children;
    struct threadArgs* args;

    children = malloc(SIZE * sizeof(pthread_t));
    args = malloc(SIZE * sizeof(struct threadArgs));
    
    init_matrix(children, args);
    
    free(args); // deallocate args vector
	free(children); // deallocate array
    
    children = malloc(SIZE * sizeof(pthread_t));
    args = malloc(SIZE * sizeof(struct threadArgs));

    matmul_par(children, args);

    // print_matrix();

    free(args); // deallocate args vector
	free(children); // deallocate array
	return 0;
}

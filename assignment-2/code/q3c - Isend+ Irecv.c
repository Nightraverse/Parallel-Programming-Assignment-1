#define MSMPI_NO_SAL
#include <mpi.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// MPI ISEND AND MPI IRECV VARIATION


static void combine(int *mine, const int *other, int n, MPI_Op op){
    int i;                                                              // persistent loop counter
    if(op == MPI_SUM){                                                  // dealing with SUM operation
        for(i=0; i < n; i++) mine[i] += other[i];                       // adding partners value to current one
    }
    else{                                                               // dealing with MAX operation
        for(i=0; i < n; i++)
            if(other[i] > mine[i]) {mine[i] = other[i];}                // for every element, keep the largere of the two
    }
}

void my_Reduce_3(int *V, int n, int dest, MPI_Op op){ 
    int me, nP;
    MPI_Comm_rank(MPI_COMM_WORLD, &me);
    MPI_Comm_size(MPI_COMM_WORLD, &nP);

    int *active = (int *)malloc(nP * sizeof(int));                      // list of ranks that still hold data to be reduced
    int *next = (int *)malloc(nP* sizeof(int));                         // list for next stage
    int *tmp = (int *)malloc(n * sizeof(int));                          // buffer to recieve data from other processes
    int count = nP, i;                                                  // count of active processes, loop counter
    for(i=0; i < nP; i++) active[i] = i;                                // all processes are active at the start

    while(count > 1){
        int newCount = 0;                                               // count of active processes for next stage
        for(i=0; i + 1 < count; i+=2){                                   // loop through active processors in pairs
            int a = active[i];                                          // first process in 
            int b = active[i+1];                                        // second proces in pair
            int reciever = (b == dest) ? b : a;                         // compares to see which process will recieve data
            int sender = (b == dest) ? a : b;                           // compares to see which process will send data

            // THIS WAS CHANGED FROM Q3B
            if(me == sender){                                           // if current process is the sender
                MPI_Request sreq;                                        // request handle for non blocking send
                MPI_Isend(V, n, MPI_INT, reciever, 0, 
                    MPI_COMM_WORLD, &sreq);
                MPI_Wait(&sreq, MPI_STATUS_IGNORE);                      // wait for non blokcing send to complete
                
            }
            
            else if(me == reciever){                                    // if current process is the reciever
                MPI_Request req;                                        // request handle for non blocking receive 
                MPI_Irecv(tmp, n, MPI_INT, sender, 0,                   // change recv to Irecv, and MPI_STATUS_IGNORE to pointer to req 
                    MPI_COMM_WORLD, &req); 
                MPI_Wait(&req, MPI_STATUS_IGNORE);                      // wait for the non blocking receive to complete
                combine(V, tmp, n, op);                                 // this part doesnt change, that works fine
            }
            
            next[newCount++] = reciever;                                // add reciever to next stage list
        }
        if(count % 2 == 1){                                             // if there is an odd number of active processes...
            next[newCount++] = active[count-1];                         // ...add the last process to the next stage list
        }

        int *t = active;                                                // swap active and next lists (this and the next couple of lines)
        active = next;
        next = t;
        count = newCount;                                               // update count of active processes
    }

    free(active); free(next); free(tmp);
}

void runTiming(int me, int nP){
    int maxN = 1000000;                                                     // maximum size of binary tree V
    int sizes[4] = {1, 1000, 100000, 1000000};                              // array sizes being times
    int reps = 5;                                                           // number of repetitions for each size
    int dt = nP/2;                                                          // destination rank for timing
    int *A = (int *)malloc(maxN * sizeof(int));                             // input data
    int *B = (int *)malloc(maxN * sizeof(int));                             // copy being worked on
    int *R = (int *)malloc(maxN * sizeof(int));                             // result buffer

    for(int j = 0; j < maxN; j++) A[j] = me + j % 100;
    if(me == 0) printf("n  MPI_Reduce  my_Reduce\n");                       // header, just tidies up output
    
    for(int s = 0; s < 4; s++){
        int m = sizes[s];                                                   // current size being timed
        double tRef = 0, tMine = 0, local, worst;                           // timers for MPI

        // warmup
        MPI_Reduce(A, R, m, MPI_INT, MPI_SUM, dt, MPI_COMM_WORLD);
        memcpy(B, A, m * sizeof(int));
        my_Reduce_3(B, m, dt, MPI_SUM);

        for(int r = 0; r < reps; r++){
            // time MPI_Reduce
            MPI_Barrier(MPI_COMM_WORLD);
            double t0 = MPI_Wtime();
            MPI_Reduce(A, R, m, MPI_INT, MPI_SUM, dt, MPI_COMM_WORLD);
            local = MPI_Wtime() - t0;
            MPI_Reduce(&local, &worst, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);
            tRef += worst;

            // time my_Reduce
            memcpy(B, A, m * sizeof(int));
            MPI_Barrier(MPI_COMM_WORLD);
            t0 = MPI_Wtime();
            my_Reduce_3(B, m, dt, MPI_SUM);
            local = MPI_Wtime() - t0;
            MPI_Reduce(&local, &worst, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);
            tMine += worst;

        }

        if(me == 0) printf("%d  %e  %e\n", m, tRef / reps, tMine / reps);    // print average time for MPI_Reduce
    }
    
    free(A); free(B); free(R);
}



int main(int argc, char *argv[]){
    int me;      
    int n;                                                              // size of binary tree V
    int nP;                                                             // number of processes
    int d;                                                              // destination process
    int ok = 1;                                                         // test status
    int k;                                                              // which operationx

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &me);
    MPI_Comm_size(MPI_COMM_WORLD, &nP);
    n = (argc > 1) ? atoi(argv[1]) : 1000;  // figure this out

    int *V = (int *)malloc(n * sizeof(int));                            // original copy, isnt touched
    int *W = (int *)malloc(n * sizeof(int));                            // working copy, will be modified
    int *ref = (int *)malloc(n * sizeof(int));                          // final copy, answer

    MPI_Op ops[2] = {MPI_SUM, MPI_MAX};                                 // operations to test
    for(k = 0; k < 2; k++){
        for(d=0; d < nP; d++){
            srand(100*me + d + 7);                                      // seed random number generator
            for(int i=0; i<n; i++){
                V[i] = rand() % 1000;                                   // fill V with random numbers
            }          
            memcpy(W, V, n * sizeof(int));                              // copy V to W

            MPI_Reduce(W, ref, n, MPI_INT, ops[k], d, MPI_COMM_WORLD);  // reduce W into ref
            my_Reduce_3(W, n, d, ops[k]);                                  // homemade reduction, results land in W on rank d
        
            
            if(me == d && memcmp(W, ref, n * sizeof(int)) != 0){        // error handling
                printf("ERROR: my_Reduce_3 failed for op %d on rank %d\n", k, me);
                ok = 0;
            }
        }
    }

    if(me == 0 && ok){
        printf("my_Reduce_3 passed all tests\n");
    }

    runTiming(me, nP);

    free(V); free(W); free(ref);
    MPI_Finalize();
    return 0;
}

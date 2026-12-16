// CHANGES FROM THE ORIGINAL gemm.c FILE COMMENTED OUT
#define _XOPEN_SOURCE 700
// gcc gemm.c -Wall -o test.x -O2 -L/opt/local/lib -lopenblas
// gcc gemm.c -Wall -o test.x -O2 -L/Users/pauldj/works/libs/OpenBLAS-develop/ -lopenblas
// icc gemm.c -Wall -o test.x -mkl

// tcsh:  setenv OPENBLAS_NUM_THREADS 1  
// bash:  export OPENBLAS_NUM_THREADS=1

#include <stdlib.h>
#include <stdio.h> 
#include <time.h>

int dgemm_(char *, char *, int *, int *, int *, double *,
	   double *, int *, double *, int *, double *, double *, int *);

/*
#define get_ticks(var) {					   \
      unsigned int __a, __d;					   \
      asm volatile("rdtsc" : "=a" (__a), "=d" (__d));		   \
      var = ((unsigned long) __a) | (((unsigned long) __d) << 32); \
   } while(0) */


// HELPER FUNCTiON: returns wall-clock time in seconds
   static double wall_time(void){
      struct timespec ts;
      clock_gettime(CLOCK_MONOTONIC, &ts);
      return (double) ts.tv_sec + 1e-9 * (double) ts.tv_nsec;
   }


int main( int argc, char *argv[]){
   int i, j, m;
   double *A, *B, *C;
   double t_start, t_end, elapsed;
   
 /*unsigned long ticksB4, ticksAFT, ticks;
   double freq = 2.8e9;*/

   
   if( argc < 2 ){printf("argument please!\n"); return(-1);}
   m = atof(argv[1]);

   A = (double *) malloc( m*m * sizeof(double) );
   B = (double *) malloc( m*m * sizeof(double) );
   C = (double *) malloc( m*m * sizeof(double) );

   srand48( (unsigned)time((time_t *)NULL) ); 
   for( i=0; i<m; i++ )
      for( j=0; j<m; j++ ){
	 A[i+j*m] = drand48();
	 B[i+j*m] = drand48();
	 C[i+j*m] = drand48();
      }

   double one = 1.0;
   // no longer needed because this was only used for the old per-core efficiency line below
   // int ops_per_cycle = 16;
   
   double ops = 2.0*m*m*m;

   // no longer needed, old time handling
   // get_ticks(ticksB4); 

   t_start = wall_time();
   dgemm_( "N", "N", &m, &m, &m, &one, A, &m, B, &m, &one, C, &m );
   t_end = wall_time(); 

   // no longer needed, old time handling
   // get_ticks(ticksAFT);
   
   // calculate total elapsed time
   elapsed = t_end - t_start; 
   
   // no longer needed, old time handling
   // ticks = ticksAFT - ticksB4;

   /*
   printf(" test(%d):\t%.3g secs\n", m, ((double) ticks)/freq );
   printf("\n perf(GEMM):\t%.3g ops/sec\n", ops/(ticks/freq) );
   printf("  eff(GEMM):\t%.3g\n", (ops/(ticks/freq))/(freq*ops_per_cycle) );*/

   printf(" test(%d):\t%.6f secs\n", m, elapsed );
   printf(" perf(GEMM):\t%.3f GFlop/s\n", ops/elapsed/1e9 );

   // just cause its good practise
   free(A); 
   free(B); 
   free(C);

   return 0;
}



#include <mpi.h>
#include <stdio.h>

int IsPrime(int number);
int isEven(int number);



int main(int argc, char *argv[]) {
    int rank, size, number, color;

    MPI_Init(&argc, &argv); 
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);   // my id: 0 .. size-1
    MPI_Comm_size(MPI_COMM_WORLD, &size);   // total number of processes
    
    number = rank + 1;

    if(IsPrime(number) == 1) {color = 0;}
    else if(isEven(number) == 1) {color = 1;}
    else {color = 2;}
    
    int key = size - rank; // reverses the order of the keys of each group

    // holds group commicator
    MPI_Comm newcomm;
    // splits the communicator based on color, ordering each using the key
    MPI_Comm_split(MPI_COMM_WORLD, color, key, &newcomm);


    int newRank, newSize;
    MPI_Comm_rank(newcomm, &newRank);
    MPI_Comm_size(newcomm, &newSize);

    // for debugging purposes
    // printf("world rank %d, number %d, color %d, key %d -> new rank %d of %d\n", rank, number, color, key, newRank, newSize);

    if (newRank == 0) {
        printf("group %d has %d members\n", color, newSize);
    }

    int mine = 1, total = 0;
    MPI_Reduce(&mine, &total, 1, MPI_INT, MPI_SUM, 0, newcomm);
    if(newRank == 0){
        printf("group %d: sum of 1s = %d\n", color, total);
    }

    MPI_Comm_free(&newcomm);

    MPI_Finalize(); 
    return 0;
}



int IsPrime(int number){

    if(number <=1) return 0;
    
    int i;
    for (i=2; i<number; i++) {
        if (number % i == 0 && i != number) return 0;
    }
    return 1;

}

int isEven(int number){
    if(number % 2 == 0) return 1;
    else return 0;
}
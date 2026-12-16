int main( int argc, char *argv[] ){
	int i, me, nProcs, size, same_length=1;
	double *local_Buffer;
	
	MPI_Init( &argc, &argv );
	MPI_Comm_rank( MPI_COMM_WORLD, &me );
	MPI_Comm_size( MPI_COMM_WORLD, &nProcs );
	
	srand48( (me+1) * (unsigned)time( (time_t *)NULL) );
	size = (int); /*...*/ // something random; nothing to do here
	
	local_Buffer = (double *) malloc( size * sizeof(double) );
	for( i=0; i<size; i++ )
		local_Buffer[i]; /*=*/ //something; nothing to do here
	
	
	
	// -- your code starts here --
	// steps detailde below correspond to the descriptions in the report
	
	// STEP 1 - set up
	// setting up pointers to the variables
	double *shortest_Buffer, *longest_Buffer;
	int *all_sizes = (int *) malloc(nProcs * sizeof(int) );
	
	// STEP 2 - sharing the size of each array
	MPI_ALLgather(&size, 1, MPI_INT, all_sizes, 1, MPI_INT, MP_COMM_WORLD);
	
	// STEP 3 - looping over all arrays to find who has the biggest and smallest, all local_Buffer
	int shortest_owner = 0, longest_owner = 0;
	for(int i = 1; i < nProcs; i++){
		if(all_sizes[i] < all_sizes[shortest_owner]) shortest_owner = i;
		if(all_sizes[i] >= all_sizes[longest_owner]) longest_owner = i; // higher rank takes the longest owner title with ties
	}
	

	// STEP 4 - get a buffer of the right size for every process
	if(me == shortest_owner) shortest_Buffer = local_Buffer; 
	else shortest_Buffer = (double *) malloc (all_sizes[shortest_owner] * sizeof(double));

	if(me == longest_owner) longest_Buffer = local_Buffer; 
	else longest_Buffer = (double *) malloc (all_sizes[longest_owner] * sizeof(double));

	
	// STEP 5 - broadcasting that data
	MPI_Bcast(shortest_Buffer, all_sizes[shortest_owner], MPI_DOUBLE, shortest_owner, MPI_COMM_WORLD); // shortest
	MPI_Bcast(longest_Buffer, all_sizes[longest_owner], MPI_DOUBLE, longest_owner, MPI_COMM_WORLD); // longest
	
	
	// -- your code ends here --
	
	computation( shortest_Buffer, longest_Buffer, me );
	MPI_Finalize();
	return 0;
}

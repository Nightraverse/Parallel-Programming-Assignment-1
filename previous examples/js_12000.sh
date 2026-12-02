#!/bin/bash
#SBATCH -A hpc2n2025-234
#SBATCH -N 1
#SBATCH -n 1
#SBATCH -c 16                    
#SBATCH --time=00:10:00
#SBATCH --output=job.out
#SBATCH --error=job.err

module load OpenBLAS

N=12000

echo "Testing GEMM with different thread counts"
echo "Matrix size = $N"
echo "------------------------------------------"

for t in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16
do
    echo ""
    echo "Running with $t thread(s)"
    export OPENBLAS_NUM_THREADS=$t
    export OMP_NUM_THREADS=$t

    srun --cpus-per-task=$t ./test.x $N
done

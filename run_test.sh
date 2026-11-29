#!/bin/bash
#SBATCH -A hpc2ncourses2026-020
#SBATCH -n 1
#SBATCH -c 4
#SBATCH --time=00:05:00
#SBATCH --output=job.%J.out
#SBATCH --error=job.%J.err

ml foss/2025b

hostname
lscpu

for t in 1 2 3 4; do
    export OMP_NUM_THREADS=$t
    export OPENBLAS_NUM_THREADS=$t
    export FLEXIBLAS_NUM_THREADS=$t
    echo "threads = $t"
    ./gemm 2000
done

#!/bin/bash
#SBATCH -A hpc2ncourses2026-020
#SBATCH -n 1
#SBATCH -c 128
#SBATCH -C zen4
#SBATCH --mem-per-cpu=2000M
#SBATCH --time=00:20:00
#SBATCH --output=job.%J.out
#SBATCH --error=job.%J.err

ml foss/2025b

hostname
lscpu

for n in 1200 12000; do
    for t in 1 2 4 8 16 32 64 128; do
        export OMP_NUM_THREADS=$t
        export OPENBLAS_NUM_THREADS=$t
        export FLEXIBLAS_NUM_THREADS=$t
        for r in 1 2 3; do
            echo "n=$n threads=$t run=$r"
            ./gemm $n
        done
    done
done

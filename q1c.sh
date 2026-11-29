#!/bin/bash
#SBATCH -A hpc2ncourses2026-020
#SBATCH -n 1
#SBATCH -c 128
#SBATCH -C zen4
#SBATCH --mem-per-cpu=2000M
#SBATCH --time=00:15:00
#SBATCH --output=weak.%J.out
#SBATCH --error=weak.%J.err

ml foss/2025b

hostname
lscpu

for mode in sqrt cbrt; do
    for base in 1200 2500; do
        for p in 1 2 4 8 16 32 64 128; do
            if [ "$mode" = "sqrt" ]; then
                n=$(awk -v b=$base -v p=$p 'BEGIN{printf "%d", b*sqrt(p)+0.5}')
            else
                n=$(awk -v b=$base -v p=$p 'BEGIN{printf "%d", b*p^(1/3)+0.5}')
            fi
            export OMP_NUM_THREADS=$p
            export OPENBLAS_NUM_THREADS=$p
            export FLEXIBLAS_NUM_THREADS=$p
            for r in 1 2 3; do
                echo "mode=$mode base=$base n=$n threads=$p run=$r"
                ./gemm $n
            done
        done
    done
done

#!/bin/bash
#SBATCH -A hpc2ncourses2026-020
#SBATCH -n 100
#SBATCH --time=00:05:00
#SBATCH --output=job.%J.out

ml foss/2025b
mpirun -np 100 --bind-to core ./q2


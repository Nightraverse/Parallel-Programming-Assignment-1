#!/bin/bash
#SBATCH -A hpc2ncourses2026-020
#SBATCH -n 100
#SBATCH --time=00:10:00
#SBATCH --output=job.%J.out

ml foss/2025b
for n in 10 20 30 40 50 60 70 80 90 100
do
  echo "n=$n"
  mpirun -np $n ./q2 | grep has | sort
done



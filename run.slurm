#!/bin/bash
#SBATCH --account=pawsey0001
#SBATCH --reservation=vast-testing
#SBATCH --job-name=simple_mpiio
#SBATCH --nodes=32
#SBATCH --ntasks-per-node=128
#SBATCH --cpus-per-task=1
#SBATCH --time=00:15:00
#SBATCH --output=simple_mpiio_%j.out
#SBATCH --error=simple_mpiio_%j.err
#SBATCH --exclusive

# Display job configuration
echo "Nodes: $SLURM_JOB_NUM_NODES"
echo "MPI tasks: $SLURM_NTASKS"

echo "Running plain MPI-IO benchmark"

# Run MPI-IO benchmark
srun -N $SLURM_JOB_NUM_NODES -n $SLURM_NTASKS ./simple_mpiio
rm -f mpi_test.dat

# VAST recommended options
export ROMIO_FSTYPE_FORCE='ufs:/scratch2/'
#export MPIIO_COMMON='romio_cb_read=enable:romio_cb_write=enable:romio_cb_alltoall=enable'
#export MPIIO_COMMON="${MPIIO_COMMON}:romio_ds_read=enable:romio_ds_write=enable"
#export MPIIO_COMMON="${MPIIO_COMMON}:cb_config_list=#*:*#:cb_nodes=${SLURM_NTASKS:-1}"
#export MPICH_MPIIO_HINTS="*:${MPIIO_COMMON}"

echo "Running MPI-IO benchmark with options recommended by CSCS for VAST"

# Run MPI-IO benchmark
srun -N $SLURM_JOB_NUM_NODES -n $SLURM_NTASKS ./simple_mpiio
rm -f mpi_test.dat

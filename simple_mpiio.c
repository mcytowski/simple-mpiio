#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mpi.h>

#define FILE_SIZE_GB 512
#define BUFFER_SIZE_MB 16

int main(int argc, char **argv)
{
    MPI_File fh;
    MPI_Offset file_size;
    MPI_Offset rank_size;
    MPI_Offset offset;

    int rank, nprocs;
    int buffer_size = BUFFER_SIZE_MB * 1024 * 1024;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    file_size = (MPI_Offset)FILE_SIZE_GB * 1024 * 1024 * 1024;

    rank_size = file_size / nprocs;

    char *buffer = malloc(buffer_size);

    if (!buffer) {
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    memset(buffer, rank % 256, buffer_size);

    MPI_File_open(
        MPI_COMM_WORLD,
        "mpi_test.dat",
        MPI_MODE_CREATE | MPI_MODE_WRONLY,
        MPI_INFO_NULL,
        &fh
    );

    MPI_File_set_size(fh, file_size);

    MPI_Barrier(MPI_COMM_WORLD);

    double start = MPI_Wtime();

    MPI_Offset written = 0;

    while (written < rank_size) {

        int count = buffer_size;

        if (rank_size - written < buffer_size)
            count = (int)(rank_size - written);

        offset = rank * rank_size + written;

        MPI_File_write_at_all(
            fh,
            offset,
            buffer,
            count,
            MPI_BYTE,
            MPI_STATUS_IGNORE
        );

        written += count;
    }

    MPI_File_sync(fh);
    MPI_File_close(&fh);

    double end = MPI_Wtime();

    if (rank == 0) {
        double elapsed = end - start;
        double bandwidth = (double)file_size /
                           (1024.0 * 1024.0 * 1024.0) /
                           elapsed;

        printf("File size: %d GiB\n", FILE_SIZE_GB);
        printf("MPI processes: %d\n", nprocs);
        printf("Time: %.2f seconds\n", elapsed);
        printf("Bandwidth: %.2f GiB/s\n", bandwidth);
    }

    free(buffer);

    MPI_Finalize();

    return 0;
}

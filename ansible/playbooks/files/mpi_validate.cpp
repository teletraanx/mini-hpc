#include <mpi.h>
#include <iostream>
#include <vector>
#include <numeric>

int main(int argc, char** argv) {
	MPI_Init(&argc, &argv);

	int rank = 0;
	int size = 0;

	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	MPI_Comm_size(MPI_COMM_WORLD, &size);

	char hostname[MPI_MAX_PROCESSOR_NAME];
	int name_len = 0;
	MPI_Get_processor_name(hostname, &name_len);

	int local = rank;
	int global_sum = 0;
	MPI_Allreduce(&local, &global_sum, 1, MPI_INT, MPI_SUM, MPI_COMM_WORLD);

	if (rank == 0) {
		int expected = (size * (size - 1)) / 2;
		std::cout << "[MPI VALIDATE] ranks=" << size
			<< " allreduce_sum=" << global_sum
			<< " expected=" << expected
			<< (global_sum == expected ? " OK" : " FAIL")
			<< std::endl;
	}

	std::cout << "Hello from rank " << rank << "/" << size
		<< " on " << hostname << std::endl;

	MPI_Finalize();

	return 0;
}

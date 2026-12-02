#include <cstdlib>
#include <fstream>
#include <omp.h>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 4) return 1;

    int n = atoi(argv[1]);
    if (n <= 0) return 1;

    int p = atoi(argv[3]);
    if (p <= 0) return 1;

    long long sum = 0;
    int k = 0;
    volatile long long check = 0;
    double start = omp_get_wtime();
    double elapsed;

    do {
        sum = 0;

        #pragma omp parallel for num_threads(p) schedule(dynamic) reduction(+:sum)
        for (int i = 0; i < n; i++) {
            int count = 20;
            if (i < n / 4) count = 2000;

            long long local = 0;
            for (int j = 0; j < count; j++) {
                local += (i + j) % 100;
            }
            sum += local;
        }

        check = sum;
        k++;
        elapsed = omp_get_wtime() - start;
    } while (elapsed < 0.2);

    (void)check;
    ofstream out(argv[2]);
    out.precision(12);
    out << sum << endl << elapsed / k << endl;
    return out ? 0 : 1;
}

#include <cstdlib>
#include <fstream>
#include <vector>
#include <omp.h>

using namespace std;

int main(int argc, char* argv[]) {
    ifstream f(argv[1]);
    int n = 0;
    f >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        f >> a[i];
    }

    int p = atoi(argv[3]);
    if (p <= 0) return 1;

    long long sum = 0;
    int k = 0;
    double start = omp_get_wtime();
    double elapsed;

    do {
        sum = 0;

        #pragma omp parallel for num_threads(p) schedule(static)
        for (int i = 0; i < n; i++) {
            #pragma omp critical
            {
                sum += a[i];
            }
        }

        k++;
        elapsed = omp_get_wtime() - start;
    } while (elapsed < 0.2);

    ofstream out(argv[2]);
    out.precision(12);
    out << sum << endl << elapsed / k << endl;
    return 0;
}

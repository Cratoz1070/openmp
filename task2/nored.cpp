#include <cstdlib>
#include <sstream>
#include <fstream>
#include <vector>
#include <omp.h>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 4) {
        return 1;
    }

    ifstream f(argv[1]);
    int n = 0;
    f >> n;
    if (!f || n <= 0) return 1;
    vector<int> a(n);
    vector<int> b(n);

    for (int i = 0; i < n; i++) {
        f >> a[i];
    }
    for (int i = 0; i < n; i++) {
        f >> b[i];
    }

    if (!f) return 1;

    istringstream threads(argv[3]);
    int p = 0;
    char extra;
    if (!(threads >> p) || p <= 0 || (threads >> extra)) return 1;
    long long sum = 0;
    int k = 0;
    double start = omp_get_wtime();
    double elapsed;
    volatile long long check = 0;

    do {
        sum = 0;

        #pragma omp parallel num_threads(p) shared(sum)
        {
            long long local = 0;

            #pragma omp for nowait
            for (int i = 0; i < n; i++) {
                local += a[i] * b[i];
            }

            #pragma omp critical
            {
                sum += local;
            }
        }

        check = sum;
        k++;
        elapsed = omp_get_wtime() - start;
    } while (elapsed < 0.05);

    (void)check;
    double t = elapsed / k;
    ofstream out(argv[2]);
    out << sum << endl << t << endl;

    return out ? 0 : 1;
}

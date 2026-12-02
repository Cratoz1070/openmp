#include <cstdlib>
#include <sstream>
#include <cmath>
#include <fstream>
#include <omp.h>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 4) {
        return 1;
    }

    ifstream f(argv[1]);
    int n = 0;
    double a = 0, b = 0;
    f >> n >> a >> b;
    if (!f || n <= 0 || !isfinite(a) || !isfinite(b) || !isfinite(b - a)) return 1;

    istringstream threads(argv[3]);
    int p = 0;
    char extra;
    if (!(threads >> p) || p <= 0 || (threads >> extra)) return 1;
    double h = (b - a) / n;
    double sum = 0;
    double result = 0;
    int k = 0;
    double start = omp_get_wtime();
    double elapsed;
    volatile double check = 0;

    do {
        sum = 0;

        #pragma omp parallel num_threads(p) shared(sum)
        {
            double local = 0;

            #pragma omp for nowait
            for (int i = 0; i < n; i++) {
                double x = a + i * h;
                local += x * x;
            }

            #pragma omp critical
            {
                sum += local;
            }
        }

        result = sum * h;
        check = result;
        k++;
        elapsed = omp_get_wtime() - start;
    } while (elapsed < 0.05);

    (void)check;
    double t = elapsed / k;
    ofstream out(argv[2]);
    out.precision(15);
    out << result << endl << t << endl;

    return out ? 0 : 1;
}

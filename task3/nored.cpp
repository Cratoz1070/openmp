#include <sstream>
#include <fstream>
#include <omp.h>

using namespace std;

int main(int argc, char* argv[]) {
    ifstream f(argv[1]);
    int n = 0;
    double a = 0, b = 0;
    f >> n >> a >> b;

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
        k++;
        elapsed = omp_get_wtime() - start;
    } while (elapsed < 0.05);

    double t = elapsed / k;
    ofstream out(argv[2]);
    out.precision(15);
    out << result << endl << t << endl;

    return 0;
}

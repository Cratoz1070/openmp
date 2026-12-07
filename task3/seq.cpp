#include <fstream>
#include <omp.h>

using namespace std;

int main(int argc, char* argv[]) {
    ifstream f(argv[1]);
    int n = 0;
    double a = 0, b = 0;
    f >> n >> a >> b;

    double h = (b - a) / n;
    double sum = 0;
    double result = 0;
    int k = 0;
    double start = omp_get_wtime();
    double elapsed;

    do {
        sum = 0;

        for (int i = 0; i < n; i++) {
            double x = a + i * h;
            sum += x * x;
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

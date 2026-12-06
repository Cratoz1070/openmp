#include <fstream>
#include <vector>
#include <omp.h>

using namespace std;

int main(int argc, char* argv[]) {
    ifstream f(argv[1]);
    int n = 0;
    f >> n;
    vector<int> a(n);
    vector<int> b(n);

    for (int i = 0; i < n; i++) {
        f >> a[i];
    }
    for (int i = 0; i < n; i++) {
        f >> b[i];
    }

    long long sum = 0;
    int k = 0;
    double start = omp_get_wtime();
    double elapsed;

    do {
        sum = 0;
        for (int i = 0; i < n; i++) {
            sum += a[i] * b[i];
        }
        k++;
        elapsed = omp_get_wtime() - start;
    } while (elapsed < 0.05);

    double t = elapsed / k;
    ofstream out(argv[2]);
    out << sum << endl << t << endl;

    return 0;
}

#include <fstream>
#include <vector>
#include <omp.h>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 3) return 1;

    ifstream header(argv[1]);
    int m = 0, n = 0;
    header >> m >> n;
    if (!header || m <= 0 || n <= 0) return 1;
    header.close();

    vector<int> a(n), b(n);
    vector<long long> result(m);
    int k = 0;
    double start = omp_get_wtime();
    double elapsed;

    do {
        ifstream f(argv[1]);
        int pairs, size;
        f >> pairs >> size;
        if (!f || pairs != m || size != n) return 1;

        for (int pair = 0; pair < m; pair++) {
            for (int i = 0; i < n; i++) f >> a[i];
            for (int i = 0; i < n; i++) f >> b[i];
            if (!f) return 1;

            long long sum = 0;
            for (int i = 0; i < n; i++) {
                sum += 1LL * a[i] * b[i];
            }
            result[pair] = sum;
        }
        f.close();
        k++;
        elapsed = omp_get_wtime() - start;
    } while (elapsed < 0.2);

    ofstream out(argv[2]);
    out.precision(12);
    out << m << endl;
    for (long long sum : result) out << sum << endl;
    out << elapsed / k << endl;
    return out ? 0 : 1;
}

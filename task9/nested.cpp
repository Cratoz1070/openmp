#include <climits>
#include <cstdlib>
#include <fstream>
#include <vector>
#include <omp.h>

using namespace std;

int main(int argc, char* argv[]) {
    ifstream f(argv[1]);
    int n = 0;
    f >> n;
    vector<vector<int>> a(n, vector<int>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) f >> a[i][j];
    }

    int p = atoi(argv[3]);
    if (p <= 0) return 1;
    omp_set_dynamic(0);

    int q = atoi(argv[4]);
    if (q <= 0) return 1;
    omp_set_max_active_levels(2);

    int result = INT_MIN;
    int k = 0;
    double start = omp_get_wtime();
    double elapsed;

    do {
        result = INT_MIN;

        #pragma omp parallel for num_threads(p) reduction(max:result)
        for (int i = 0; i < n; i++) {
            int mn = INT_MAX;

            #pragma omp parallel for num_threads(q) reduction(min:mn)
            for (int j = 0; j < n; j++) {
                if (a[i][j] < mn) mn = a[i][j];
            }
            if (mn > result) result = mn;
        }

        k++;
        elapsed = omp_get_wtime() - start;
    } while (elapsed < 0.2);

    ofstream out(argv[2]);
    out.precision(12);
    out << result << endl << elapsed / k << endl;
    return 0;
}

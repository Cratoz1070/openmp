#include <algorithm>
#include <climits>
#include <cstdlib>
#include <fstream>
#include <vector>
#include <omp.h>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 4) return 1;

    ifstream f(argv[1]);
    int n = 0, type = 0;
    f >> n >> type;
    if (!f || n <= 0 || (type != 1 && type != 2)) return 1;

    int p = atoi(argv[3]);
    if (p <= 0) return 1;

    vector<vector<int>> a(n, vector<int>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            f >> a[i][j];
        }
    }
    if (!f) return 1;

    int result = INT_MIN;
    int k = 0;
    volatile int check = 0;
    double start = omp_get_wtime();
    double elapsed;

    do {
        result = INT_MIN;

        #pragma omp parallel for num_threads(p) schedule(dynamic) reduction(max:result)
        for (int i = 0; i < n; i++) {
            int left = 0;
            int right = i;
            if (type == 2) {
                left = max(0, i - 5);
                right = min(n - 1, i + 5);
            }

            int mn = a[i][left];
            for (int j = left + 1; j <= right; j++) {
                if (a[i][j] < mn) mn = a[i][j];
            }
            if ((left > 0 || right < n - 1) && mn > 0) mn = 0;
            if (mn > result) result = mn;
        }

        check = result;
        k++;
        elapsed = omp_get_wtime() - start;
    } while (elapsed < 0.2);

    (void)check;
    ofstream out(argv[2]);
    out.precision(12);
    out << result << endl << elapsed / k << endl;
    return out ? 0 : 1;
}


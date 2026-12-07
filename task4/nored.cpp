#include <climits>
#include <sstream>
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
        for (int j = 0; j < n; j++) {
            f >> a[i][j];
        }
    }

    istringstream threads(argv[3]);
    int p = 0;
    char extra;
    if (!(threads >> p) || p <= 0 || (threads >> extra)) return 1;
    int result = INT_MIN;
    int k = 0;
    double start = omp_get_wtime();
    double elapsed;

    do {
        result = INT_MIN;

        #pragma omp parallel num_threads(p) shared(result)
        {
            int local = INT_MIN;

            #pragma omp for nowait
            for (int i = 0; i < n; i++) {
                int mn = a[i][0];

                for (int j = 1; j < n; j++) {
                    if (a[i][j] < mn) mn = a[i][j];
                }

                if (mn > local) local = mn;
            }

            #pragma omp critical
            {
                if (local > result) result = local;
            }
        }

        k++;
        elapsed = omp_get_wtime() - start;
    } while (elapsed < 0.05);

    double t = elapsed / k;
    ofstream out(argv[2]);
    out << result << endl << t << endl;

    return 0;
}

#include <cstdlib>
#include <fstream>
#include <vector>
#include <omp.h>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc < 4) return 1;
    int p = atoi(argv[3]);
    if (p <= 0) return 1;

    ifstream header(argv[1]);
    int m = 0, n = 0;
    header >> m >> n;
    if (!header || m <= 0 || n <= 0) return 1;
    header.close();

    vector<vector<int>> a(2, vector<int>(n));
    vector<vector<int>> b(2, vector<int>(n));
    vector<long long> result(m);
    bool ready[2] = {false, false};
    omp_lock_t lock[2];
    omp_init_lock(&lock[0]);
    omp_init_lock(&lock[1]);
    bool bad = false;
    int k = 0;
    double start = omp_get_wtime();
    double elapsed;

    do {
        ifstream f(argv[1]);
        int pairs, size;
        f >> pairs >> size;
        if (!f || pairs != m || size != n) {
            bad = true;
            break;
        }

        #pragma omp parallel num_threads(p)
        {
            if (omp_get_num_threads() == 1) {
                for (int pair = 0; pair < m; pair++) {
                    for (int i = 0; i < n; i++) f >> a[0][i];
                    for (int i = 0; i < n; i++) f >> b[0][i];
                    if (!f) bad = true;

                    long long sum = 0;
                    for (int i = 0; i < n; i++) {
                        sum += 1LL * a[0][i] * b[0][i];
                    }
                    result[pair] = sum;
                }
            } else {
                #pragma omp sections
                {
                    #pragma omp section
                    {
                        for (int pair = 0; pair < m; pair++) {
                            int slot = pair % 2;
                            bool done = false;
                            while (!done) {
                                omp_set_lock(&lock[slot]);
                                if (!ready[slot]) {
                                    for (int i = 0; i < n; i++) f >> a[slot][i];
                                    for (int i = 0; i < n; i++) f >> b[slot][i];
                                    if (!f) bad = true;
                                    ready[slot] = true;
                                    done = true;
                                }
                                omp_unset_lock(&lock[slot]);
                            }
                        }
                    }

                    #pragma omp section
                    {
                        for (int pair = 0; pair < m; pair++) {
                            int slot = pair % 2;
                            bool done = false;
                            while (!done) {
                                omp_set_lock(&lock[slot]);
                                if (ready[slot]) {
                                    long long sum = 0;
                                    for (int i = 0; i < n; i++) {
                                        sum += 1LL * a[slot][i] * b[slot][i];
                                    }
                                    result[pair] = sum;
                                    ready[slot] = false;
                                    done = true;
                                }
                                omp_unset_lock(&lock[slot]);
                            }
                        }
                    }
                }
            }
        }
        f.close();
        if (bad) break;
        k++;
        elapsed = omp_get_wtime() - start;
    } while (elapsed < 0.2);

    omp_destroy_lock(&lock[0]);
    omp_destroy_lock(&lock[1]);
    if (bad) return 1;

    ofstream out(argv[2]);
    out.precision(12);
    out << m << endl;
    for (long long sum : result) out << sum << endl;
    out << elapsed / k << endl;
    return out ? 0 : 1;
}

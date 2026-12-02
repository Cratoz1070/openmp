#include <fstream>
#include <iostream>
#include <omp.h>

using namespace std;

int main() {
    omp_set_dynamic(0);
    omp_set_max_active_levels(2);
    int outer = 0, inner = 0, level = 0;

    #pragma omp parallel num_threads(2)
    {
        #pragma omp single
        {
            outer = omp_get_num_threads();
            #pragma omp parallel num_threads(2)
            {
                #pragma omp single
                {
                    inner = omp_get_num_threads();
                    level = omp_get_active_level();
                }
            }
        }
    }

    cout << "g++: " << __VERSION__ << endl;
    cout << "_OPENMP: " << _OPENMP << endl;
    cout << "Outer: " << outer << ", inner: " << inner << ", active levels: " << level << endl;

    ofstream out("check.txt");
    out << "g++ " << __VERSION__ << endl;
    out << "_OPENMP " << _OPENMP << endl;
    out << "Logical processors " << omp_get_num_procs() << endl;
    out << "Outer " << outer << ", inner " << inner << ", active levels " << level << endl;
    return outer == 2 && inner == 2 && level == 2 ? 0 : 1;
}

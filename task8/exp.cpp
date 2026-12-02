#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    int sizes[] = {10000, 100000, 500000};
    int threads[] = {1, 2, 4, 6, 12, 24};
    int m = 8;
    ofstream csv("results.csv");
    csv.precision(12);
    csv << "size,pairs,threads,seq,sections,speedup" << endl;

    for (int n : sizes) {
        ofstream data("data.txt");
        data << m << ' ' << n << endl;
        srand(1);
        for (int pair = 0; pair < m; pair++) {
            for (int i = 0; i < n; i++) data << rand() % 100 << ' ';
            data << endl;
            for (int i = 0; i < n; i++) data << rand() % 100 << ' ';
            data << endl;
        }
        data.close();

        if (system(".\\seq.exe data.txt seq.txt") != 0) return 1;

        for (int p : threads) {
            cout << "Длина " << n << ", пары " << m << ", потоки " << p << endl;
            string cmd = ".\\sections.exe data.txt sections.txt " + to_string(p);
            if (system(cmd.c_str()) != 0) return 1;

            ifstream seq("seq.txt"), sections("sections.txt");
            int m1, m2;
            seq >> m1;
            sections >> m2;
            if (!seq || !sections || m1 != m || m2 != m) return 1;
            for (int i = 0; i < m; i++) {
                long long s1, s2;
                seq >> s1;
                sections >> s2;
                if (!seq || !sections || s1 != s2) {
                    cerr << "Результаты не совпадают" << endl;
                    return 1;
                }
            }
            double t1, t2;
            seq >> t1;
            sections >> t2;
            if (!seq || !sections || t1 <= 0 || t2 <= 0) return 1;
            csv << n << ',' << m << ',' << p << ',' << t1 << ',' << t2
                << ',' << t1 / t2 << endl;
        }
    }
    cout << "Готово: results.csv" << endl;
    return 0;
}

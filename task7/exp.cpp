#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    int sizes[] = {10000, 50000, 100000};
    int threads[] = {1, 2, 4, 6, 12, 24};
    string modes[] = {"red", "atomic", "critical", "lock"};
    ofstream csv("results.csv");
    csv.precision(12);
    csv << "size,threads,seq,red,atomic,critical,lock,red_speedup,atomic_speedup,critical_speedup,lock_speedup" << endl;

    for (int n : sizes) {
        ofstream data("data.txt");
        data << n << endl;
        srand(1);
        for (int i = 0; i < n; i++) {
            data << rand() % 100 << ' ';
        }
        data.close();

        if (system(".\\seq.exe data.txt seq.txt") != 0) return 1;
        ifstream base("seq.txt");
        long long expected;
        double seq;
        base >> expected >> seq;
        if (!base || seq <= 0) return 1;

        for (int p : threads) {
            cout << "Размер " << n << ", потоки " << p << endl;
            double t[4] = {};
            for (int i = 0; i < 4; i++) {
                string cmd = ".\\" + modes[i] + ".exe data.txt "
                    + modes[i] + ".txt " + to_string(p);
                if (system(cmd.c_str()) != 0) return 1;

                ifstream f(modes[i] + ".txt");
                long long sum;
                f >> sum >> t[i];
                if (!f || t[i] <= 0 || sum != expected) {
                    cerr << "Ошибка результата или времени" << endl;
                    return 1;
                }
            }
            csv << n << ',' << p << ',' << seq;
            for (int i = 0; i < 4; i++) {
                csv << ',' << t[i];
            }
            for (int i = 0; i < 4; i++) {
                csv << ',' << seq / t[i];
            }
            csv << endl;
        }
    }
    cout << "Готово: results.csv" << endl;
    return 0;
}

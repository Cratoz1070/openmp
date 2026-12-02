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
    string modes[] = {"static", "dynamic", "guided"};
    ofstream csv("results.csv");
    csv.precision(12);
    csv << "size,threads,seq,static,dynamic,guided,static_speedup,dynamic_speedup,guided_speedup" << endl;

    for (int n : sizes) {
        string cmd = ".\\seq.exe " + to_string(n) + " seq.txt";
        if (system(cmd.c_str()) != 0) return 1;
        ifstream base("seq.txt");
        long long expected;
        double seq;
        base >> expected >> seq;
        if (!base || seq <= 0) return 1;

        for (int p : threads) {
            cout << "Итерации " << n << ", потоки " << p << endl;
            double t[3] = {};
            for (int i = 0; i < 3; i++) {
                cmd = ".\\" + modes[i] + ".exe " + to_string(n)
                    + " " + modes[i] + ".txt " + to_string(p);
                if (system(cmd.c_str()) != 0) return 1;

                ifstream f(modes[i] + ".txt");
                long long sum;
                f >> sum >> t[i];
                if (!f || t[i] <= 0 || sum != expected) {
                    cerr << "Ошибка результата или времени" << endl;
                    return 1;
                }
            }
            csv << n << ',' << p << ',' << seq << ',' << t[0] << ',' << t[1] << ',' << t[2]
                << ',' << seq / t[0] << ',' << seq / t[1] << ',' << seq / t[2] << endl;
        }
    }
    cout << "Готово: results.csv" << endl;
    return 0;
}

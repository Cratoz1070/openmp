#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    int sizes[] = {500, 1000, 2000};
    int threads[] = {1, 2, 4, 6, 12, 24};
    string modes[] = {"static", "dynamic", "guided"};
    ofstream csv("results.csv");
    csv.precision(12);
    csv << "type,size,threads,seq,static,dynamic,guided,static_speedup,dynamic_speedup,guided_speedup" << endl;

    for (int type = 1; type <= 2; type++) {
        for (int n : sizes) {
            srand(1);
            ofstream f("data.txt");
            f << n << ' ' << type << endl;
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    int value = 0;
                    if ((type == 1 && j <= i) || (type == 2 && abs(i - j) <= 5)) {
                        value = rand() % 10000;
                    }
                    f << value << ' ';
                }
                f << endl;
            }
            f.close();

            if (system(".\\seq.exe data.txt seq.txt") != 0) return 1;
            ifstream base("seq.txt");
            int expected;
            double seq;
            base >> expected >> seq;
            if (!base || seq <= 0) return 1;

            for (int p : threads) {
                cout << "Тип " << type << ", размер " << n << ", потоки " << p << endl;
                double t[3] = {};
                for (int i = 0; i < 3; i++) {
                    string cmd = ".\\" + modes[i] + ".exe data.txt " + modes[i] + ".txt " + to_string(p);
                    if (system(cmd.c_str()) != 0) return 1;
                    ifstream r(modes[i] + ".txt");
                    int result;
                    r >> result >> t[i];
                    if (!r || t[i] <= 0 || result != expected) {
                        cerr << "Ошибка результата или времени" << endl;
                        return 1;
                    }
                }
                csv << (type == 1 ? "triangle" : "band") << ',' << n << ',' << p
                    << ',' << seq << ',' << t[0] << ',' << t[1] << ',' << t[2]
                    << ',' << seq / t[0] << ',' << seq / t[1] << ',' << seq / t[2] << endl;
            }
        }
    }
    cout << "Готово: results.csv" << endl;
}

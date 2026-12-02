#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

void read(string name, int& result, double& t) {
    ifstream f(name);
    f >> result >> t;
    if (!f || t <= 0) {
        cerr << "Ошибка чтения " << name << endl;
        exit(1);
    }
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    if (system(".\\check.exe") != 0) return 1;

    int sizes[] = {100, 300, 600};
    int outer[] = {1, 1, 2, 2, 3, 4};
    int inner[] = {1, 2, 2, 3, 4, 6};
    ofstream csv("results.csv");
    csv.precision(12);
    csv << "size,outer,inner,threads,seq,par,nested,par_speedup,nested_speedup" << endl;

    for (int n : sizes) {
        ofstream data("data.txt");
        data << n << endl;
        srand(1);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) data << rand() % 10000 << ' ';
            data << endl;
        }
        data.close();

        if (system(".\\seq.exe data.txt seq.txt") != 0) return 1;
        int r1;
        double t1;
        read("seq.txt", r1, t1);

        for (int i = 0; i < 6; i++) {
            int p = outer[i], q = inner[i];
            cout << "Размер " << n << ", внешние " << p << ", внутренние " << q << endl;
            string cmd = ".\\par.exe data.txt par.txt " + to_string(p * q);
            if (system(cmd.c_str()) != 0) return 1;
            cmd = ".\\nested.exe data.txt nested.txt " + to_string(p) + " " + to_string(q);
            if (system(cmd.c_str()) != 0) return 1;

            int r2, r3;
            double t2, t3;
            read("par.txt", r2, t2);
            read("nested.txt", r3, t3);
            if (r1 != r2 || r1 != r3) {
                cerr << "Результаты не совпадают" << endl;
                return 1;
            }
            csv << n << ',' << p << ',' << q << ',' << p * q
                << ',' << t1 << ',' << t2 << ',' << t3
                << ',' << t1 / t2 << ',' << t1 / t3 << endl;
        }
    }
    cout << "Готово: results.csv" << endl;
    return 0;
}

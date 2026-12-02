#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    int n, p;
    cout << "Размер массива: ";
    cin >> n;
    cout << "Количество потоков: ";
    cin >> p;
    if (!cin || n <= 0 || p <= 0) return 1;

    ofstream data("data.txt");
    data << n << endl;
    srand(1);
    for (int i = 0; i < n; i++) {
        data << rand() % 100 << ' ';
    }
    data.close();

    string modes[] = {"seq", "red", "atomic", "critical", "lock"};
    long long expected = 0;
    double base = 0;
    for (string mode : modes) {
        string cmd = ".\\" + mode + ".exe data.txt " + mode + ".txt";
        if (mode != "seq") cmd += " " + to_string(p);
        if (system(cmd.c_str()) != 0) return 1;

        ifstream f(mode + ".txt");
        long long sum;
        double t;
        f >> sum >> t;
        if (!f || t <= 0) return 1;
        if (mode == "seq") {
            expected = sum;
            base = t;
        }
        if (sum != expected) {
            cerr << "Результаты не совпадают" << endl;
            return 1;
        }
        cout << mode << ": сумма " << sum << ", время " << t
             << " с, ускорение " << base / t << endl;
    }
    return 0;
}

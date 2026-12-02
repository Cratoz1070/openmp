#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    int n, p, type;
    cout << "Размер матрицы: ";
    cin >> n;
    cout << "Потоки: ";
    cin >> p;
    cout << "Тип (1 - треугольная, 2 - ленточная): ";
    cin >> type;
    if (!cin || n <= 0 || p <= 0 || (type != 1 && type != 2)) return 1;

    ofstream f("data.txt");
    f << n << ' ' << type << endl;
    srand(1);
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

    cout << (type == 1 ? "Треугольная матрица" : "Ленточная матрица") << endl;
    string modes[] = {"seq", "static", "dynamic", "guided"};
    int expected = 0;
    double base = 0;
    for (string mode : modes) {
        string cmd = ".\\" + mode + ".exe data.txt " + mode + ".txt";
        if (mode != "seq") cmd += " " + to_string(p);
        if (system(cmd.c_str()) != 0) return 1;

        ifstream r(mode + ".txt");
        int result;
        double t;
        r >> result >> t;
        if (!r || t <= 0) return 1;
        if (mode == "seq") {
            expected = result;
            base = t;
        }
        if (result != expected) {
            cerr << "Результаты не совпадают" << endl;
            return 1;
        }
        cout << mode << ": результат " << result << ", время " << t
             << " с, ускорение " << base / t << endl;
    }
}

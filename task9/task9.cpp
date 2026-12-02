#include <climits>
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
    if (system(".\\check.exe") != 0) {
        cerr << "Вложенные команды 2 x 2 недоступны" << endl;
        return 1;
    }

    int n, p, q;
    cout << "Размер матрицы: ";
    cin >> n;
    cout << "Внешние потоки: ";
    cin >> p;
    cout << "Внутренние потоки: ";
    cin >> q;
    if (!cin || n <= 0 || p <= 0 || q <= 0 || p > INT_MAX / q) return 1;

    ofstream data("data.txt");
    data << n << endl;
    srand(1);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) data << rand() % 10000 << ' ';
        data << endl;
    }
    data.close();

    if (system(".\\seq.exe data.txt seq.txt") != 0) return 1;
    string cmd = ".\\par.exe data.txt par.txt " + to_string(p * q);
    if (system(cmd.c_str()) != 0) return 1;
    cmd = ".\\nested.exe data.txt nested.txt " + to_string(p) + " " + to_string(q);
    if (system(cmd.c_str()) != 0) return 1;

    int r1, r2, r3;
    double t1, t2, t3;
    read("seq.txt", r1, t1);
    read("par.txt", r2, t2);
    read("nested.txt", r3, t3);
    if (r1 != r2 || r1 != r3) {
        cerr << "Результаты не совпадают" << endl;
        return 1;
    }

    cout << "Максимум среди минимумов строк: " << r1 << endl;
    cout << "Последовательно: " << t1 << " с" << endl;
    cout << "По строкам (" << p * q << " потоков): " << t2 << " с, ускорение " << t1 / t2 << endl;
    cout << "Вложенно (" << p << " x " << q << "): " << t3 << " с, ускорение " << t1 / t3 << endl;
    return 0;
}

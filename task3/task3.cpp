#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

void read(string name, double& result, double& t) {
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

    int n = 0;
    int p = 0;

    cout << "Количество прямоугольников: ";
    cin >> n;
    cout << "Количество потоков: ";
    cin >> p;

    if (!cin || n <= 0 || p <= 0) {
        cerr << "Введите положительные числа" << endl;
        return 1;
    }

    ofstream f("data.txt");
    if (!f) {
        cerr << "Не удалось создать data.txt" << endl;
        return 1;
    }
    f << n << endl;
    f << 0.0 << ' ' << 1.0 << endl;
    f.close();
    if (!f) {
        cerr << "Ошибка записи data.txt" << endl;
        return 1;
    }

    int c1 = system(".\\seq.exe data.txt seq.txt");
    int c2 = system((".\\red.exe data.txt red.txt " + to_string(p)).c_str());
    int c3 = system((".\\nored.exe data.txt nored.txt " + to_string(p)).c_str());

    if (c1 != 0 || c2 != 0 || c3 != 0) {
        cerr << "Ошибка запуска программ" << endl;
        return 1;
    }

    double y1, y2, y3;
    double t1, t2, t3;

    read("seq.txt", y1, t1);
    read("red.txt", y2, t2);
    read("nored.txt", y3, t3);

    if (fabs(y1 - y2) > 0.000000001 || fabs(y1 - y3) > 0.000000001) {
        cerr << "Результаты не совпадают" << endl;
        return 1;
    }

    cout << endl;
    cout << "Интеграл x^2 на [0, 1]: " << y1 << endl;
    cout << "Точное значение: " << 1.0 / 3.0 << endl;
    cout << "Последовательно: " << t1 << " с" << endl;
    cout << "С редукцией: " << t2 << " с" << endl;
    cout << "Без редукции: " << t3 << " с" << endl;

    return 0;
}

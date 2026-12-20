#include <iostream>
using namespace std;

int main()
{
    // Задача Begin29: вирішити лінійне рівняння Ax + B = 0 (A != 0)
    cout << "=== Task Begin29 ===" << endl;
    // декларація змінних дійсного типу
    double A, B, x;
    // введення коефіцієнтів рівняння
    cout << "Enter coefficient A (A != 0): ";
    cin >> A;
    cout << "Enter coefficient B: ";
    cin >> B;
    // розрахунок кореня рівняння x = -B / A
    x = -B / A;
    // вивід результату
    cout << "Solution x = " << x << endl << endl;

    // Задача Begin27: відстань між двома автомобілями, що віддаляються один від одного
    cout << "=== Task Begin27 ===" << endl;
    // декларація змінних дійсного типу
    double V1, V2, S, T, S_total, S_final;
    // введення швидкостей, початкової відстані та часу руху
    cout << "Enter speed of first car V1 (km/h): ";
    cin >> V1;
    cout << "Enter speed of second car V2 (km/h): ";
    cin >> V2;
    cout << "Enter initial distance S (km): ";
    cin >> S;
    cout << "Enter time T (hours): ";
    cin >> T;
    // розрахунок загального шляху та кінцевої відстані між автомобілями
    S_total = T * (V1 + V2);
    S_final = S + S_total;
    // вивід результату
    cout << "Distance between cars after T hours: " << S_final << " km" << endl << endl;

    // Задача Begin7: довжина кола L і площа круга S заданого радіуса R
    cout << "=== Task Begin7 ===" << endl;
    // оголошення константи PI та змінних дійсного типу
    const double PI = 3.14;
    double R, L, S_circle;
    // введення радіуса кола
    cout << "Enter radius R: ";
    cin >> R;
    // розрахунок довжини кола та площі круга
    L = 2 * PI * R;
    S_circle = PI * R * R;
    // вивід результатів
    cout << "Circumference L = " << L << endl;
    cout << "Circle area S = " << S_circle << endl;

    return 0;
}

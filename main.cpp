#include <iostream>
#include <cmath>    // підключення математичних функцій (log, sin, cos, sqrt, fabs, pow)
#include <iomanip>  // форматування виведення дійсних чисел

using namespace std;

int main()
{
    // === Завдання 1. Integer34 ===
    // Дано кількість днів з початку «місячного» року.
    // Визначити поточний номер місяця і день (вважати, що в місяці 28 днів).
    cout << "=== Task 1. Integer34 ===" << endl;
    int total_days;        // кількість днів з початку року (1..365)
    int month, day;        // номер місяця і номер дня у місяці
    cout << "Enter number of days since start of lunar year (total_days >= 1): ";
    cin >> total_days;
    // обчислення номера місяця і дня (1-індексація, 28 днів у місяці)
    month = (total_days - 1) / 28 + 1;
    day = (total_days - 1) % 28 + 1;
    cout << "Month number: " << month << endl;
    cout << "Day of month: " << day << endl << endl;

    // === Завдання 2. Boolean42 ===
    // Дано точку з координатами (x, y) і радіус R.
    // Перевірити істинність висловлювання:
    // «Точка (x, y) лежить всередині кола радіусом R з центром у початку координат».
    cout << "=== Task 2. Boolean42 ===" << endl;
    double x, y, R;        // координати точки та радіус кола
    cout << "Enter point coordinates x y: ";
    cin >> x >> y;
    cout << "Enter circle radius R (R > 0): ";
    cin >> R;
    // логічний вираз: відстань у квадраті менша за квадрат радіуса
    bool is_inside = (x * x + y * y) < (R * R);
    cout << "Point is strictly inside the circle: " << boolalpha << is_inside
         << " (" << static_cast<int>(is_inside) << ")" << endl << endl;

    // === Завдання 3. Math Expression 16 ===
    // y = log^3(2x + cos(37)) / (sin^3(x^2) + sqrt(|1 - 2cos(x) + cos(2x)|))
    cout << "=== Task 3. Expression 16 ===" << endl;
    const double PI = 3.14159265358979323846; // константа числа пі
    (void)PI; // число cos(37) у формулі задано без значка градуса (в радіанах)
    double arg_x, num, denom, res_y;
    cout << "Enter real argument x (2*x + cos(37) > 0): ";
    cin >> arg_x;
    // обчислення чисельника: ln^3(2x + cos(37))
    num = pow(log(2.0 * arg_x + cos(37.0)), 3);
    // обчислення знаменника: sin^3(x^2) + sqrt(|1 - 2cos(x) + cos(2x)|)
    denom = pow(sin(arg_x * arg_x), 3) + sqrt(fabs(1.0 - 2.0 * cos(arg_x) + cos(2.0 * arg_x)));
    // підсумкове значення функції y
    res_y = num / denom;
    cout << fixed << setprecision(6);
    cout << "PI constant = " << PI << endl;
    cout << "Numerator   = " << num << endl;
    cout << "Denominator = " << denom << endl;
    cout << "Result y    = " << res_y << endl;

    return 0;
}

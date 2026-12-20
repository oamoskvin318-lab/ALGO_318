#include <iostream>
#include <cmath>    // для fabs
#include <iomanip>  // для setprecision
#include <limits>   // для очищення буфера cin

using namespace std;

// Декларація процедур (void-функцій без параметрів) для кожного завдання
void task_if20();   // Завдання 1.1: If20
void task_if8();    // Завдання 1.2: If8
void task_geom7();  // Завдання 2: геометрична область, варіант 7

// Допоміжна функція для очищення некоректного введення
void clear_input()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main()
{
    int menu;
    // Організація меню вибору завдання через інструкцію switch
    cout << "=== Lab Work 3 (Moskvin Oleksandr, gr. 318) ===" << endl;
    cout << "1 - Task 1.1: If20 (closer point to A)" << endl;
    cout << "2 - Task 1.2: If8 (larger then smaller)" << endl;
    cout << "3 - Task 2:   Geom7 (point in dark green region)" << endl;
    cout << "Choose task (1-3): ";
    cin >> menu;

    if (cin.fail())
    {
        clear_input();
        cout << "Error: menu item must be an integer (1, 2 or 3)!" << endl;
        return 1;
    }

    switch (menu)
    {
        case 1: task_if20();  break; // Завдання If20
        case 2: task_if8();   break; // Завдання If8
        case 3: task_geom7(); break; // Завдання Geom7
        default:
            cout << "Wrong task number! Enter 1, 2 or 3." << endl;
            break;
    }

    return 0;
}

// If20. На числовій осі розташовані три точки: A, B, C.
// Визначити, яка з двох точок (B або C) розташована ближче до A,
// і вивести цю точку та її відстань від точки A.
void task_if20()
{
    double A, B, C;
    cout << "\n--- Task If20 ---" << endl;
    cout << "Enter coordinates A B C: ";
    cin >> A >> B >> C;

    // Перевірка коректності введення
    if (cin.fail())
    {
        clear_input();
        cout << "Error: invalid numeric input!" << endl;
        return;
    }

    double distB = fabs(B - A); // відстань від A до B
    double distC = fabs(C - A); // відстань від A до C

    cout << fixed << setprecision(4);
    if (distB < distC)
    {
        cout << "Closer point is B = " << B << ", distance = " << distB << endl;
    }
    else if (distC < distB)
    {
        cout << "Closer point is C = " << C << ", distance = " << distC << endl;
    }
    else
    {
        cout << "Points B and C are equally close to A, distance = " << distB << endl;
    }
}

// If8. Дано два числа. Вивести спочатку більше, а потім менше з них.
void task_if8()
{
    double a, b;
    cout << "\n--- Task If8 ---" << endl;
    cout << "Enter two numbers a b: ";
    cin >> a >> b;

    // Перевірка коректності введення
    if (cin.fail())
    {
        clear_input();
        cout << "Error: invalid numeric input!" << endl;
        return;
    }

    if (a > b)
    {
        cout << "Larger: " << a << ", smaller: " << b << endl;
    }
    else if (b > a)
    {
        cout << "Larger: " << b << ", smaller: " << a << endl;
    }
    else
    {
        cout << "Numbers are equal: " << a << " and " << b << endl;
    }
}

// Geom7 (таблиця 2, фігура 7-10, темно-зелений колір).
// a - сторона квадрата, x in [-a/2; a/2], y in [-a; 0].
// Коло з центром (0; -a/2) і радіусом R = a/2.
// Діагональ: y = x - a/2. Верхній трикутник у II чверті: y <= x + a/2.
void task_geom7()
{
    double a, x, y;
    cout << "\n--- Task Geom7 (dark green region) ---" << endl;
    cout << "Enter square side a (a > 0): ";
    cin >> a;

    // Перевірка коректності сторони квадрата
    if (cin.fail() || a <= 0.0)
    {
        clear_input();
        cout << "Error: square side a must be a positive number!" << endl;
        return;
    }

    cout << "Enter point coordinates x y: ";
    cin >> x >> y;

    // Перевірка коректності координат
    if (cin.fail())
    {
        clear_input();
        cout << "Error: invalid coordinates!" << endl;
        return;
    }

    double h = a / 2.0;                         // півсторона квадрата і радіус кола
    double R2 = h * h;                          // квадрат радіуса вписаного кола
    double dist2 = x * x + (y + h) * (y + h);   // квадрат відстані до центру (0, -a/2)

    // 1) Ліва половина верхнього трикутника (II чверть)
    bool inTopLeftTri = (x >= -h && x <= 0.0 && y >= 0.0 && y <= x + h);
    // 2) Лівий верхній куток квадрата поза колом
    bool inSqTopLeft = (x >= -h && x <= 0.0 && y >= -h && y <= 0.0 && dist2 >= R2);
    // 3) Лівий нижній куток квадрата поза колом та нижче діагоналі y = x - a/2
    bool inSqBotLeft = (x >= -h && x <= 0.0 && y >= -a && y <= x - h && dist2 >= R2);
    // 4) Правий нижній куток квадрата поза колом
    bool inSqBotRight = (x >= 0.0 && x <= h && y >= -a && y <= -h && dist2 >= R2);

    if (inTopLeftTri || inSqTopLeft || inSqBotLeft || inSqBotRight)
    {
        cout << "Point (" << x << ", " << y << ") BELONGS to region 7 (dark green)." << endl;
    }
    else
    {
        cout << "Point (" << x << ", " << y << ") does NOT belong to region 7." << endl;
    }
}

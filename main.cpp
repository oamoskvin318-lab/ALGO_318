#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
#include <string>

using namespace std;

// === ОГОЛОШЕННЯ ФУНКЦІЙ ===
int read_int_in_range(const string &prompt, int min_v, int max_v);       // безпечне введення цілого
double read_double_in_range(const string &prompt, double min_v, double max_v); // безпечне введення дійсного
void task1_geom25();  // Завдання 1 (табл. 1 №25, помаранчева область)
void task2_series9(); // Завдання 2 (табл. 2 №9, непарний -> кожен 4-й елемент)
void task3_conv10();  // Завдання 3 (табл. 3 №10, дослідження збіжності ряду)

int main()
{
    int menu;
    // Багаторазове меню з циклом do-while
    do
    {
        cout << "\n=== Lab Work 5 (Moskvin Oleksandr, gr. 318) ===" << endl;
        cout << "1 - Task 1: Count points in region 25 (orange)" << endl;
        cout << "2 - Task 2: Finite series #9 (every 4th element)" << endl;
        cout << "3 - Task 3: Convergence of infinite series #10" << endl;
        cout << "0 - Exit" << endl;
        menu = read_int_in_range("Choose menu item (0-3): ", 0, 3);

        switch (menu)
        {
            case 1: task1_geom25();  break;
            case 2: task2_series9(); break;
            case 3: task3_conv10();  break;
            case 0: cout << "Exit program..." << endl; break;
            default: cout << "Wrong choice!" << endl; break;
        }
    } while (menu != 0);

    return 0;
}

// Функція безпечного введення цілого числа у діапазоні [min_v; max_v]
int read_int_in_range(const string &prompt, int min_v, int max_v)
{
    int value;
    while (true)
    {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < min_v || value > max_v)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: enter integer in [" << min_v << "; " << max_v << "]!" << endl;
        }
        else
        {
            return value;
        }
    }
}

// Функція безпечного введення дійсного числа у діапазоні [min_v; max_v]
double read_double_in_range(const string &prompt, double min_v, double max_v)
{
    double value;
    while (true)
    {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value < min_v || value > max_v)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: enter real number in [" << min_v << "; " << max_v << "]!" << endl;
        }
        else
        {
            return value;
        }
    }
}

// Завдання 1 (Таблиця 1, №25 — помаранчевий колір).
// Квадрат зі стороною a з центром у (0,0), коло радіуса r (a > 2r).
// Область 25 складається з двох частин:
//   1) III чверть всередині кола: x <= 0, y <= 0, x^2 + y^2 <= r^2
//   2) IV чверть у квадраті поза колом вище діагоналі y = -x:
//      0 <= x <= a/2, y <= 0, y >= -x, x^2 + y^2 >= r^2
void task1_geom25()
{
    cout << "\n--- Task 1: Geom25 (orange region) ---" << endl;
    double r = read_double_in_range("Enter circle radius r (0.1..100): ", 0.1, 100.0);
    double a = read_double_in_range("Enter square side a (a > 2*r): ", 2.0 * r + 0.0001, 500.0);
    int n = read_int_in_range("Enter number of points n (1..50): ", 1, 50);

    double h = a / 2.0;
    double r2 = r * r;
    int count_in = 0;

    for (int i = 1; i <= n; i++)
    {
        cout << "Point #" << i << ":" << endl;
        double x = read_double_in_range("  x = ", -1000.0, 1000.0);
        double y = read_double_in_range("  y = ", -1000.0, 1000.0);

        double d2 = x * x + y * y;
        bool partQ3 = (x <= 0.0 && y <= 0.0 && d2 <= r2);
        bool partQ4 = (x >= 0.0 && x <= h && y <= 0.0 && y >= -x && d2 >= r2);

        if (partQ3 || partQ4)
        {
            cout << "  -> IN region 25" << endl;
            count_in++;
        }
        else
        {
            cout << "  -> OUTSIDE region 25" << endl;
        }
    }

    cout << "Total points inside region 25: " << count_in << " of " << n << endl;
}

// Завдання 2 (Таблиця 2, №9 — непарний варіант -> виводимо кожен 4-й елемент).
// S = sum_{k=1..n} ( x^(1/k) * k * (-1)^k ) / x^(k-1),   1 <= x <= 5
void task2_series9()
{
    cout << "\n--- Task 2: Finite Series #9 ---" << endl;
    double x = read_double_in_range("Enter x in [1; 5]: ", 1.0, 5.0);
    int n = read_int_in_range("Enter natural n (1..100): ", 1, 100);

    double sum = 0.0;
    double x_pow = 1.0; // x^(k-1), при k=1 дорівнює x^0 = 1
    double sign = -1.0; // (-1)^k, при k=1 дорівнює -1

    cout << fixed << setprecision(8);
    cout << "Every 4th element:" << endl;
    for (int k = 1; k <= n; k++)
    {
        double root_k = pow(x, 1.0 / k);             // корінь k-го степеня з x
        double term = (root_k * k * sign) / x_pow;   // k-й член ряду
        sum += term;

        if (k % 4 == 0)
        {
            cout << "  k = " << setw(3) << k << " : u_k = " << term << endl;
        }

        x_pow *= x;
        sign = -sign;
    }

    cout << "Total sum S = " << sum << endl;
}

// Завдання 3 (Таблиця 3, №10).
// Дослідити ряд sum_{n=1..inf} (n! - 3^n) / n^n на збіжність/розбіжність.
// Для уникнення переповнення обчислюємо n!/n^n через lgamma та (3/n)^n безпосередньо.
void task3_conv10()
{
    cout << "\n--- Task 3: Infinite Series #10 ---" << endl;
    double e = read_double_in_range("Enter small threshold e (1e-20..1e-1): ", 1e-20, 1e-1);
    double g = read_double_in_range("Enter large threshold g (1e2..1e10): ", 1e2, 1e10);
    int M = read_int_in_range("Enter print step M (1..20): ", 1, 20);

    const int MAX_ITER = 200;
    int n = 1;
    double sum = 0.0;
    double u = 0.0;

    cout << fixed << setprecision(15);
    cout << "  n |                u_n |                 sum" << endl;
    cout << "----+--------------------+--------------------" << endl;

    while (n <= MAX_ITER)
    {
        // n!/n^n - (3/n)^n без переповнення навіть для великих n
        double fact_ratio = exp(lgamma(n + 1.0) - n * log(static_cast<double>(n)));
        double pow3_ratio = pow(3.0 / n, n);
        u = fact_ratio - pow3_ratio;
        sum += u;

        if (n % M == 0 || n == 1 || fabs(u) < e || fabs(u) > g)
        {
            cout << setw(3) << n << " | " << setw(18) << u << " | " << setw(18) << sum << endl;
        }

        if (fabs(u) < e || fabs(u) > g)
        {
            break;
        }
        n++;
    }

    if (fabs(u) < e)
    {
        cout << "Conclusion: |u_n| < e (" << e << ") at n = " << n
             << ". The series CONVERGES. Partial sum = " << sum << endl;
    }
    else if (fabs(u) > g)
    {
        cout << "Conclusion: |u_n| > g (" << g << ") at n = " << n
             << ". The series DIVERGES." << endl;
    }
    else
    {
        cout << "Conclusion: reached iteration limit (" << MAX_ITER << ")." << endl;
    }
}

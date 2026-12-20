#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;

// === ОГОЛОШЕННЯ (ПРОТОТИПИ) ВСІХ ФУНКЦІЙ ДО main() ===

// Константи
const double PI_VAL = 3.14; // значення пі за умовою Proc42

// Допоміжна функція очищення потоку введення
void clear_stream();

// Завдання 1.1 (Proc42): переведення кута з радіан у градуси (0 <= R < 2*PI)
double RadToDeg(double R);
// Процедура виконання Завдання 1.1 (без циклів)
void task_proc42();

// Завдання 1.2 (Proc8): додавання цифри D (0..9) праворуч до числа K (K > 0)
void AddRightDigit(int D, int &K);
// Процедура виконання Завдання 1.2 (без циклів)
void task_proc8();

// Завдання 2 (Integer32 з ЛР2): три окремі функції
bool in_sec(int &sec);                                   // введення та перевірка (1..59)
void calc_quarter(int sec, int &quarter, int &elapsed);  // обчислення чверті і залишку
void out_quarter(int sec, int quarter, int elapsed);     // виведення результату
// Процедура виконання Завдання 2
void task_int32();

// === ГОЛОВНА ФУНКЦІЯ ===
int main()
{
    int menu;
    cout << "=== Lab Work 4 (Moskvin Oleksandr, gr. 318) ===" << endl;
    cout << "1 - Task 1.1: Proc42 (RadToDeg for 5 angles)" << endl;
    cout << "2 - Task 1.2: Proc8 (AddRightDigit D1, D2 to K)" << endl;
    cout << "3 - Task 2:   Integer32 (quarter of hour, 3 functions)" << endl;
    cout << "Choose task (1-3): ";
    cin >> menu;

    if (cin.fail())
    {
        clear_stream();
        cout << "Error: menu choice must be an integer!" << endl;
        return 1;
    }

    switch (menu)
    {
        case 1: task_proc42(); break;
        case 2: task_proc8();  break;
        case 3: task_int32();  break;
        default:
            cout << "Wrong task number! Enter 1, 2 or 3." << endl;
            break;
    }

    return 0;
}

// === ВИЗНАЧЕННЯ ВСІХ ФУНКЦІЙ ПІСЛЯ main() ===

// Очищення прапорів помилок і залишків у буфері cin
void clear_stream()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Функція RadToDeg: переводить кут R (радіани) у градуси (pi = 3.14)
double RadToDeg(double R)
{
    return R * 180.0 / PI_VAL;
}

// Процедура Завдання 1.1: виклик RadToDeg для 5 кутів без циклів
void task_proc42()
{
    double r1, r2, r3, r4, r5;
    double max_rad = 2.0 * PI_VAL; // 6.28

    cout << "\n--- Task 1.1: Proc42 (0 <= R < 6.28) ---" << endl;
    cout << "Enter 5 angles in radians (r1 r2 r3 r4 r5): ";
    cin >> r1 >> r2 >> r3 >> r4 >> r5;

    if (cin.fail())
    {
        clear_stream();
        cout << "Error: invalid numeric input!" << endl;
        return;
    }

    // Перевірка обмеження 0 <= R < 2*pi для кожного кута
    if (r1 < 0 || r1 >= max_rad || r2 < 0 || r2 >= max_rad ||
        r3 < 0 || r3 >= max_rad || r4 < 0 || r4 >= max_rad ||
        r5 < 0 || r5 >= max_rad)
    {
        cout << "Error: all angles must satisfy 0 <= R < " << max_rad << "!" << endl;
        return;
    }

    cout << fixed << setprecision(2);
    cout << "Angle 1: " << r1 << " rad = " << RadToDeg(r1) << " deg" << endl;
    cout << "Angle 2: " << r2 << " rad = " << RadToDeg(r2) << " deg" << endl;
    cout << "Angle 3: " << r3 << " rad = " << RadToDeg(r3) << " deg" << endl;
    cout << "Angle 4: " << r4 << " rad = " << RadToDeg(r4) << " deg" << endl;
    cout << "Angle 5: " << r5 << " rad = " << RadToDeg(r5) << " deg" << endl;
}

// Процедура AddRightDigit: додає цифру D праворуч до числа K (параметр K за посиланням)
void AddRightDigit(int D, int &K)
{
    K = K * 10 + D;
}

// Процедура Завдання 1.2: послідовне додавання D1 та D2 до числа K (без циклів)
void task_proc8()
{
    int K, D1, D2;
    cout << "\n--- Task 1.2: Proc8 ---" << endl;
    cout << "Enter positive integer K (1..1000000), D1 (0..9), D2 (0..9): ";
    cin >> K >> D1 >> D2;

    if (cin.fail())
    {
        clear_stream();
        cout << "Error: all inputs must be integers!" << endl;
        return;
    }

    if (K <= 0 || K > 1000000 || D1 < 0 || D1 > 9 || D2 < 0 || D2 > 9)
    {
        cout << "Error: require 1 <= K <= 1000000 and 0 <= D1, D2 <= 9!" << endl;
        return;
    }

    cout << "Initial K = " << K << endl;
    AddRightDigit(D1, K);
    cout << "After adding D1 = " << D1 << ": K = " << K << endl;
    AddRightDigit(D2, K);
    cout << "After adding D2 = " << D2 << ": K = " << K << endl;
}

// Функція п.1: введення вхідного значення з перевіркою діапазону [1; 59]
// Повертає true у разі помилки введення, false якщо значення коректне
bool in_sec(int &sec)
{
    cout << "\n--- Task 2: Integer32 ---" << endl;
    cout << "Enter value in range [1; 59]: ";
    cin >> sec;
    if (cin.fail() || sec < 1 || sec > 59)
    {
        clear_stream();
        return true; // помилка
    }
    return false; // коректне значення
}

// Функція п.2: обчислення номера чверті (по 15) та кількості одиниць від її початку
void calc_quarter(int sec, int &quarter, int &elapsed)
{
    quarter = (sec - 1) / 15 + 1;
    elapsed = (sec - 1) % 15;
}

// Функція п.3: виведення результату в консоль
void out_quarter(int sec, int quarter, int elapsed)
{
    cout << "Input value: " << sec << endl;
    cout << "Quarter number (1..4): " << quarter << endl;
    cout << "Passed since start of this quarter: " << elapsed << endl;
}

// Процедура Завдання 2: об'єднує виклики трьох функцій
void task_int32()
{
    int sec, quarter, elapsed;
    if (in_sec(sec))
    {
        cout << "Error: value must be an integer in range [1; 59]!" << endl;
        return;
    }
    calc_quarter(sec, quarter, elapsed);
    out_quarter(sec, quarter, elapsed);
}

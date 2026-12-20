#include <iostream>
#include <iomanip>
#include <limits>
#include <string>

using namespace std;

// Максимальний розмір масивів за умовою методичних вказівок
const int MAX_N = 50;

// === ОГОЛОШЕННЯ ФУНКЦІЙ ===
int read_int(const string &prompt);
int read_int_range(const string &prompt, int min_v, int max_v);
double read_double(const string &prompt);

// Функції для Завдання 1 (Array34 — дійсний масив)
void input_double_array(double arr[MAX_N], int &n);
void output_double_array(const double arr[MAX_N], int n);
bool find_max_local_min(const double arr[MAX_N], int n, double &result);
void task_array34();

// Функції для Завдання 2 (Array94 — цілочисельний масив)
void input_int_array(int arr[MAX_N], int &n);
void output_int_array(const int arr[MAX_N], int n);
void remove_odd_positions(int arr[MAX_N], int &n); // БЕЗ умовного оператора та доп. масиву
void task_array94();

int main()
{
    int menu;
    // Багаторазовий вибір одного з двох завдань
    do
    {
        cout << "\n=== Lab Work 6 (Moskvin Oleksandr, gr. 318) ===" << endl;
        cout << "1 - Task 1: Array34 (maximum of local minimums)" << endl;
        cout << "2 - Task 2: Array94 (remove elements at odd positions 1, 3, ...)" << endl;
        cout << "0 - Exit" << endl;
        menu = read_int_range("Choose task (0-2): ", 0, 2);

        switch (menu)
        {
            case 1: task_array34(); break;
            case 2: task_array94(); break;
            case 0: cout << "Exit program..." << endl; break;
            default: cout << "Wrong task number!" << endl; break;
        }
    } while (menu != 0);

    return 0;
}

// === ДОПОМІЖНІ ФУНКЦІЇ БЕЗПЕЧНОГО ВВЕДЕННЯ ===
int read_int(const string &prompt)
{
    int val;
    while (true)
    {
        cout << prompt;
        cin >> val;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: enter an integer!" << endl;
        }
        else
        {
            return val;
        }
    }
}

int read_int_range(const string &prompt, int min_v, int max_v)
{
    int val;
    while (true)
    {
        val = read_int(prompt);
        if (val < min_v || val > max_v)
        {
            cout << "Error: value must be in [" << min_v << "; " << max_v << "]!" << endl;
        }
        else
        {
            return val;
        }
    }
}

double read_double(const string &prompt)
{
    double val;
    while (true)
    {
        cout << prompt;
        cin >> val;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Error: enter a real number!" << endl;
        }
        else
        {
            return val;
        }
    }
}

// === ФУНКЦІЇ ЗАВДАННЯ 1 (Array34) ===
void input_double_array(double arr[MAX_N], int &n)
{
    n = read_int_range("Enter array size N (2..50): ", 2, MAX_N);
    for (int i = 0; i < n; i++)
    {
        arr[i] = read_double("  A[" + to_string(i + 1) + "] = ");
    }
}

void output_double_array(const double arr[MAX_N], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// Пошук максимального серед локальних мінімумів масиву.
// Елемент є локальним мінімумом, якщо він менший за кожного зі своїх сусідів.
bool find_max_local_min(const double arr[MAX_N], int n, double &result)
{
    bool found = false;
    cout << "Local minimums found: ";
    for (int i = 0; i < n; i++)
    {
        bool is_loc_min = false;
        if (i == 0)
        {
            is_loc_min = (arr[0] < arr[1]);
        }
        else if (i == n - 1)
        {
            is_loc_min = (arr[n - 1] < arr[n - 2]);
        }
        else
        {
            is_loc_min = (arr[i] < arr[i - 1] && arr[i] < arr[i + 1]);
        }

        if (is_loc_min)
        {
            cout << "A[" << (i + 1) << "]=" << arr[i] << " ";
            if (!found || arr[i] > result)
            {
                result = arr[i];
                found = true;
            }
        }
    }
    if (!found)
    {
        cout << "(none)";
    }
    cout << endl;
    return found;
}

// Array34: знайти максимальний з локальних мінімумів
void task_array34()
{
    double arr[MAX_N];
    int n = 0;
    double max_lmin = 0.0;

    cout << "\n--- Task 1: Array34 ---" << endl;
    input_double_array(arr, n);
    cout << "Original array: ";
    output_double_array(arr, n);

    if (find_max_local_min(arr, n, max_lmin))
    {
        cout << "Maximum of local minimums: " << max_lmin << endl;
    }
    else
    {
        cout << "No local minimums exist in this array." << endl;
    }
}

// === ФУНКЦІЇ ЗАВДАННЯ 2 (Array94) ===
void input_int_array(int arr[MAX_N], int &n)
{
    n = read_int_range("Enter integer array size N (3..50): ", 3, MAX_N);
    for (int i = 0; i < n; i++)
    {
        arr[i] = read_int("  A[" + to_string(i + 1) + "] = ");
    }
}

void output_int_array(const int arr[MAX_N], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}

// Array94: видалити всі елементи з непарними порядковими номерами (1, 3, 5, ...),
// тобто залишаються елементи з індексами 1, 3, 5, ... (0-індексація).
// БЕЗ умовного оператора та БЕЗ допоміжного масиву!
void remove_odd_positions(int arr[MAX_N], int &n)
{
    int new_n = 0;
    for (int i = 1; i < n; i += 2)
    {
        arr[new_n++] = arr[i];
    }
    n = new_n;
}

// Array94: видалити елементи з непарними номерами та вивести змінений масив
void task_array94()
{
    int arr[MAX_N];
    int n = 0;

    cout << "\n--- Task 2: Array94 ---" << endl;
    input_int_array(arr, n);
    cout << "Original array (size " << n << "): ";
    output_int_array(arr, n);

    remove_odd_positions(arr, n);
    cout << "Modified array (size " << n << "): ";
    output_int_array(arr, n);
}

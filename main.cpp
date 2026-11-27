// Лабораторна робота №5. Завдання 4 - меню для багаторазового виконання завдань 1-3
// Варіант 10: Завдання 1 - 26, Завдання 2 - 16, Завдання 3 - 34
#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
#include <cstdlib>
using namespace std;

// ---------- Допоміжні функції введення (повертають коректне значення) ----------
bool   endOfLine();                                     // чи закінчився рядок введення
double readDouble(const char* prompt, double lo, double hi); // дійсне число з діапазону [lo, hi]
int    readInt(const char* prompt, int lo, int hi);          // ціле число з діапазону [lo, hi]

// ---------- Завдання 1 ----------
bool inFigure26(double x, double y, double a, double r); // чи належить точка фігурі (чорний колір)
void task1();                                            // задача 1 цілком

// ---------- Завдання 2 ----------
void task2(); // задача 2 цілком

// ---------- Завдання 3 ----------
void task3(); // задача 3 цілком

// ---------- Головна функція: меню ----------
int main()
{
    int menu; // номер завдання
    do
    {
        cout << endl << "Меню: 1 - завдання 1, 2 - завдання 2, 3 - завдання 3, -1 - вихід" << endl;
        menu = readInt("Ваш вибір: ", -1000000, 1000000); // коректне введення цілого
        switch (menu)
        {
        case 1: task1(); break;                          // завдання 1
        case 2: task2(); break;                          // завдання 2
        case 3: task3(); break;                          // завдання 3
        case -1: cout << "Exit ..." << endl; break;      // вихід
        default: cout << "Wrong task!" << endl;          // інший номер - повторити
        }
    } while (menu != -1); // поки не -1
    return 0;
}

// ---------- Визначення допоміжних функцій ----------
// Перевіряє, що після прочитаного числа в рядку немає зайвих символів
bool endOfLine()
{
    while (cin.peek() == ' ' || cin.peek() == '\t') cin.get(); // пропуск пробілів
    int c = cin.peek();
    return (c == '\n' || c == EOF);
}

// Вводить дійсне число, поки воно не буде коректним і в межах [lo, hi]
double readDouble(const char* prompt, double lo, double hi)
{
    double v;
    while (true)
    {
        cout << prompt;
        if (cin >> v && endOfLine() && v >= lo && v <= hi)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // скинути кінець рядка
            return v;
        }
        if (cin.eof()) { cout << endl << "Введення завершено." << endl; exit(0); }
        cout << "Помилка! Потрібне число з діапазону [" << lo << ", " << hi << "]" << endl;
        cin.clear();                                              // скинути прапорець помилки
        cin.ignore(numeric_limits<streamsize>::max(), '\n');      // видалити некоректне введення
    }
}

// Вводить ціле число, поки воно не буде коректним і в межах [lo, hi]
int readInt(const char* prompt, int lo, int hi)
{
    int v;
    while (true)
    {
        cout << prompt;
        if (cin >> v && endOfLine() && v >= lo && v <= hi)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return v;
        }
        if (cin.eof()) { cout << endl << "Введення завершено." << endl; exit(0); }
        cout << "Помилка! Потрібне ціле число з діапазону [" << lo << ", " << hi << "]" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// ---------- Завдання 1: варіант 26 (чорна область) ----------
// Фігура складається з двох частин (центр квадрата і кола - початок координат):
//  A) всередині кола, між вертикальною віссю і діагоналлю (кут 90..135 градусів):
//        x*x + y*y <= r*r,  x <= 0,  y >= -x
//  B) всередині квадрата поза колом, між діагоналлю і вертикальною віссю (кут 45..90 градусів):
//        x*x + y*y > r*r,  |x| <= a/2, |y| <= a/2,  x >= 0,  y >= x
bool inFigure26(double x, double y, double a, double r)
{
    bool inCircle = (x * x + y * y <= r * r);            // точка в крузі
    bool inSquare = (fabs(x) <= a / 2 && fabs(y) <= a / 2); // точка в квадраті
    if (inCircle)
        return (x <= 0 && y >= -x);                       // частина A
    return (inSquare && x >= 0 && y >= x);                // частина B
}

void task1()
{
    double a, r, x, y; // сторона квадрата, радіус кола, координати точки
    int n, count = 0;  // кількість точок, лічильник точок у фігурі

    cout << "Завдання 1 (варіант 26)." << endl;
    a = readDouble("a - сторона квадрата (0.02..100): ", 0.02, 100);
    r = readDouble("r - радіус кола (0.01..a/2): ", 0.01, a / 2); // коло всередині квадрата
    n = readInt("n - кількість точок (1..1000): ", 1, 1000);

    for (int i = 1; i <= n; i++) // параметризований цикл по точках
    {
        cout << "Точка " << i << ":" << endl;
        x = readDouble("  x = ", -100, 100);
        y = readDouble("  y = ", -100, 100);
        if (inFigure26(x, y, a, r)) count++; // точка потрапила у фігуру
    }
    cout << "Кількість точок у фігурі: " << count << endl;
}

// ---------- Завдання 2: варіант 16 ----------
// S = 1 + (1/2)x^2 + (1*3)/(2*4) x^4 + ... + (1*3*...*(2n-1))/(2*4*...*2n) x^(2n)
// Кожен наступний доданок: t_j = t_(j-1) * (2j-1)/(2j) * x^2
// Варіант парний -> виводимо кожен третій елемент ряду (j = 3, 6, 9, ...)
void task2()
{
    double x, t, sum; // x, поточний доданок, сума
    int n;            // кількість доданків

    cout << "Завдання 2 (варіант 16)." << endl;
    x = readDouble("x (-100..100): ", -100, 100);
    n = readInt("n (1..1000): ", 1, 1000);

    t = 1; sum = 1; // перший доданок "1"
    for (int j = 1; j <= n; j++) // цикл від 1 до n
    {
        t *= (2.0 * j - 1) / (2.0 * j) * x * x; // новий доданок
        sum += t;                               // сума
        if (j % 3 == 0)                         // кожен третій елемент
            cout << "елемент " << j << " = " << t << endl;
    }
    cout << "Значення виразу: " << sum << endl;
}

// ---------- Завдання 3: варіант 34 ----------
// Ряд: sum(n=0..inf) x^(3n) / (2n+1)!
// u_0 = 1,  u_n = u_(n-1) * x^3 / (2n * (2n+1))
// За ознакою Д'Аламбера |u_n / u_(n-1)| = |x|^3 / (2n(2n+1)) -> 0, ряд збігається для будь-якого x.
// Умова закінчення циклу: |u| < e (збіжність) або |u| > g (розбіжність / занадто великі члени)
void task3()
{
    const double e = 1E-15; // мала величина для збіжного ряду
    const double g = 1E+5;  // велика величина для розбіжного ряду
    const int M = 1;        // крок виведення (виводимо кожен M-й елемент)
    double x, u, sum;       // x, поточний елемент, сума
    int n = 0;              // номер елемента

    cout << "Завдання 3 (варіант 34)." << endl;
    x = readDouble("x (-100..100): ", -100, 100);

    u = 1; sum = u; // u_0 = 1
    cout << fixed << setprecision(15); // 15 знаків після коми
    cout << "n=" << n << "  u=" << u << "  sum=" << sum << endl;

    while (fabs(u) >= e && fabs(u) <= g) // цикл з передумовою
    {
        n++;
        u *= x * x * x / ((2.0 * n) * (2.0 * n + 1)); // новий елемент
        sum += u;                                     // сума
        if (n % M == 0)
            cout << "n=" << n << "  u=" << u << "  sum=" << sum << endl;
    }
    if (fabs(u) < e)
        cout << "Ряд збігається, сума = " << sum << " (n = " << n << ")" << endl;
    else
        cout << "Перервано: |u| > g (ряд збігається, але для великого |x| члени спочатку зростають). "
             << "Часткова сума = " << sum << endl;
    cout.unsetf(ios::floatfield); // повернути звичайний формат виведення
    cout << setprecision(6);
}

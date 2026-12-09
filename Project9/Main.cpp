#include <iostream>
#include <Windows.h>
#include <string>
#include <io.h>
#include <fcntl.h>
#include <vector>
#include <cmath>
#include <iomanip>
#include <cstdlib>

std::vector<double> T = { 0, 1, 2, 3 };
std::vector<double> E = { 2, 8, 10, 8 };
double PDK = 9.0;

std::vector<double> A;

void Getline(std::wstring& str)
{
    if (!std::getline(std::wcin, str, L'\n'))
    {
        std::exit(1);
    }
}

double ReadDouble(const wchar_t* instruct)
{
    std::wstring input;
    while (true)
    {
        std::wcout << instruct;
        Getline(input);
        for (size_t i = 0; i < input.size(); i++)
        {
            if (input[i] == L',')
            {
                input[i] = L'.';
            }
        }
        wchar_t* end;
        double value = std::wcstod(input.c_str(), &end);
        if (end != input.c_str() && *end == L'\0')
        {
            return value;
        }
        else
        {
            std::wcout << L"Неверный ввод, повторите\n";
        }
    }
}

int ReadInt(const wchar_t* instruct, int minValue)
{
    std::wstring input;
    while (true)
    {
        std::wcout << instruct;
        Getline(input);
        wchar_t* end;
        long value = std::wcstol(input.c_str(), &end, 10);
        if (end != input.c_str() && *end == L'\0' && value >= minValue && value <= 1000000)
        {
            return (int)value;
        }
        else
        {
            std::wcout << L"Неверный ввод, повторите\n";
        }
    }
}

void CalcCoeffs()
{
    int n = (int)T.size();
    std::vector<double> d = E;
    A.clear();
    A.push_back(d[0]);
    for (int k = 1; k < n; k++)
    {
        for (int i = 0; i < n - k; i++)
        {
            d[i] = (d[i + 1] - d[i]) / (T[i + k] - T[i]);
        }
        A.push_back(d[0]);
    }
}

double f(double x)
{
    double result = 0;
    double mult = 1;
    for (size_t i = 0; i < A.size(); i++)
    {
        result += A[i] * mult;
        mult *= (x - T[i]);
    }
    return result;
}

double g(double x)
{
    return f(x) - PDK;
}

double trapezoid(double a, double b, int n)
{
    double h = (b - a) / n;
    double s = (f(a) + f(b)) / 2;
    for (int i = 1; i < n; i++)
    {
        s += f(a + i * h);
    }
    return s * h;
}

void Task1()
{
    std::wcout << L"\n=== Задание 1: интерполяция Ньютона ===\n";
    for (size_t i = 0; i < A.size(); i++)
    {
        std::wcout << L"a" << i << L" = " << A[i] << L"\n";
    }
    double x = ReadDouble(L"Точка для вычисления E(t), t = ");
    std::wcout << L"E(" << x << L") = " << f(x) << L"\n";
}

void Task2()
{
    std::wcout << L"\n=== Задание 2: момент достижения ПДК ===\n";
    double a = ReadDouble(L"Левая граница отрезка: ");
    double b = ReadDouble(L"Правая граница отрезка: ");
    double eps = ReadDouble(L"Точность eps: ");

    if (g(a) * g(b) > 0)
    {
        std::wcout << L"На отрезке нет смены знака E(t) - ПДК\n";
        return;
    }

    std::wcout << L"\nИтерации бисекции:\n";
    int iter = 0;
    while ((b - a) / 2 > eps)
    {
        double m = (a + b) / 2;
        iter++;
        std::wcout << L"  " << iter << L": a = " << a << L", b = " << b
            << L", m = " << m << L", g(m) = " << g(m) << L"\n";
        if (g(a) * g(m) <= 0)
        {
            b = m;
        }
        else
        {
            a = m;
        }
    }
    std::wcout << L"\nКорень: t = " << (a + b) / 2 << L" ч\n";
    std::wcout << L"Погрешность: " << std::scientific << (b - a) / 2
        << std::fixed << L", итераций: " << iter << L"\n";
}

void Task3()
{
    std::wcout << L"\n=== Задание 3: доза загрязнения (метод трапеций) ===\n";
    double a = ReadDouble(L"Нижний предел: ");
    double b = ReadDouble(L"Верхний предел: ");
    int n1 = ReadInt(L"Число разбиений n1: ", 1);
    int n2 = n1 * 2;

    double I1 = trapezoid(a, b, n1);
    double I2 = trapezoid(a, b, n2);
    double R = (I2 - I1) / 3.0;

    std::wcout << L"I(n=" << n1 << L") = " << I1 << L"\n";
    std::wcout << L"I(n=" << n2 << L") = " << I2 << L"\n";
    std::wcout << L"Погрешность по Рунге: " << std::fabs(R) << L"\n";
    std::wcout << L"Уточнённое значение: " << I2 + R << L"\n";
}

int main()
{
    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);

    std::wcout << std::fixed << std::setprecision(4);

    void (*func[3])() = { Task1, Task2, Task3 };

    std::wstring input;
    CalcCoeffs();

    std::wcout << L"Выберите задание (1, 2, 3) или 0 - все: ";
    Getline(input);

    if (input == L"1")
    {
        func[0]();
    }
    else if (input == L"2")
    {
        func[1]();
    }
    else if (input == L"3")
    {
        func[2]();
    }
    else if (input == L"0")
    {
        for (int i = 0; i < 3; i++)
        {
            func[i]();
        }
    }
    else
    {
        std::wcout << L"Неверный выбор" << L"\n\n";
        return 1;
    }

    std::wcout << L"\n";
    return 0;
}
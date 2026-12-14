#include <iostream>
#include <io.h>
#include <fcntl.h>
#include <iomanip>
#include <cmath>
#include <string>

// -4t^2 + 19t - 10

double P(double t) {
    return -4 * t * t + 19 * t - 10;
}

// ср прямоугольники
double mid_pr(double left, double right, int steps) {
    double h = (right - left) / steps;
    double sum = 0.0;
    for (int i = 0; i < steps; i++) {
        double mid = left + h / 2.0 + i * h;
        sum += P(mid);
    }
    return sum * h;
}

void sravnenie_results(double my_result, double new_result) {
    if (new_result > my_result)
    {
        std::wcout << new_result << L" > " << my_result
            << L" <-- Программный результат получился больше!\n\n";
    }
    else if (new_result < my_result)
    {
        std::wcout << new_result << L" < " << my_result 
            << L" <-- Ручной результат получился больше!\n\n";
    }
    else
    {
        std::wcout << new_result << L" = " << my_result << L" <-- Результаты совпали!\n\n";
    }
}

int main() {
    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);

    std::wcout << std::setprecision(4);

    double t_dano[4] = { 0.0, 1.0, 2.0, 3.0 };
    double p_dano[4] = { -10.0, 5.0, 12.0, 11.0 };

    double coefs[4] = { -10.0, 5.0, 12.0, 11.0};
    double newton_coefs[4]; //для итоговых коэф
    int n = 4;

    std::wcout << L"Функция: -4 * t * t + 19 * t - 10\n\n";
    std::wcout << L"\t << №1 >> \n";

    double my_result1 = 9.5;
    newton_coefs[0] = coefs[0];

    for (int j = 1; j < n; j++) {
        for (int i = 0; i < n - j; i++) {
            coefs[i] = (coefs[i + 1] - coefs[i]) / (t_dano[i + j] - t_dano[i]);
        }
        newton_coefs[j] = coefs[0];
    }
     
    std::wcout << L"Коэф Ньютона: [";
    for (int i = 0; i < n; i++) {
        std::wcout << newton_coefs[i];
        if (i + 1 < n) {
            std::wcout << L", ";
        }
    }
    std::wcout << L"]\n";

    // в точке 1.5
    double t = 1.5;
    double result_newton = newton_coefs[0];
    double term = 1.0;
    for (int i = 1; i < n; i++) {
        term *= (t - t_dano[i - 1]);
        result_newton += newton_coefs[i] * term;
    }
    std::wcout << L"Прибыль (от t = 1.5) = " << result_newton << L"\n";
    std::wcout << L"Результат ручного вычисления: " << my_result1 << L"\n\n";
    sravnenie_results(my_result1, result_newton);


    std::wcout << L"\t << №2 >> \n";
    
    double my_result2 = 0.5625;
    double a = 0.0;
    double b = 1.0;
    double stopp = 0.1; // Условие остановки
    double c = a;
    int iter = 0;

    while ((b - a) / 2.0 >= stopp) {
        c = (a + b) / 2.0;
        iter++;
        std::wcout << L"Итерация " << iter << L": c = " << c
            << L", P(c) = " << P(c) << L"\n";

        if (P(a) * P(c) < 0) {
            b = c;
        }
        else {
            a = c;
        }
    }

    double pogresh = (b - a) / 2.0;
    double koren = (a + b) / 2.0;
    std::wcout << L"Приближенный корень: " << koren << L"\n";
    std::wcout << L"Погрешность: " << pogresh << L" ( " << pogresh * 100 <<
        L"%)\n";
    std::wcout << L"Результат ручного вычисления: " << my_result2 << L"\n\n";
    sravnenie_results(my_result2, koren);

    std::wcout << L"\t << №3 >>\n";

    double my_result3 = 19.5;

    int n1 = 3;
    int n2 = 6;
    double I3 = mid_pr(0.0, 3.0, n1);
    double I6 = mid_pr(0.0, 3.0, n2);

    std::wcout << L"Интеграл при n = 3: " << I3 << L"\n";
    std::wcout << L"Интеграл при n = 6: " << I6 << L"\n";

    // правилo Рунге (для 2-го порядка точности)
    double runge = std::abs(I6 - I3) / 3.0;
    double final_result = I6 + (I6 - I3) / 3.0;

    std::wcout << L"Оценка погрешности по Рунге: " << runge << L" ( "
        << runge * 100 << L"%)\n";
    std::wcout << L"Уточненное значение: " << final_result << L"\n";
    std::wcout << L"Результат ручного вычисления: " << my_result3 << L"\n\n";
    sravnenie_results(my_result3, final_result);

    return 0;
}





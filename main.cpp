// Задание 1. Самолёты и массивы
// Самолёт летит из A в C через B. Считаем, сколько топлива долить в точке B.

#include <iostream>
using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian"); // чтобы в консоли был нормальный русский текст

    // ===== 1. Данные о самолётах храним в МАССИВАХ =====
    // Вместо кучи переменных (tank1, tank2, ...) кладём всё в массивы.
    // Индекс 0 - самолёт №1, индекс 1 - самолёт №2.
    double tank[2] = { 300, 1000 }; // ёмкость основного бака

    // Самолёт №1: до какого веса (кг) и сколько литров на 1 км
    double weightLimits1[3] = { 750, 1500, 2000 };
    double fuelPerKm1[3]    = { 1,   4,    7    };

    // Самолёт №2: то же самое
    double weightLimits2[3] = { 1000, 2000, 3000 };
    double fuelPerKm2[3]    = { 2,    4,    6    };

    double extraTank = 100; // временный бак (есть только у самолёта №2)

    // ===== 2. Ввод данных =====
    int plane;
    cout << "Выберите самолёт (1 или 2): ";
    cin >> plane;

    if (plane != 1 && plane != 2)
    {
        cout << "Такого самолёта нет!" << endl;
        return 0;
    }

    double distAB, distBC, weight;
    cout << "Расстояние от A до B (км): ";
    cin >> distAB;
    cout << "Расстояние от B до C (км): ";
    cin >> distBC;
    cout << "Вес груза (кг): ";
    cin >> weight;

    // ===== 3. Копируем данные выбранного самолёта в общие массивы =====
    double weightLimits[3];
    double fuelPerKm[3];

    for (int i = 0; i < 3; i++)
    {
        if (plane == 1)
        {
            weightLimits[i] = weightLimits1[i];
            fuelPerKm[i] = fuelPerKm1[i];
        }
        else
        {
            weightLimits[i] = weightLimits2[i];
            fuelPerKm[i] = fuelPerKm2[i];
        }
    }

    // ===== 4. Ищем расход топлива по весу груза =====
    double consumption = 0; // 0 значит "самолёт не поднимет такой груз"

    for (int i = 0; i < 3; i++)
    {
        if (weight <= weightLimits[i])
        {
            consumption = fuelPerKm[i];
            break; // нашли нужную строку - выходим из цикла
        }
    }

    if (consumption == 0)
    {
        cout << "Самолёт не поднимет такой груз. Полёт невозможен!" << endl;
        return 0;
    }

    // ===== 5. Сколько топлива нужно на каждый участок =====
    double fuelAB = distAB * consumption;
    double fuelBC = distBC * consumption;

    double mainTank = tank[plane - 1]; // plane = 1 -> tank[0], plane = 2 -> tank[1]
    double extra = 0;
    if (plane == 2)
    {
        extra = extraTank;
    }

    // --- Участок A -> B ---
    // Вылетаем с полным основным баком (+ временный бак у самолёта №2)
    if (fuelAB > mainTank + extra)
    {
        cout << "Не хватит топлива долететь от A до B. Полёт невозможен!" << endl;
        return 0;
    }

    // Сначала тратим временный бак, потом основной
    double extraLeft;  // сколько осталось во временном баке в точке B
    double mainLeft;   // сколько осталось в основном баке в точке B

    if (fuelAB <= extra)
    {
        extraLeft = extra - fuelAB;
        mainLeft = mainTank;
    }
    else
    {
        extraLeft = 0;
        mainLeft = mainTank - (fuelAB - extra);
    }

    // --- Участок B -> C ---
    // Временный бак долить нельзя, но остаток в нём можно потратить.
    // Значит из основного бака нужно взять только то, чего не хватает.
    double needFromMain = fuelBC - extraLeft;
    if (needFromMain < 0)
    {
        needFromMain = 0;
    }

    if (needFromMain > mainTank)
    {
        cout << "Не хватит бака долететь от B до C. Полёт невозможен!" << endl;
        return 0;
    }

    // ===== 6. Сколько долить в точке B =====
    double refuel = needFromMain - mainLeft;
    if (refuel < 0)
    {
        refuel = 0; // топлива и так хватает
    }

    cout << "Минимум топлива для дозаправки в точке B: " << refuel << " л" << endl;

    return 0;
}

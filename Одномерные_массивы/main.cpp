#include <iostream>
#include <random>
#include <chrono>
#include <algorithm>
#include <cmath>
#include <limits>

using namespace std;
using Clock = chrono::steady_clock;

const int N = 100;

void printArray(const int a[], int n) {
    for (int i = 0; i < n; ++i) {
        cout << a[i] << (i + 1 == n ? '\n' : ' ');
    }
}

void copyArray(const int src[], int dst[], int n) {
    for (int i = 0; i < n; ++i) dst[i] = src[i];
}

void randomArray(int a[], int n) {
    static mt19937 gen(random_device{}());
    uniform_int_distribution<int> dist(-99, 99);
    for (int i = 0; i < n; ++i) a[i] = dist(gen);
}

void bubbleSort(int a[], int n) {
    for (int i = 0; i < n - 1; ++i)
        for (int j = 0; j < n - i - 1; ++j)
            if (a[j] > a[j + 1]) swap(a[j], a[j + 1]);
}

void insertionSort(int a[], int n) {
    for (int i = 1; i < n; ++i) {
        int key = a[i], j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = key;
    }
}

void selectionSort(int a[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < n; ++j)
            if (a[j] < a[minIndex]) minIndex = j;
        swap(a[i], a[minIndex]);
    }
}

void cocktailSort(int a[], int n) {
    int left = 0, right = n - 1;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = left; i < right; ++i)
            if (a[i] > a[i + 1]) {
                swap(a[i], a[i + 1]);
                changed = true;
            }
        if (!changed) break;
        --right;
        changed = false;
        for (int i = right; i > left; --i)
            if (a[i - 1] > a[i]) {
                swap(a[i - 1], a[i]);
                changed = true;
            }
        ++left;
    }
}

void quickSort(int a[], int left, int right) {
    int i = left, j = right;
    int pivot = a[left + (right - left) / 2];
    while (i <= j) {
        while (a[i] < pivot) ++i;
        while (a[j] > pivot) --j;
        if (i <= j) {
            swap(a[i], a[j]);
            ++i; --j;
        }
    }
    if (left < j) quickSort(a, left, j);
    if (i < right) quickSort(a, i, right);
}

template <typename Func>
long long measureMicros(Func operation) {
    auto start = Clock::now();
    operation();
    auto finish = Clock::now();
    return chrono::duration_cast<chrono::microseconds>(finish - start).count();
}

bool isSorted(const int a[], int n) {
    for (int i = 1; i < n; ++i)
        if (a[i - 1] > a[i]) return false;
    return true;
}

void sortComparison(const int source[], int n) {
    int temp[N];
    struct SortInfo { const char* name; int type; };
    SortInfo sorts[] = {
        {"Пузырьковая", 0}, {"Вставками", 1}, {"Выбором", 2},
        {"Шейкерная", 3}, {"Быстрая (Quick sort)", 4}
    };
    cout << "\nСравнение сортировок (время в микросекундах):\n";
    for (const auto& s : sorts) {
        copyArray(source, temp, n);
        long long us = measureMicros([&]() {
            switch (s.type) {
                case 0: bubbleSort(temp, n); break;
                case 1: insertionSort(temp, n); break;
                case 2: selectionSort(temp, n); break;
                case 3: cocktailSort(temp, n); break;
                case 4: if (n > 1) quickSort(temp, 0, n - 1); break;
            }
        });
        cout << s.name << ": " << us << " мкс"
             << (isSorted(temp, n) ? " (проверка пройдена)" : " (ОШИБКА)") << '\n';
    }
}

void minMax(const int a[], int n, const char* title) {
    if (n == 0) { cout << "Массив пуст.\n"; return; }
    int mn = a[0], mx = a[0];
    auto us = measureMicros([&]() {
        mn = mx = a[0];
        for (int i = 1; i < n; ++i) {
            if (a[i] < mn) mn = a[i];
            if (a[i] > mx) mx = a[i];
        }
    });
    cout << title << ": минимум = " << mn << ", максимум = " << mx
         << ", время = " << us << " мкс\n";
}

void averageMinMax(const int a[], int n) {
    if (!n) { cout << "Массив пуст.\n"; return; }
    int mn = a[0], mx = a[0], avg = 0, count = 0;
    int indices[N], found = 0;
    auto us = measureMicros([&]() {
        mn = mx = a[0];
        for (int i = 1; i < n; ++i) {
            if (a[i] < mn) mn = a[i];
            if (a[i] > mx) mx = a[i];
        }
        avg = static_cast<int>(lround((mn + mx) / 2.0));
        found = 0;
        for (int i = 0; i < n; ++i)
            if (a[i] == avg) indices[found++] = i;
    });
    cout << "Среднее между минимумом и максимумом (округлено): " << avg << '\n';
    cout << "Индексы элементов, равных этому значению (нумерация с 0): ";
    if (!found) cout << "нет";
    for (int i = 0; i < found; ++i) cout << indices[i] << ' ';
    cout << "\nКоличество: " << found << "\nВремя поиска: " << us << " мкс\n";
}

int lowerBoundManual(const int a[], int n, int x) {
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] < x) l = m + 1;
        else r = m;
    }
    return l;
}

int upperBoundManual(const int a[], int n, int x) {
    int l = 0, r = n;
    while (l < r) {
        int m = l + (r - l) / 2;
        if (a[m] <= x) l = m + 1;
        else r = m;
    }
    return l;
}

int linearSearch(const int a[], int n, int x) {
    for (int i = 0; i < n; ++i) if (a[i] == x) return i;
    return -1;
}

int binarySearchManual(const int a[], int n, int x) {
    int l = 0, r = n - 1;
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (a[m] == x) return m;
        if (a[m] < x) l = m + 1;
        else r = m - 1;
    }
    return -1;
}

void countLess(const int sorted[], int n) {
    int a;
    cout << "Введите a: ";
    if (!(cin >> a)) return;
    auto us = measureMicros([&]() {});
    int count = lowerBoundManual(sorted, n, a);
    cout << "Элементов меньше " << a << ": " << count
         << " (бинарная граница, время " << us << " мкс)\n";
}

void countGreater(const int sorted[], int n) {
    int b;
    cout << "Введите b: ";
    if (!(cin >> b)) return;
    auto start = Clock::now();
    int count = n - upperBoundManual(sorted, n, b);
    auto us = chrono::duration_cast<chrono::microseconds>(Clock::now() - start).count();
    cout << "Элементов больше " << b << ": " << count
         << " (бинарная граница, время " << us << " мкс)\n";
}

void searchCompare(const int a[], int n) {
    int x;
    cout << "Введите искомое число: ";
    if (!(cin >> x)) return;
    int linear = -1, binary = -1;
    auto t1 = Clock::now();
    linear = linearSearch(a, n, x);
    auto t2 = Clock::now();
    auto linearUs = chrono::duration_cast<chrono::nanoseconds>(t2 - t1).count();
    int sorted[N];
    copyArray(a, sorted, n);
    quickSort(sorted, 0, n - 1);
    t1 = Clock::now();
    binary = binarySearchManual(sorted, n, x);
    t2 = Clock::now();
    auto binaryNs = chrono::duration_cast<chrono::nanoseconds>(t2 - t1).count();
    cout << "Линейный поиск: " << (linear >= 0 ? "найден, индекс " + to_string(linear) : "не найден")
         << ", " << linearUs << " нс\n";
    cout << "Бинарный поиск (в уже отсортированной копии): "
         << (binary >= 0 ? "найден" : "не найден") << ", " << binaryNs << " нс\n";
    cout << "Примечание: время сортировки копии не включено в замер бинарного поиска.\n";
}

void swapByIndices(int a[], int n) {
    int i, j;
    cout << "Введите два индекса (от 0 до " << n - 1 << "): ";
    if (!(cin >> i >> j)) return;
    if (i < 0 || i >= n || j < 0 || j >= n) {
        cout << "Ошибка: индекс вне диапазона.\n"; return;
    }
    auto us = measureMicros([&]() { swap(a[i], a[j]); });
    cout << "Элементы обменены. Время: " << us << " мкс\n";
    printArray(a, n);
}

// Индивидуальное задание: длина самой длинной непрерывной возрастающей последовательности.
void longestIncreasingRun(const int a[], int n) {
    if (n == 0) { cout << "Массив пуст.\n"; return; }
    int bestStart = 0, bestLen = 1, currentStart = 0, currentLen = 1;
    auto us = measureMicros([&]() {
        bestStart = currentStart = 0;
        bestLen = currentLen = 1;
        for (int i = 1; i < n; ++i) {
            if (a[i] > a[i - 1]) ++currentLen;
            else { currentStart = i; currentLen = 1; }
            if (currentLen > bestLen) {
                bestLen = currentLen;
                bestStart = currentStart;
            }
        }
    });
    cout << "Длина самой длинной непрерывной возрастающей последовательности: "
         << bestLen << '\n';
    cout << "Последовательность: ";
    for (int i = bestStart; i < bestStart + bestLen; ++i) cout << a[i] << ' ';
    cout << "\nИндексы: " << bestStart << "..." << bestStart + bestLen - 1
         << "\nВремя поиска: " << us << " мкс\n";
}

int main() {
    setlocale(LC_ALL, "");
    int data[N];
    int n = N;
    randomArray(data, n);
    cout << "Лабораторная работа: Одномерные статические массивы\n";
    cout << "Создан массив из " << n << " случайных элементов [-99; 99].\n";

    while (true) {
        cout << "\n========== МЕНЮ ==========\n"
             << "1. Показать массив\n"
             << "2. Создать новый случайный массив (N=100)\n"
             << "3. Ввести массив вручную (100 элементов)\n"
             << "4. Сравнить пять сортировок и их время\n"
             << "5. Найти минимум и максимум (исходный массив)\n"
             << "6. Найти минимум и максимум (отсортированный массив)\n"
             << "7. Среднее min/max, индексы и количество совпадений\n"
             << "8. Количество элементов меньше a (в отсортированном массиве)\n"
             << "9. Количество элементов больше b (в отсортированном массиве)\n"
             << "10. Сравнить линейный и бинарный поиск\n"
             << "11. Обменять элементы по индексам\n"
             << "12. Индивидуальное задание: самая длинная возрастающая последовательность\n"
             << "0. Выход\n"
             << "Выберите пункт: ";
        int choice;
        if (!(cin >> choice)) {
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Некорректный ввод.\n"; continue;
        }
        int sorted[N];
        switch (choice) {
            case 1: printArray(data, n); break;
            case 2:
                randomArray(data, n);
                cout << "Новый случайный массив создан.\n";
                break;
            case 3:
                cout << "Введите " << n << " целых чисел:\n";
                for (int i = 0; i < n; ++i) {
                    if (!(cin >> data[i])) {
                        cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Ошибка ввода. Массив не был полностью обновлён.\n";
                        break;
                    }
                }
                break;
            case 4: sortComparison(data, n); break;
            case 5: minMax(data, n, "Неотсортированный массив"); break;
            case 6:
                copyArray(data, sorted, n);
                quickSort(sorted, 0, n - 1);
                minMax(sorted, n, "Отсортированный массив");
                break;
            case 7: averageMinMax(data, n); break;
            case 8:
                copyArray(data, sorted, n); quickSort(sorted, 0, n - 1);
                countLess(sorted, n); break;
            case 9:
                copyArray(data, sorted, n); quickSort(sorted, 0, n - 1);
                countGreater(sorted, n); break;
            case 10: searchCompare(data, n); break;
            case 11: swapByIndices(data, n); break;
            case 12: longestIncreasingRun(data, n); break;
            case 0: cout << "Завершение программы.\n"; return 0;
            default: cout << "Такого пункта нет.\n";
        }
    }
}

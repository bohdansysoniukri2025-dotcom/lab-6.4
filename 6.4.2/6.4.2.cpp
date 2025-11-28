#include <iostream>
#include <cmath>
#include <iomanip> 
using namespace std;

// 1. Рекурсивне введення масиву
void Create(double* p, int n, int i = 0) {
    if (i == n) return; 
    cout << "p[" << i << "] = ";
    cin >> p[i];
    Create(p, n, i + 1); 
}

// 2. Рекурсивне виведення масиву 
void Print(double* p, int n, int i = 0) {
    if (i == n) {
        cout << endl;
        return;
    }
    cout << fixed << setprecision(2) << p[i] << " ";
    Print(p, n, i + 1);
}

// 3. Сума елементів з непарними номерами 
double SumOdd(double* p, int n, int i = 1) {
    if (i >= n) return 0;
    return p[i] + SumOdd(p, n, i + 2);
}

// 4.1. Пошук індексу першого від'ємного
int FindFirstNeg(double* p, int n, int i = 0) {
    if (i == n) return -1; // Не знайшли
    if (p[i] < 0) return i;
    return FindFirstNeg(p, n, i + 1);
}

// 4.2. Пошук індексу останнього від'ємного 
int FindLastNeg(double* p, int i) {
    if (i < 0) return -1; // Не знайшли
    if (p[i] < 0) return i;
    return FindLastNeg(p, i - 1);
}

// 4.3. Сума діапазону 
double SumRange(double* p, int start, int end) {
    if (start >= end) return 0;
    return p[start] + SumRange(p, start + 1, end);
}

// 5. Допоміжна функція
void FillZeros(double* result, int n, int i) {
    if (i == n) return;
    result[i] = 0;
    FillZeros(result, n, i + 1);
}

// 6. Стиснення масиву (основна рекурсія)
void Compress(double* p, double* result, int n, int i = 0, int j = 0) {
    // Якщо пройшли весь вихідний масив
    if (i == n) {
        FillZeros(result, n, j); // Заповнюємо решту нулями
        return;
    }

    if (abs(p[i]) > 1.0) {
        result[j] = p[i];
        Compress(p, result, n, i + 1, j + 1); // Рухаємо і p, і result
    } else {
        Compress(p, result, n, i + 1, j);     // Рухаємо тільки p (пропускаємо елемент)
    }
}

int main()
{
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    double* p = new double[n];

    // Виклик рекурсивної функції створення
    Create(p, n);
    cout << endl;

    // 1.1. Сума непарних
    // Передаємо i=1, щоб почати з першого непарного індексу
    cout << "Sum of elements with odd indices: " << SumOdd(p, n, 1) << endl;

    // 1.2. Сума між від'ємними
    int firstNeg = FindFirstNeg(p, n);
    int lastNeg = FindLastNeg(p, n - 1); 

    if (firstNeg != -1 && lastNeg != -1 && firstNeg != lastNeg) {
        // Рекурсивна сума від (first + 1) до last
        double sumBetween = SumRange(p, firstNeg + 1, lastNeg);
        cout << "Sum between first and last negative elements: " << sumBetween << endl;
    }
    else {
        cout << "Not enough negative elements to calculate sum." << endl;
    }

    // 2. Стиснення
    double* result = new double[n];
    Compress(p, result, n); 

    cout << "Transformed Array: ";
    Print(result, n); 

    delete[] p;
    delete[] result;
    
    return 0;
}
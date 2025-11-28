#include <iostream>
#include <cmath>
#include <iomanip> 
using namespace std;

int main()
{
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    double* p = new double[n];

    // Заповнення масиву
    for (int i = 0; i < n; i++) {
        cout << "p[" << i << "] = ";
        cin >> p[i];
    }

    cout << endl;

    // Сума елементів масиву з непарними номерами
    double sumOdd = 0;
    for (int i = 1; i < n; i += 2) {
        sumOdd += p[i];
    }
    cout << "Sum of elements with odd indices: " << sumOdd << endl;

    int firstNeg = -1, lastNeg = -1;

    // Шукаємо перший від'ємний
    for (int i = 0; i < n; i++) {
        if (p[i] < 0) {
            firstNeg = i;
            break;
        }
    }

    // Шукаємо останній від'ємний (йдемо з кінця)
    for (int i = n - 1; i >= 0; i--) {
        if (p[i] < 0) {
            lastNeg = i;
            break;
        }
    }

    // Обчислюємо суму, якщо знайшли обидва і вони різні
    if (firstNeg != -1 && lastNeg != -1 && firstNeg != lastNeg) {
        double sumBetween = 0;
        for (int i = firstNeg + 1; i < lastNeg; i++) {
            sumBetween += p[i];
        }
        cout << "Sum between first and last negative elements: " << sumBetween << endl;
    }
    else {
        cout << "Not enough negative elements to calculate sum." << endl;
    }


    // 2. Стиснення масиву

    int index = 0;
    double* result = new double[n];

    for (int i = 0; i < n; i++) {
        if (abs(p[i]) > 1.0) {
            result[index] = p[i];
            index++;
        }
    }

    for (int i = index; i < n; i++) {
        result[i] = 0;
    }

    cout << "Transformed Array: ";
    for (int i = 0; i < n; i++) {
        cout << fixed << setprecision(2) << result[i] << " ";
    }
    cout << endl;

    delete[] p;
    delete[] result;
    
    return 0;
}
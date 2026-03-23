#include <iostream>
using namespace std;

const int n = 3;
int P[n];
int R[n];

// Обычная генерация всех перестановок
void per(int k) {
    for (int i = 0; i < n; i++) {
        if (R[i] == 0) {
            P[k] = i + 1;
            R[i] = 1;
            if (k == n - 1) {
                for (int j = 0; j < n; j++) {
                    cout << P[j] << " ";
                }
                cout << endl;
            } else {
                per(k + 1);
            }
            R[i] = 0;
        }
    }
}

// Генерация с отсечением: не начинаем перестановку с числа 1
void perWithPrune(int k) {
    for (int i = 0; i < n; i++) {
        if (R[i] == 0) {
            P[k] = i + 1;
            R[i] = 1;

            // ОТСЕЧЕНИЕ: если на первом месте (k == 0) стоит 1 — пропускаем эту ветку
            if (k == 0 && P[0] == 1) {
                R[i] = 0;    // обязательно снимаем отметку!
                continue;     // переходим к следующему i
            }

            if (k == n - 1) {
                for (int j = 0; j < n; j++) {
                    cout << P[j] << " ";
                }
                cout << endl;
            } else {
                perWithPrune(k + 1);
            }
            R[i] = 0;
        }
    }
}

int main() {
    // Инициализация массива отметок
    for (int i = 0; i < n; i++) R[i] = 0;

    cout << "Все перестановки для n = " << n << ":\n";
    per(0);

    cout << "\nПерестановки с отсечением (первый элемент != 1):\n";
    // Не забываем обнулить R, если предыдущий вызов его изменил
    for (int i = 0; i < n; i++) R[i] = 0;
    perWithPrune(0);

    return 0;
}
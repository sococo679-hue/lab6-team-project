// Лабораторна робота №6. Варіант 4.
// Завдання: у масиві B з 14 елементів замінити всі від'ємні елементи,
// що стоять на парних місцях, максимальним елементом масиву, а на
// непарних місцях - максимальним серед від'ємних елементів.
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

const int MAXN = 100;

// Підзадача 1: ініціалізація масиву
void initArray(int b[], int &n) {
    int init[14] = {5, -2, 7, -8, 3, -1, 9, 4, -6, 2, -3, 10, -4, 6};
    n = 14;
    for (int i = 0; i < n; i++) {
        b[i] = init[i];
    }
}

// Гілка b): випадкове заповнення масиву, розмір вводиться з клавіатури
void fillRandom(int b[], int &n) {
    cout << "Введіть розмір масиву (1.." << MAXN << "): ";
    cin >> n;
    if (n < 1 || n > MAXN) {
        n = 14;
        cout << "Некоректний розмір, використано n = 14." << endl;
    }
    srand((unsigned)time(nullptr));
    for (int i = 0; i < n; i++) {
        b[i] = rand() % 41 - 20;   // значення від -20 до 20
    }
}
// Підзадача 2: виведення масиву
void printArray(const int b[], int n) {
    for (int i = 0; i < n; i++) {
        cout << b[i] << " ";
    }
    cout << endl;
}

// Підзадача 3: пошук максимального елемента
int findMax(const int b[], int n) {
    int mx = b[0];
    for (int i = 1; i < n; i++) {
        if (b[i] > mx) {
            mx = b[i];
        }
    }
    return mx;
}

// Підзадача 3: пошук максимального серед від'ємних елементів
bool findMaxNegative(const int b[], int n, int &maxNeg) {
    bool found = false;
    for (int i = 0; i < n; i++) {
        if (b[i] < 0 && (!found || b[i] > maxNeg)) {
            maxNeg = b[i];
            found = true;
        }
    }
    return found;
}

// Підзадача 4: заміна від'ємних елементів
void replaceNegatives(int b[], int n) {
    int maxNeg;
    if (!findMaxNegative(b, n, maxNeg)) {
        cout << "У масиві немає від'ємних елементів, заміни не потрібні." << endl;
        return;
    }
    int maxAll = findMax(b, n);
    for (int i = 0; i < n; i++) {
        if (b[i] < 0) {
            if ((i + 1) % 2 == 0) {
                b[i] = maxAll;   // парне місце
            } else {
                b[i] = maxNeg;   // непарне місце
            }
        }
    }
}

int main() {
    int b[MAXN];
    int n = 14;

    fillRandom(b, n);

    cout << "Заданий масив:" << endl;
    printArray(b, n);

    replaceNegatives(b, n);

    cout << "Новоутворений масив:" << endl;
    printArray(b, n);

    return 0;
}
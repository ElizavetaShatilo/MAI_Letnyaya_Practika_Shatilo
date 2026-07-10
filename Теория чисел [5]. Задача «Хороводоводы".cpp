#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

// Функция быстрого возведения в степень по модулю (a^b % MOD)
long long modPow(long long a, long long b) {
    long long res = 1;
    while (b > 0) {
        if (b & 1) res = (res * a) % MOD;  // Если текущий бит = 1, умножаем результат
        a = (a * a) % MOD;                 // Возводим a в квадрат
        b >>= 1;                           // Переходим к следующему биту
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    // Вычисляем (N-1)! по модулю MOD
    long long fact = 1;
    for (int i = 2; i <= N - 1; i++) {
        fact = (fact * i) % MOD;
    }

    // Находим обратный элемент для 2 по модулю MOD
    // Используем малую теорему Ферма: a^(-1) ≡ a^(MOD-2) (mod MOD), где MOD - простое
    long long inv2 = modPow(2, MOD - 2);

    long long ans = (fact * inv2) % MOD;

    cout << ans << '\n';

    return 0;
}


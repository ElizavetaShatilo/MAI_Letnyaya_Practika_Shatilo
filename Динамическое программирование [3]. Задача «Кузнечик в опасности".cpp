#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Модуль для ответа (1e9+7 - простое число)
    const int MOD = 1000000007;

    int n, k, m;
    cin >> n >> k >> m;

    // Массив для отметки опасных точек (размер n+1, так как индексы от 0 до n)
    vector<bool> dangerous(n + 1, false);

    // Чтение опасных точек и их маркировка
    for (int i = 0; i < m; i++) {
        int x;
        cin >> x;
        dangerous[x] = true;  // точка x опасна
    }

    // dp[i] - количество способов добраться до точки i
    // Используем long long для предотвращения переполнения при вычислениях
    vector<long long> dp(n + 1, 0);

    // Начальная точка
    dp[0] = 1;

    // window_sum - сумма dp[i-k] + dp[i-k+1] + ... + dp[i-1]
    long long window_sum = 1;

    // Основной цикл по всем точкам от 1 до n
    for (int i = 1; i <= n; i++) {

        // Если точка опасна, то количество способов добраться до нее равно 0
        if (dangerous[i]) {
            dp[i] = 0;
        } else {
            // Иначе количество способов равно сумме способов добраться до предыдущих k точек
            dp[i] = window_sum % MOD;
        }

        // Добавляем текущую точку в окно
        // Для следующей точки (i+1) в окне будут dp[i-k+1] ... dp[i]
        window_sum += dp[i];

        // Убираем самую левую точку, если она выходит за пределы окна
        // То есть убираем dp[i-k], если i-k >= 0
        if (i - k >= 0) {
            window_sum -= dp[i - k];
        }

        // Приводим сумму к корректному значению по модулю MOD
        window_sum = (window_sum % MOD + MOD) % MOD;
    }

    cout << dp[n] % MOD << "\n";

    return 0;
}
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int a[705];

    // Чтение длин палочек
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    // Сортировка по возрастанию
    sort(a, a + n);

    int count = 0;

    // Перебор всех троек палочек
    for (int i = 0; i < n - 2; i++) {
        for (int j = i + 1; j < n - 1; j++) {
            for (int k = j + 1; k < n; k++) {
                // Проверка условия треугольника
                // Благодаря сортировке достаточно проверить только a[i] + a[j] > a[k]
                if (a[i] + a[j] > a[k]) {
                    count++;
                }
            }
        }
    }

    cout << count;

    return 0;
}

    cout << count;

    return 0;
}
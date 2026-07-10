#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    // Храним пары {значение, индекс}
    vector<pair<long long, int>> a(N);
    for (int i = 0; i < N; i++) {
        cin >> a[i].first;
        a[i].second = i;
    }

    // Сортируем по убыванию значения, при равенстве - по возрастанию индекса
    sort(a.begin(), a.end(), [](auto &x, auto &y) {
        if (x.first != y.first) return x.first > y.first;
        return x.second < y.second;
    });

    vector<int> left(N), right(N);
    set<int> active; // Хранит индексы уже обработанных элементов
    long long ans = 0;

    for (auto [val, idx] : a) {
        // Находим ближайшие обработанные элементы слева и справа
        auto it = active.lower_bound(idx);

        int L, R;
        // Левый ближайший обработанный элемент
        if (it == active.begin()) {
            L = -1; // Граница массива
        } else {
            auto itL = it;
            itL--;
            L = *itL;
        }

        // Правый ближайший обработанный элемент
        if (it == active.end()) {
            R = N; // Граница массива
        } else {
            R = *it;
        }

        // Количество подотрезков, где a[idx] является максимумом
        long long leftCount = idx - L;      // Вариантов левой границы
        long long rightCount = R - idx;     // Вариантов правой границы
        ans += val * leftCount * rightCount;

        // Добавляем текущий индекс в активные
        active.insert(idx);
    }

    cout << ans << '\n';
    return 0;
}
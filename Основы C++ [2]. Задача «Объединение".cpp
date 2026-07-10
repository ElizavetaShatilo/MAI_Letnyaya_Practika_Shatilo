#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    // Создаем min-heap (приоритетная очередь с наименьшим элементом наверху)
    priority_queue<long long, vector<long long>, greater<long long>> pq;

    // Читаем размеры кланов и добавляем в очередь
    for (int i = 0; i < N; i++) {
        long long x;
        cin >> x;
        pq.push(x);
    }

    // Процесс объединения: нужно сделать N-1 операций
    for (int i = 0; i < N - 1; i++) {
        // Извлекаем два наименьших клана
        long long first = pq.top();
        pq.pop();
        long long second = pq.top();
        pq.pop();

        // Выводим в порядке возрастания (сначала меньший, затем больший)
        if (first <= second) {
            cout << first << " " << second << "\n";
        } else {
            cout << second << " " << first << "\n";
        }

        // Создаем новый клан как сумму двух и добавляем обратно
        pq.push(first + second);
    }

    return 0;
}
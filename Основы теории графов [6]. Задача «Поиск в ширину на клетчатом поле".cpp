#include <iostream>
#include <vector>
#include <queue>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;

    // Чтение сетки
    vector<vector<char>> grid(N, vector<char>(M));
    for (int i = 0; i < N; i++) {
        string row;
        cin >> row;
        for (int j = 0; j < M; j++) {
            grid[i][j] = row[j];
        }
    }

    // Чтение стартовой позиции
    int x, y;
    cin >> x >> y;
    x--;
    y--;

    // dist[i][j] = -1 означает, что клетка еще не посещена
    vector<vector<int>> dist(N, vector<int>(M, -1));
    queue<pair<int, int>> q;

    // Начинаем со стартовой клетки (расстояние 0)
    dist[x][y] = 0;
    q.push({x, y});

    // Направления движения: вверх, вниз, влево, вправо
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    // Основной цикл BFS
    while (!q.empty()) {
        auto [cx, cy] = q.front();  // Текущая клетка
        q.pop();

        // Пробуем все 4 направления
        for (int d = 0; d < 4; d++) {
            int nx = cx + dx[d];  // Новая координата x
            int ny = cy + dy[d];  // Новая координата y

            // Проверяем, что клетка:
            // В пределах сетки
            // Проходима ('.')
            // Еще не посещена (dist == -1)
            if (nx >= 0 && nx < N && ny >= 0 && ny < M &&
                grid[nx][ny] == '.' && dist[nx][ny] == -1) {

                // Расстояние = расстояние до текущей + 1
                dist[nx][ny] = dist[cx][cy] + 1;
                q.push({nx, ny});  // Добавляем в очередь
            }
        }
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cout << dist[i][j];
            if (j < M - 1) cout << " ";
        }
        cout << "\n";
    }

    return 0;
}
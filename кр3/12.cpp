#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    
    vector<string> grid(n);
    for (int i = 0; i < n; i++) {
        cin >> grid[i];
    }

    // Таблица dp, где -1 означает, что мы не можем сюда попасть (путь заблокирован)
    vector<vector<int>> dp(n, vector<int>(m, -1));
    
    // Стартовая клетка (верхний левый угол) - по умолчанию (0,0)
    if (grid[0][0] != '1') {
        dp[0][0] = (grid[0][0] == 'P') ? 1 : 0;
    }

    // Заполняем таблицу лучших путей
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (i == 0 && j == 0) continue; // Старт пропускаем
            if (grid[i][j] == '1') continue; // В стены ходить нельзя

            int from_top = (i > 0) ? dp[i-1][j] : -1;
            int from_left = (j > 0) ? dp[i][j-1] : -1;
            
            int best_prev = max(from_top, from_left);

            // Если до этой клетки можно дойти
            if (best_prev != -1) {
                // Если здесь лежит pdf-файл, прибавляем 1
                int add_pdf = (grid[i][j] == 'P') ? 1 : 0;
                dp[i][j] = best_prev + add_pdf;
            }
        }
    }

    // Ищем выход 'E' на карте, чтобы узнать максимальное количество собранных файлов
    int max_pdfs = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 'E') {
                max_pdfs = max(max_pdfs, dp[i][j]);
            }
        }
    }

    cout << max_pdfs << endl;
    return 0;
}
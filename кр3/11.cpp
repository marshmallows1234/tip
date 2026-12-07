//1
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0; // Считываем размеры карты
    
    vector<vector<int>> a(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> a[i][j];
        }
    }

    // Таблица для хранения максимальных сумм
    vector<vector<int>> dp(n, vector<int>(m, 0));
    dp[0][0] = a[0][0];

    // Заполняем таблицу
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (i == 0 && j == 0) continue;
            
            // Если можно прийти сверху
            int from_top = (i > 0) ? dp[i-1][j] : -1000000000; 
            // Если можно прийти слева
            int from_left = (j > 0) ? dp[i][j-1] : -1000000000; 
            
            // Выбираем путь подороже и прибавляем текущие баллы
            dp[i][j] = max(from_top, from_left) + a[i][j];
        }
    }

    // Восстанавливаем путь с конца
    vector<pair<int, int>> path;
    int r = n - 1;
    int c = m - 1;

    while (true) {
        path.push_back({r, c});
        if (r == 0 && c == 0) break; // Дошли до старта

        // Проверяем откуда мы пришли
        if (r > 0 && dp[r][c] == dp[r-1][c] + a[r][c]) {
            r--; // Пришли сверху
        } else {
            c--; // Пришли слева
        }
    }

    // Разворачиваем путь
    reverse(path.begin(), path.end());


    for (int i = 0; i < path.size(); i++) {
        cout << path[i].first << " " << path[i].second << "\n";
    }

    return 0;
}

//2
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Можно ли разложить пирожки на D дней
bool canDistribute(int diff, const vector<int>& a, int d) {
    int days_needed = 1;
    int min_cal_in_day = a[0];
    
    for (int i = 1; i < a.size(); i++) {
        // Если разница между текущим пирожком и самым легким в этом дне больше diff
        if (a[i] - min_cal_in_day > diff) {
            days_needed++; // Начинаем новый день
            min_cal_in_day = a[i]; // Этот пирожок теперь самый легкий в новом дне
        }
    }
    
    
    return days_needed <= d;
}

int main() {
    int n, d;
    cin >> n >> d;
    
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }
    
    // Сортируем калорийность
    sort(a.begin(), a.end());

    // Бинарный поиск минимальной разницы
    int left = 0; 
    int right = a[n-1] - a[0]; // Максимально возможная разница
    int answer = right;

    while (left <= right) {
        int mid = (left + right) / 2;
        
        if (canDistribute(mid, a, d)) {
            answer = mid; // Запоминаем ответ
            right = mid - 1; // Пробуем найти разницу поменьше
        } else {
            left = mid + 1; // Разница слишком маленькая, нужно увеличить
        }
    }

    cout << answer << endl;
    return 0;
}

//3
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n, k, l;
    cin >> n >> k >> l; // n - всего растений, k - нужно в букет, l - лимит одинаковых
    
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    // Сортируем по убыванию (чтобы сначала брать самые дорогие)
    sort(a.rbegin(), a.rend());

    int total_value = 0;
    int taken_count = 0; // Сколько уже взяли в букет
    int same_value_count = 0; // Сколько взяли растений с текущей стоимостью
    int current_val = -1; // Стоимость, которую сейчас рассматриваем

    for (int i = 0; i < n && taken_count < k; i++) {
        if (a[i] == current_val) {
            // Если растение такое же, проверяем лимит (L)
            if (same_value_count < l) {
                total_value += a[i];
                same_value_count++;
                taken_count++;
            }
        } else {
            // Если растение с новой стоимостью
            current_val = a[i];
            same_value_count = 1;
            total_value += a[i];
            taken_count++;
        }
    }

    cout << total_value << endl;
    return 0;
}

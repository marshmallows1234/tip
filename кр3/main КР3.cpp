//1
#include <iostream>
#include <vector>
#include <numeric>
using namespace std;


bool canMakeSum(const vector<int>& a, int i, int sum, int target) {
    if (sum == target) return true;          
    if (i == a.size() || sum > target) return false; 


    return canMakeSum(a, i + 1, sum + a[i], target) ||
           canMakeSum(a, i + 1, sum, target); // пробуем разные комбинации
}

bool canSplit(const vector<int>& a) {
    int total = accumulate(a.begin(), a.end(), 0);// сумма

    // нельзя если нечет
    if (total % 2 != 0) return false;

    int target = total / 2;
    return canMakeSum(a, 0, 0, target);
}

int main() {
    vector<int> a = {1, 5, 11, 5};

    if (canSplit(a)) {
        cout << "Можно разбить\n";
    } else {
        cout << "Нельзя разбить\n";
    }

    return 0;
}



//2
#include <fstream> //чтение 
#include <map> // для ключ и значение
#include <string>
using namespace std;

int main() {
    ifstream in("sales.txt");
    ofstream out("result.txt");

    map<string, long long> total; // ключ и значение
    string product;
    long long quantity;

    while (in >> product >> quantity) { //ищем 2 сразу
        total[product] += quantity; //ищем по ключу и добавляем кол-во
    }

    for (auto& item : total) { // одна переменная
        out << item.first << " " << item.second << "\n";
    }
}



//3
#include <iostream>
#include <string>
#include <sstream> //поток для строк

using namespace std;

int main() {
    string line;
    cout << "Введите строку: ";
    getline(cin, line); // читаем всё

    istringstream stream(line); // потоковый ввод для разделения по пробелам
    string word;
    int count = 0;


    while (stream >> word) { // идём до пробела
        count++;
    }

    cout << "Количество слов: " << count;
    return 0;
}
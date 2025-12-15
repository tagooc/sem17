#include <iostream>
#include <vector>

// Просеивание вверх для восходящего алгоритма
void sift_up(std::vector<int>& a, int i) {
    while (i > 0) {
        int p = (i - 1) / 2;
        if (a[p] >= a[i]) break;
        std::swap(a[p], a[i]);
        i = p;
    }
}

// а) Построение пирамиды восходящим алгоритмом
std::vector<int> build_up(const std::vector<int>& arr) {
    std::vector<int> h;
    for (int x : arr) {
        h.push_back(x);
        sift_up(h, h.size() - 1);
    }
    return h;
}

// Просеивание вниз для нисходящего алгоритма
void sift_down(std::vector<int>& a, int i, int n) {
    while (true) {
        int l = 2 * i + 1;
        int r = l + 1;
        int m = i;
        if (l < n && a[l] > a[m]) m = l;
        if (r < n && a[r] > a[m]) m = r;
        if (m == i) break;
        std::swap(a[i], a[m]);
        i = m;
    }
}

// б) Построение пирамиды нисходящим алгоритмом
std::vector<int> build_down(std::vector<int> a) {
    int n = a.size();
    for (int i = n/2 - 1; i >= 0; i--) {
        sift_down(a, i, n);
    }
    return a;
}

// в) Проверка: дают ли одинаковую пирамиду
bool same_heap(const std::vector<int>& a, const std::vector<int>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++) {
        if (a[i] != b[i]) return false;
    }
    return true;
}

// г) Пирамидальная сортировка для строк (букв)
std::vector<char> heap_sort_chars(std::vector<char> a) {
    int n = a.size();
    for (int i = n/2 - 1; i >= 0; i--) {
        int j = i;
        while (true) {
            int l = 2*j + 1;
            int r = l + 1;
            int m = j;
            if (l < n && a[l] > a[m]) m = l;
            if (r < n && a[r] > a[m]) m = r;
            if (m == j) break;
            std::swap(a[j], a[m]);
            j = m;
        }
    }
    for (int i = n - 1; i > 0; i--) {
        std::swap(a[0], a[i]);
        int j = 0;
        while (true) {
            int l = 2*j + 1;
            int r = l + 1;
            int m = j;
            if (l < i && a[l] > a[m]) m = l;
            if (r < i && a[r] > a[m]) m = r;
            if (m == j) break;
            std::swap(a[j], a[m]);
            j = m;
        }
    }
    return a;
}

void print(const std::vector<int>& a) {
    for (int x : a) std::cout << x << " ";
    std::cout << std::endl;
}

void print_chars(const std::vector<char>& a) {
    for (char c : a) std::cout << c << " ";
    std::cout << std::endl;
}

int main() {
    std::vector<int> arr = {1, 8, 6, 5, 3, 7, 4};
    
    std::cout << "а) Восходящий алгоритм:" << std::endl;
    auto h_up = build_up(arr);
    print(h_up);
    
    std::cout << "б) Нисходящий алгоритм:" << std::endl;
    auto h_down = build_down(arr);
    print(h_down);
    
    std::cout << "в) Одинаковые пирамиды? " << (same_heap(h_up, h_down) ? "Да" : "Нет") << std::endl;
    
    std::cout << "г) Сортировка букв S,O,R,T,I,N,G:" << std::endl;
    std::vector<char> letters = {'S', 'O', 'R', 'T', 'I', 'N', 'G'};
    auto sorted = heap_sort_chars(letters);
    print_chars(sorted);
    
    std::cout << "7) Пирамидальная сортировка НЕ устойчивая" << std::endl;
    
    return 0;
}

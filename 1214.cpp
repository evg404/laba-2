#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <stack>
#include <algorithm>

using namespace std;

// Алгоритм сортировки Шелла
void shell(int* arr, int n) {
    int gaps[] = { 9, 5, 3, 2, 1 };

    for (int k = 0; k < 5; k++) {
        int gap = gaps[k];
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j = i;
            while (j >= gap && arr[j - gap] > temp) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = temp;
        }
    }
}

// Итеративная версия быстрой сортировки (чтобы избежать переполнения стека)
void quick_sort_iterative(int* arr, int n) {
    if (n <= 1) return;

    stack<pair<int, int>> st;
    st.push(make_pair(0, n - 1));

    while (!st.empty()) {
        int left = st.top().first;
        int right = st.top().second;
        st.pop();

        if (left >= right) continue;

        int pivot = arr[(left + right) / 2];
        int i = left, j = right;

        while (i <= j) {
            while (arr[i] < pivot) i++;
            while (arr[j] > pivot) j--;
            if (i <= j) {
                swap(arr[i], arr[j]);
                i++;
                j--;
            }
        }

        if (left < j) st.push(make_pair(left, j));
        if (i < right) st.push(make_pair(i, right));
    }
}

// Функция сравнения для qsort
int compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

// Генерация массивов с новыми параметрами
void generate_random(int* arr, int n) {
    for (int j = 0; j < n; j++) {
        arr[j] = rand() % 11;
    }
}

void generate_ascending(int* arr, int n) {
    for (int j = 0; j < n; j++) {
        arr[j] = j;
    }
}

void generate_descending(int* arr, int n) {
    for (int j = 0; j < n; j++) {
        arr[j] = n - j;
    }
}

void generate_mixed(int* arr, int n) {
    for (int j = 0; j < n; j++) {
        if (j < n / 2) {
            arr[j] = j;          // Первая половина - возрастающая
        }
        else {
            arr[j] = n - j;      // Вторая половина - убывающая
        }
    }
}

// Универсальная функция измерения времени для функций с двумя параметрами
double measure_time(void (*sort_func)(int*, int), int* arr, int n) {
    int* temp = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) temp[i] = arr[i];

    clock_t start = clock();
    sort_func(temp, n);
    clock_t end = clock();

    free(temp);
    return (double)(end - start) / CLOCKS_PER_SEC;
}

double measure_qsort_time(int* arr, int n) {
    int* temp = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) temp[i] = arr[i];

    clock_t start = clock();
    qsort(temp, n, sizeof(int), compare);
    clock_t end = clock();

    free(temp);
    return (double)(end - start) / CLOCKS_PER_SEC;
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(NULL));

    const int n = 50000;
    int* arr = (int*)malloc(n * sizeof(int));

    const char* types[] = { "случайный", "возрастающий", "убывающий", "смешанный" };
    void (*generators[])(int*, int) = {
        generate_random, generate_ascending, generate_descending, generate_mixed
    };

    printf("Анализ времени работы алгоритмов сортировки\n");
    printf("============================================\n\n");

    for (int t = 0; t < 4; t++) {
        generators[t](arr, n);

        double time_shell = measure_time(shell, arr, n);
        double time_qs = measure_time(quick_sort_iterative, arr, n);
        double time_qsort = measure_qsort_time(arr, n);

        printf("Тип массива: %s\n", types[t]);
        printf("Сортировка Шелла:   %.4f сек\n", time_shell);
        printf("Быстрая сортировка: %.4f сек\n", time_qs);
        printf("Стандартная qsort:  %.4f сек\n", time_qsort);
        printf("--------------------------------------------\n");
    }

    free(arr);
    return 0;
}

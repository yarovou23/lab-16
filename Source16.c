#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>
#include <time.h>

double* full_elements(double* ptr_array, int size);
double* calc_elements(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);
int delete_k(double* ptr_arr, int size, int k);
double* insert_after(double* ptr_arr, int* size, int index, double num);

int task_one();
int task_two();
void homework();

int main() {
    setlocale(LC_ALL, "RUS");
    srand((unsigned int)time(NULL));

    task_one();
    task_two();
    homework();

    return 0;
}

double* full_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        double x = (double)i;
        ptr_array[i] = x * x - 4.0 * sin(x);
    }
    return ptr_array;
}

double* calc_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        if (ptr_array[i] == 0.0) {
            ptr_array[i] = (double)(i + 1);
        }
    }
    return ptr_array;
}

int put_elements(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%.2lf  ", ptr_array[i]);
    }
    printf("\n");
    return 0;
}

int delete_k(double* ptr_arr, int size, int k) {
    int n = size - 1;
    for (int i = k; i < (size - 1); i++) {
        ptr_arr[i] = ptr_arr[i + 1];
    }
    return n;
}

double* insert_after(double* ptr_arr, int* size, int index, double num) {
    int size_n = (*size) + 1;
    double* ptr_arr_n = (double*)realloc(ptr_arr, size_n * sizeof(double));
    if (ptr_arr_n == NULL) {
        return ptr_arr;
    }
    for (int i = size_n - 1; i > index + 1; i--) {
        ptr_arr_n[i] = ptr_arr_n[i - 1];
    }
    ptr_arr_n[index + 1] = num;
    *size = size_n;
    return ptr_arr_n;
}

int task_one() {
    double* ptr_array;
    int size;

    puts("Ââåäèòå ðàçìåð ìàññèâà:");
    scanf("%d", &size);

    if (size <= 0) {
        puts("error");
        return -1;
    }

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    full_elements(ptr_array, size);

    double* ptr_result = (double*)malloc(size * sizeof(double));
    if (ptr_result == NULL) {
        free(ptr_array);
        puts("error");
        return -1;
    }

    for (int i = 0; i < size; i++) {
        ptr_result[i] = ptr_array[i];
    }
    calc_elements(ptr_result, size);

    puts("\nÈñõîäíûé ìàññèâ:");
    put_elements(ptr_array, size);

    puts("\nÏðåîáðàçîâàííûé ìàññèâ:");
    put_elements(ptr_result, size);

    free(ptr_array);
    free(ptr_result);
    printf("\n");
    return 0;
}

int task_two() {
    double* ptr_array;
    int size;

    puts("Ââåäèòå ðàçìåð ìàññèâà äëÿ çàäàíèÿ 2:");
    scanf("%d", &size);

    if (size <= 0) {
        puts("error");
        return -1;
    }

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    for (int i = 0; i < size; i++) {
        ptr_array[i] = -1.0 + 2.0 * (double)rand() / RAND_MAX;
    }

    puts("\nÈñõîäíûé ìàññèâ îò -1 äî 1:");
    put_elements(ptr_array, size);

    int i = 0;
    while (i < size) {
        if (ptr_array[i] < 0) {
            size = delete_k(ptr_array, size, i);
        }
        else {
            i++;
        }
    }

    puts("\nÏîñëå óäàëåíèÿ îòðèöàòåëüíûõ ýëåìåíòîâ:");
    put_elements(ptr_array, size);

    for (int j = 0; j < size; j++) {
        if (ptr_array[j] > 0) {
            ptr_array = insert_after(ptr_array, &size, j, -999.0);
            j++;
        }
    }

    puts("\nÏîñëå âñòàâêè -999 ïîñëå êàæäîãî ïîëîæèòåëüíîãî:");
    put_elements(ptr_array, size);

    free(ptr_array);
    printf("\n");
    return 0;
}

void homework() {
   int C[100];
    int B[9];
    int D[109];

    int m;
    int i;
    int k = 0;
    int minIndex = 0;

    printf("Введите количество элементов массива C: ");
    scanf("%d", &m);

    if (m < 1 || m > 100) {
        printf("Неверный размер массива.\n");
        return 0;
    }

    printf("Введите элементы массива C:\n");

    for (i = 0; i < m; i++) {
        scanf("%d", &C[i]);
    }

    for (i = 0; i < m; i += 2) {
        D[k] = C[i];
        k++;
    }

    printf("Введите 9 элементов массива B:\n");

    for (i = 0; i < 9; i++) {
        scanf("%d", &B[i]);
    }

    for (i = 1; i < 9; i++) {
        if (B[i] < B[minIndex]) {
            minIndex = i;
        }
    }

    for (i = 0; i < minIndex; i++) {
        D[k] = B[i];
        k++;
    }

    printf("Массив D:\n");

    for (i = 0; i < k; i++) {
        printf("%d ", D[i]);
    }

    printf("\n");

    return 0;
}


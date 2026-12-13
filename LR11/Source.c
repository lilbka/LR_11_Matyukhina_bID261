#define _CRT_SECURE_NO_WARNINGS
#include <locale.h>
#include <stdio.h>
#include <math.h>

#define N 10 // определяем размер массива
#define SIZE 100 // размер массива для второго задания

// задание 1, вариант 6 ???

float process_array(float A[], int size);

// задание 2 по заданию из ЛР8, вариант 6

double calc(double x);

// задание 3, вариант 18

double calc_even(int* arr, int n);

int main()
{
    setlocale(LC_ALL, "RUS");

    float A[N];
    float Original[N]; // массив для хранения исходных значений

    printf("введите %d элементов массива:\n", N);
    for (int i = 0; i < N; i++)
    {
        printf("A[%d] = ", i + 1); // нумерация для пользователя с 1
        if (scanf("%f", &A[i]) != 1)
        {
            printf("ошибка ввода.\n");
            return 1;
        }

        Original[i] = A[i];
    }

    float average = process_array(A, N);

    printf("| %-6s | %-20s | %-15s |\n", "Индекс", "Исходное значение", "Новое значение");

    for (int i = 0; i < N; i++)
    {
        printf("| %-6d | %-20.2f | %-15.2f |\n", i + 1, Original[i], A[i]);
    }

    printf("среднее арифметическое новых элементов: %.3f\n\n\n", average);

    // задание 2

    double B[SIZE];
    double start = 1.0;
    double end = 3.0;

    double step = (end - start) / (SIZE - 1);

    for (int i = 0; i < SIZE; i++)
    {
        double x = start + i * step;
        B[i] = calc(x);
    }

    double sum_pos = 0.0; // сумма положительных
    double sum_neg = 0.0; // сумма отрицательных
    int count_pos = 0; // количество положительных
    int count_neg = 0; // количество отрицательных

    for (int i = 0; i < SIZE; i++)
    {
        if (B[i] > 0)
        {
            sum_pos += B[i];
            count_pos++;
        }

        else if (B[i] < 0)
        {
            sum_neg += B[i];
            count_neg++;
        }
    }

    double average_pos = 0.0;
    if (count_pos > 0)
    {
        average_pos = sum_pos / count_pos;
    }

    printf("накопленное значение положительных: %.4lf\n", sum_pos);
    printf("накопленное значение отрицательных: %.4lf\n", sum_neg);
    printf("число положительных элементов: %d\n", count_pos);
    printf("число отрицательных элементов: %d\n", count_neg);
    printf("вычисленное среднее: %.4lf\n\n\n", average_pos);

    // задание 3

    int n;
    printf("введите количество элементов массива (n): ");
    if (scanf("%d", &n) != 1 || n <= 0) 
    {
        printf("n должно быть положительным числом.\n");

        return 1;
    }

    int* arr = (int*)malloc(n * sizeof(int)); // выделение памяти
    if (arr == NULL)
    {
        printf("ошибка выделения памяти.\n");
        return 1;
    }

    printf("введите %d целых чисел (положительных и отрицательных):\n", n);
    for (int i = 0; i < n; i++)
    {
        printf("arr[%d] = ", i);
        if (scanf("%d", &arr[i]) != 1)
        {
            printf("ошибка ввода числа.\n");
            free(arr);
            return 1;
        }
    }

    double average = calc_even(arr, n);

    printf("\nсреднее значение элементов с четными индексами: %.4lf\n", average);

    free(arr); // очистка памяти

    return 0;
}

float process_array(float A[], int size)
{
    float sum = 0.0;

    for (int i = 0; i < size; i++)
    {
        A[i] = -A[i];

        sum += A[i];
    }

    return sum / size;
}

double calc(double x)
{
    double result = pow(x, 3) - 4 * pow(x, 2) + 2;

    return result;
}

double calc_even(int* arr, int n)
{
    double sum = 0.0;
    int count = 0;

    for (int i = 2; i < n; i += 2)
    {
        sum += arr[i];
        count++;
    }

    if (count == 0)
    {
        return 0.0;
    }

    return sum / count;
}
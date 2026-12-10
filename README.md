# Домашнее задание к работе 18

# Вариант 18

# Условие

Создать структуру для хранения указанной в индивидуальном варианте записи, организовать в программе ввод 5-10 различных записей, из полученного массива структур найти и напечатать информацию согласно индивидуальному варианту.

18. Запись «Авиарейс»:
- № авиарейса
- Время вылета
- Время прилета
- Направление
- Марка самолета
- Расстояние

Вывести данные об авиарейсе с максимальной скоростью.

# Блок-схема

<img width="1550" height="12280" alt="gost-flowchart (2)" src="https://github.com/user-attachments/assets/ecb1b7d6-0b6c-451d-9167-a6910377cacc" />

# Код

```c
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

struct flight_time
{
    int h;
    int m;
};
typedef struct flight_time Time;

struct flight
{
    int number;
    Time departure;
    Time arrival;
    char direction[50];
    char plane[50];
    double distance;
};
typedef struct flight Flight;

int task_3();
Flight get_flight();
void put_flight(Flight f);
double speed(Flight f);
int find_max_speed(Flight* arr, int size);

int main(void)
{
    setlocale(LC_ALL, "Rus");
    task_3();
    return 0;
}

int task_3()
{
    Flight arr[10];
    int size, max;
    puts("введите количество авиарейсов (от 5 до 10):");
    if (scanf("%d", &size) != 1 || size < 5 || size > 10)
    {
        puts("error");
        return -1;
    }
    for (int i = 0; i < size; i++)
    {
        printf("\nавиарейс %d:\n", i + 1);
        arr[i] = get_flight();
        if (speed(arr[i]) <= 0)
        {
            puts("некорректные данные авиарейса");
            return -1;
        }
    }
    max = find_max_speed(arr, size);
    puts("\nавиарейс с максимальной скоростью:");
    put_flight(arr[max]);
    return 0;
}

Flight get_flight()
{
    Flight f = {0};
    puts("введите номер авиарейса (например, 101):");
    scanf("%d", &f.number);
    puts("введите время вылета (например, 10:30):");
    if (scanf("%d:%d", &f.departure.h, &f.departure.m) != 2)
        return f;
    puts("введите время прилета (например, 12:45):");
    if (scanf("%d:%d", &f.arrival.h, &f.arrival.m) != 2)
        return f;
    puts("введите направление (например, Москва-Сочи):");
    scanf(" %49[^\n]", f.direction);
    puts("введите марку самолета (например, Boeing 737):");
    scanf(" %49[^\n]", f.plane);
    puts("введите расстояние в км (например, 1400):");
    scanf("%lf", &f.distance);
    return f;
}

void put_flight(Flight f)
{
    printf("номер авиарейса: %d\n", f.number);
    printf("время вылета: %02d:%02d\n", f.departure.h, f.departure.m);
    printf("время прилета: %02d:%02d\n", f.arrival.h, f.arrival.m);
    printf("направление: %s\n", f.direction);
    printf("марка самолета: %s\n", f.plane);
    printf("расстояние: %g км\n", f.distance);
    printf("скорость: %.2f км/ч\n", speed(f));
}

double speed(Flight f)
{
    if (f.departure.h < 0 || f.departure.h > 23 ||
        f.arrival.h < 0 || f.arrival.h > 23 ||
        f.departure.m < 0 || f.departure.m > 59 ||
        f.arrival.m < 0 || f.arrival.m > 59)
        return 0;
    int start = f.departure.h * 60 + f.departure.m;
    int end = f.arrival.h * 60 + f.arrival.m;
    int t = end - start;
    if (t < 0)
        t += 24 * 60;
    if (t == 0 || f.distance <= 0)
        return 0;
    return f.distance / (t / 60.0);
}

int find_max_speed(Flight* arr, int size)
{
    int max = 0;
    for (int i = 1; i < size; i++)
    {
        if (speed(arr[i]) > speed(arr[max]))
            max = i;
    }
    return max;
}
```

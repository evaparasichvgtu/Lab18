#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>
#include <time.h>
#include <string.h>

struct point
{
    float x;
    float y;
    char name;
};
typedef struct point Point;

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

int task_1();
int task_2();
int homework();
void put_point(Point z);
float dist(Point z, Point w);
Point get_point();
Point middle(Point z, Point w);
int quarter(Point z);
void center(char* str);
Flight get_flight();
void put_flight(Flight f);
double speed(Flight f);
int find_max_speed(Flight* arr, int size);

int main(void)
{
    setlocale(LC_ALL, "Rus");
    // task_1();
    // task_2();
    homework();
    return 0;
}

int task_1()
{
    Point b, a, m;
    a = (Point){ 1.f, 2.f, 'A' };
    b.name = 'B';
    b.x = 5;
    b.y = -3;
    put_point(a);
    put_point(b);
    printf("расстояние: %.2f\n", dist(a, b));
    puts("\nвведите первую точку:");
    a = get_point();
    puts("\nвведите вторую точку:");
    b = get_point();
    m = middle(a, b);
    puts("\nсередина отрезка:");
    put_point(m);
    printf("\nчетверть точки %c: %d\n", a.name, quarter(a));
    printf("четверть точки %c: %d\n", b.name, quarter(b));
    return 0;
}

int task_2()
{
    struct tm* mytime;
    time_t t;
    int d, m, year;
    int days[] = { 31, 28, 31, 30, 31, 30,
                  31, 31, 30, 31, 30, 31 };
    char str1[100], str2[100];
    t = time(NULL);
    mytime = localtime(&t);
    if (mytime == NULL)
        return -1;
    year = mytime->tm_year + 1900;
    if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))
        days[1] = 29;
    d = days[mytime->tm_mon] - mytime->tm_mday;
    m = 11 - mytime->tm_mon;
    sprintf(str1, "текущее время %02d:%02d:%02d",
        mytime->tm_hour, mytime->tm_min, mytime->tm_sec);
    sprintf(str2, "до конца месяца %d дней, до конца года %d месяцев", d, m);
    for (int i = 0; i < 10; i++)
    {
        if (i == 3)
            center(str1);
        else if (i == 6)
            center(str2);
        else
            center("");
    }
    return 0;
}

int homework()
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

void put_point(Point z)
{
    printf("point %c (%.1f, %.1f)\n", z.name, z.x, z.y);
}

float dist(Point z, Point w)
{
    return sqrtf((z.x - w.x) * (z.x - w.x) +
        (z.y - w.y) * (z.y - w.y));
}

Point get_point()
{
    Point z;
    puts("введите название точки (например, A):");
    scanf(" %c", &z.name);
    puts("введите координаты x и y (например, 2 4):");
    scanf("%f%f", &z.x, &z.y);
    return z;
}

Point middle(Point z, Point w)
{
    Point m;
    m.x = (z.x + w.x) / 2;
    m.y = (z.y + w.y) / 2;
    m.name = 'M';
    return m;
}

int quarter(Point z)
{
    if (z.x > 0 && z.y > 0)
        return 1;
    if (z.x < 0 && z.y > 0)
        return 2;
    if (z.x < 0 && z.y < 0)
        return 3;
    if (z.x > 0 && z.y < 0)
        return 4;
    return 0;
}

void center(char* str)
{
    int len = strlen(str);
    int left = (80 - len) / 2;
    int right = 80 - len - left;
    for (int i = 0; i < left; i++)
        printf("*");
    printf("%s", str);
    for (int i = 0; i < right; i++)
        printf("*");
    printf("\n");
}

Flight get_flight()
{
    Flight f = { 0 };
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

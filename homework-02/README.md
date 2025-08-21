# Домашнє завдання №2: Семантика переміщення та lambda-вирази

## Опис завдання

Програма демонструє правило п’яти для класу BigData з динамічним масивом (int* data) та реалізує:

конструктор, деструктор;

конструктор копіювання й оператор копіювання;

конструктор переміщення й оператор переміщення (обидва noexcept);

функцію, що повертає об’єкт за значенням для демонстрації переміщення/NRVO;

lambda-вираз, що захоплює по посиланню контейнер STL та збільшує всі його елементи на задане значення.

## Файли

- main.cpp — реалізація класу BigData, приклади копіювань/переміщень, а також приклад з lambda та std::vector<int>.
- test.exe — скомпільований тестовий виконуваний файл (створений для демонстрації та перевірки).

## Компіляція та запуск

g++ -std=c++17 -O2 -Wall -Wextra -o program main.cpp
./program

## Приклад роботи

[ctor]     BigData(size=5)
[copy-ctor] from size=5
[factory]  makeBigData(10)
[ctor]     BigData(size=10)
[return]   returning BigData(size=10)
[move-ctor] from size=10 (steal)
[ctor]     BigData(size=3)
[move-assign] from size=5 (steal)
[print]    a: (moved-from, size=0)
[print]    b: 0 1 2 3 4
[print]    c: 0 1 2 3 4 5 6 7 8 9
[print]    d: 0 1 2
[lambda]   before: 1 2 3
[lambda]   after +5: 6 7 8
[dtor]     BigData(size=0)
[dtor]     BigData(size=5)
[dtor]     BigData(size=10)
[dtor]     BigData(size=3)

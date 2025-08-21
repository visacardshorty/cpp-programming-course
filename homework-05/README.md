# Домашнє завдання №5: Синхронізація та безпека потоків

## Опис завдання

Програма моделює роботу банківської системи з багатопоточністю, де кілька касирів одночасно обслуговують клієнтів.

Частина 1: Небезпечна версія

Клас UnsafeBankAccount з методами:

deposit(amount) — поповнення рахунку

withdraw(amount) — зняття коштів (перевірка балансу)

get_balance() — отримання балансу

Клас UnsafeBankStatistics:

record_transaction(amount) — запис транзакції

get_total_transactions() — кількість транзакцій

get_total_amount() — загальна сума транзакцій

Симуляція:

5 касирів (потоків), кожен робить 100 випадкових операцій

Операції: поповнення (50–500 грн) або зняття (10–200 грн)

Очікувано: неточні результати, можливий від’ємний баланс, статистика нестабільна

Частина 2: Безпечна версія

Клас SafeBankAccount з захистом критичних секцій через std::mutex.

Клас SafeBankStatistics із використанням std::atomic для безпечного підрахунку транзакцій та суми.

Очікувано: коректний баланс, точна статистика, стабільні результати

## Файли

- unsafe_version.cpp — реалізація небезпечної версії банківської системи

- safe_version.cpp — реалізація безпечної версії банківської системи

## Компіляція та запуск
Небезпечна версія:
g++ -std=c++17 -O2 -Wall -Wextra -pthread -o unsafe_version.exe unsafe_version.cpp
./unsafe_version.exe

Безпечна версія:
g++ -std=c++17 -O2 -Wall -Wextra -pthread -o safe_version.exe safe_version.cpp
./safe_version.exe

## Приклад виводу (safe_version.exe)
=== Bank Simulation Results ===
Initial balance: 1000.00
Final balance: 1150.75
Total transactions: 500
Total transaction amount: 45230.50
All cashiers completed work safely!
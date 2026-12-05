#include <iostream>
#include <cassert>
#include <string>
#include <map>
#include <vector>
#include "sql_query_builder.h"

int main() {
    // --- ТЕСТ 1: Пример из Задания 1 ---
    SqlSelectQueryBuilder query_builder;
    query_builder.AddWhere("id", "42").AddWhere("name", "John");
    query_builder.AddFrom("students");
    query_builder.AddColumn("name").AddColumn("phone");
    assert(query_builder.BuildQuery() == "SELECT name, phone FROM students WHERE id=42 AND name=John;");
    std::cout << "Test 1 passed!" << std::endl;

    // --- ТЕСТ 2: Проверка SELECT * ---
    SqlSelectQueryBuilder qb2;
    qb2.AddFrom("teachers");
    assert(qb2.BuildQuery() == "SELECT * FROM teachers;");
    std::cout << "Test 2 passed!" << std::endl;

    // --- ТЕСТ 3: Перезапись AddFrom ---
    SqlSelectQueryBuilder qb3;
    qb3.AddFrom("old").AddFrom("new").AddColumn("id");
    assert(qb3.BuildQuery() == "SELECT id FROM new;");
    std::cout << "Test 3 passed!" << std::endl;

    // --- ТЕСТ 4: Проверка AddColumns и AddWhere(map) ---
    SqlSelectQueryBuilder qb4;
    std::vector<std::string> cols = { "name", "phone", "email" };
    std::map<std::string, std::string> conditions = {
        {"id", "42"},
        {"name", "John"}
    };
    qb4.AddColumns(cols).AddFrom("students").AddWhere(conditions);

    // ВНИМАНИЕ: std::map сортирует ключи по алфавиту (id, затем name)
    std::string result4 = qb4.BuildQuery();
    std::cout << "Generated 4: " << result4 << std::endl;
    assert(result4 == "SELECT name, phone, email FROM students WHERE id=42 AND name=John;");
    std::cout << "Test 4 passed!" << std::endl;

    // --- ТЕСТ 5: Смешивание методов (одиночных и множественных) ---
    SqlSelectQueryBuilder qb5;
    qb5.AddColumn("student_id")
        .AddColumns({ "grade", "year" }) // Добавляем еще несколько
        .AddFrom("marks")
        .AddWhere("year", "2023")      // Одиночное условие
        .AddWhere({ {"subject", "Math"} }); // Множественное условие (через map)

    std::string result5 = qb5.BuildQuery();
    std::cout << "Generated 5: " << result5 << std::endl;
    assert(result5 == "SELECT student_id, grade, year FROM marks WHERE year=2023 AND subject=Math;");
    std::cout << "Test 5 passed!" << std::endl;

    std::cout << "\nAll tests passed successfully!\n";
    return 0;
}
#ifndef SQL_QUERY_BUILDER_H
#define SQL_QUERY_BUILDER_H

#include <string>
#include <vector>
#include <map>

class SqlSelectQueryBuilder {
public:
    SqlSelectQueryBuilder() = default;

    // Методы из Задания 1
    SqlSelectQueryBuilder& AddColumn(const std::string& column);
    SqlSelectQueryBuilder& AddFrom(const std::string& table);
    SqlSelectQueryBuilder& AddWhere(const std::string& column, const std::string& value);

    // НОВЫЕ МЕТОДЫ из Задания 2 (строго по ТЗ с noexcept)
    SqlSelectQueryBuilder& AddWhere(const std::map<std::string, std::string>& kv) noexcept;
    SqlSelectQueryBuilder& AddColumns(const std::vector<std::string>& columns) noexcept;

    // Сборка запроса
    std::string BuildQuery() const;

private:
    struct WhereCondition {
        std::string column;
        std::string value;
    };

    std::vector<std::string> columns_;
    std::string table_;
    std::vector<WhereCondition> where_conditions_;
};

#endif // SQL_QUERY_BUILDER_H

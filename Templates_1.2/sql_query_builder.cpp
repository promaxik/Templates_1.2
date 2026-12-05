#include "sql_query_builder.h"
#include <sstream>

SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddColumn(const std::string& column) {
    columns_.push_back(column);
    return *this;
}

SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddFrom(const std::string& table) {
    table_ = table;
    return *this;
}

SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddWhere(const std::string& column, const std::string& value) {
    where_conditions_.push_back({ column, value });
    return *this;
}

// НОВЫЙ МЕТОД: Добавление нескольких условий из map
SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddWhere(const std::map<std::string, std::string>& kv) noexcept {
    // Оптимизация: резервируем память заранее, чтобы избежать лишних перевыделений
    // (хоть это и может вызвать bad_alloc, в рамках учебного задания считаем, что память есть)
    where_conditions_.reserve(where_conditions_.size() + kv.size());

    for (const auto& [key, value] : kv) {
        where_conditions_.push_back({ key, value });
    }
    return *this;
}

// НОВЫЙ МЕТОД: Добавление нескольких колонок из vector
SqlSelectQueryBuilder& SqlSelectQueryBuilder::AddColumns(const std::vector<std::string>& columns) noexcept {
    // Используем insert для быстрого копирования диапазона (эффективнее цикла push_back)
    columns_.insert(columns_.end(), columns.begin(), columns.end());
    return *this;
}

std::string SqlSelectQueryBuilder::BuildQuery() const {
    std::ostringstream query;

    // SELECT
    query << "SELECT ";
    if (columns_.empty()) {
        query << "*";
    }
    else {
        for (size_t i = 0; i < columns_.size(); ++i) {
            query << columns_[i];
            if (i < columns_.size() - 1) query << ", ";
        }
    }

    // FROM
    query << " FROM " << table_;

    // WHERE
    if (!where_conditions_.empty()) {
        query << " WHERE ";
        for (size_t i = 0; i < where_conditions_.size(); ++i) {
            query << where_conditions_[i].column << "=" << where_conditions_[i].value;
            if (i < where_conditions_.size() - 1) query << " AND ";
        }
    }

    query << ";";
    return query.str();
}
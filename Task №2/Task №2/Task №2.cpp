#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <utility>
#include <map>
#include <cstdlib>


class SqlSelectQueryBuilder 
{
public:
    SqlSelectQueryBuilder& AddColumn(const std::string& column) 
    {
        columns_.push_back(column);
        return *this;
    }

    SqlSelectQueryBuilder& AddColumns(const std::vector<std::string>& columns) noexcept 
    {
        columns_.insert(columns_.end(), columns.begin(), columns.end());
        return *this;
    }

    SqlSelectQueryBuilder& AddFrom(const std::string& table) 
    {
        table_ = table;
        return *this;
    }

    SqlSelectQueryBuilder& AddWhere(const std::string& key, const std::string& value) 
    {
        where_.emplace_back(key, value);
        return *this;
    }

    SqlSelectQueryBuilder& AddWhere(const std::map<std::string, std::string>& kv) noexcept 
    {
        for (const auto& [key, value] : kv) 
        {
            where_.emplace_back(key, value);
        }
        return *this;
    }

    std::string BuildQuery() const 
    {
        std::ostringstream query;
        query << "SELECT ";

        if (columns_.empty()) 
        {
            query << "*";
        }
        else 
        {
            for (size_t i = 0; i < columns_.size(); ++i) 
            {
                query << columns_[i];
                if (i < columns_.size() - 1) query << ", ";
            }
        }

        if (!table_.empty()) 
        {
            query << " FROM " << table_;
        }

        if (!where_.empty()) 
        {
            query << " WHERE ";
            for (size_t i = 0; i < where_.size(); ++i) 
            {
                query << where_[i].first << "=" << where_[i].second;
                if (i < where_.size() - 1) query << " AND ";
            }
        }

        query << ";";
        return query.str();
    }

private:
    std::vector<std::string> columns_;
    std::string table_;
    std::vector<std::pair<std::string, std::string>> where_;
};


int main() 
{
    SqlSelectQueryBuilder query_builder;

    query_builder.AddColumns({ "name", "phone", "email" });
    query_builder.AddFrom("students");

    query_builder.AddWhere({
        {"id", "42"},
        {"name", "Iliya"},
        {"group", "10A"}
        });

    std::cout << query_builder.BuildQuery() << std::endl;

    return EXIT_SUCCESS;
}

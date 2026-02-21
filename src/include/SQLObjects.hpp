#pragma once
#include <string>
#include <vector>
#include <optional>
#include <stdexcept>
#include <cstdint>
#include <charconv>

// ==== Flags (bitmask style) ====

enum class ColumnFlags : uint32_t {
    None = 0,
    PrimaryKey = 1 << 0,
    AutoIncrement = 1 << 1,
    Binary = 1 << 2,
    Unsigned = 1 << 3,
    Unique = 1 << 4,
    ZeroFill = 1 << 5,
    GeneratedColumn = 1 << 6
};

inline ColumnFlags operator|(ColumnFlags a, ColumnFlags b) {
    return static_cast<ColumnFlags>(
        static_cast<uint32_t>(a) | static_cast<uint32_t>(b)
        );
}

inline bool hasFlag(ColumnFlags value, ColumnFlags flag) {
    return (static_cast<uint32_t>(value) &
        static_cast<uint32_t>(flag)) != 0;
}

// ==== Metadata ====

enum class DataType {
    Int,
    Double,
    Varchar,
    Text,
    Boolean
};

struct ColumnDefinition {
    std::string name;
    DataType type;
    ColumnFlags flags = ColumnFlags::None;

    std::optional<size_t> length;
    std::optional<size_t> precision;
    std::optional<size_t> scale;

    bool nullable = true;
};

// --- Column (data container) ----

class Column {
public:
    Column() = default;

    void set(std::string value) {
        value_ = std::move(value);
    }

    void setNull() noexcept {
        value_.reset();
    }

    bool isNull() const noexcept {
        return !value_.has_value();
    }

    const std::string& raw() const {
        if (!value_)
            throw std::logic_error("Accessing NULL column");

        return *value_;
    }

    // Typed access (no exceptions from conversion)
    bool tryGetInt(int& out) const noexcept {
        if (!value_) 
            return false;

        auto [ptr, ec] = std::from_chars(
            value_->data(),
            value_->data() + value_->size(),
            out
        );

        return ec == std::errc() && ptr == value_->data() + value_->size();
    }

    bool tryGetDouble(double& out) const noexcept {
        if (!value_) 
            return false;

        auto [ptr, ec] = std::from_chars(
            value_->data(),
            value_->data() + value_->size(),
            out
        );

        return ec == std::errc();
    }

private:
    std::optional<std::string> value_;

};

// --- Row (schema-bound) ---

class Row {
public:
    explicit Row(const std::vector<ColumnDefinition>* schema)
        : schema_(schema),
        columns_(schema ? schema->size() : 0) {}

    size_t size() const noexcept {
        return columns_.size();
    }

    Column& operator[](size_t index) {
        return columns_.at(index);
    }

    const Column& operator[](size_t index) const {
        return columns_.at(index);
    }

private:
    const std::vector<ColumnDefinition>* schema_;
    std::vector<Column> columns_;

};

// --- Table ---
class Table {
public:
    Table(std::string name,
        std::vector<ColumnDefinition> schema)
        : name_(std::move(name)),
        schema_(std::move(schema)) {}

    Row createRow() const {
        return Row(&schema_);
    }

    void addRow(Row row) {
        if (row.size() != schema_.size()) {
            throw std::logic_error("Row column count does not match schema");
        }

        rows_.push_back(std::move(row));
    }

    const std::vector<Row>& rows() const noexcept {
        return rows_;
    }

    const std::vector<ColumnDefinition>& schema() const noexcept {
        return schema_;
    }

private:
    std::string name_;
    std::vector<ColumnDefinition> schema_;
    std::vector<Row> rows_;

};
#pragma once
#include <variant>
#include <optional>
#include <vector>
#include <string>

#include <stdexcept>

// ==== Types ====
typedef std::optional<std::variant<int, double, std::string>> ColumnType; // add the rest of the data types as we go through them

// ==== Enums ====
enum class ColumnFlags {
	Primary_KEY, // PK
	AUTO_INCREMENT,
	BINARY,
	UNSIGNED,
	UNIQUE,
	ZERO_FILL,
	GENERATED_COLUMN
};

// ==== Base Types ====
struct Column {
	ColumnType value;

	// Safe setter function
	template <typename T>
	void set(T&& newValue) {
		value = std::forward<T>(newValue);
	}

	// Reset (set to null)
	void reset() {
		value = std::nullopt;
	}

	// Getter function with a safety check
	template <typename T>
	T get() const {
		if (!value.has_value())
			throw std::runtime_error("Column is empty or null"); // maybe change this to a return nullptr, or std::nullopt

		if (const T* val = std::get_if<T>(&value.value())) {
			return *val; // returns the value
		}
		else {
			// Type mistmatch
			throw std::runtime_error("Type mistmatch inside Column::get()");
		}
	}
};

struct Row {
	std::vector<Column> columns;

	// Constructor to enforce column count
	Row() = default;
	Row(size_t expectedLength) {
		columns.reserve(expectedLength); // reserve for memory efficiency
	}
};

struct Table {
	std::vector<Row> rows;
	size_t columnCount; // columns per row

	explicit Table(size_t cols) : columnCount(cols) {}

	// Adds a row (with a safety check)
	void addRow(Row row) {
		if (row.columns.size() != columnCount) {
			throw std::runtime_error("The new row's column count does not match this table's column count");
		}

		rows.push_back(std::move(row));
	}
};
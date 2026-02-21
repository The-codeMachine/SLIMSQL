#include "include/SQLObjects.hpp"

// ==== SQL Objects Parser ====

// Columns

// Constructs the definition of the column based off the row
ColumnDefinition parseColumn(const Row& metadataRow) {
	ColumnDefinition col;

	col.name = metadataRow.columns[0].get<std::string>(); // column name
	std::string dataType = metadataRow.columns[1].get<std::string>(); 

	if (dataType == "int")
		col.type = DataType::Int;
	else if (dataType == "double")
		col.type = DataType::Double;
	else if (dataType == "varchar")
		col.type = DataType::Varchar;
	else
		throw std::runtime_error("Unsupported SQL type: " + dataType);

	std::string isNullable = metadataRow.columns[3].get<std::string>();
	col.nullable = (isNullable == "YES");
	
	std::string columnKey = metadataRow.columns[4].get<std::string>();
	if (columnKey == "PRI")
		col.flags.push_back(ColumnFlags::Primary_KEY);

	std::string extra = metadataRow.columns[5].get<std::string>();
	if (extra.find("auto_increment") != std::string::npos)
		col.flags.push_back(ColumnFlags::AUTO_INCREMENT);

	return col;
}

// Constructs a column with actual information based off a column definition
Column generateColumnFromDefinition(const ColumnDefinition& def) {
	Column col;

	switch (def.type) {
	case DataType::Int:
		col.set<int>(0);
		break;
	case DataType::Double:
		col.set<double>(0.0);
		break;
	case DataType::Varchar:
		col.set<std::string>("");
		break;
	default:
		throw std::runtime_error("Unhandled Datatype");
	}

	if (def.nullable)
		col.reset();

	return col;
}

Row parseRow(const std::string& sql) {

}

Table parseTable(const std::string& sql) {

}

// ==== Main SQL Parser ====
std::vector<Table> parseSQL(const std::string& sql) {

}
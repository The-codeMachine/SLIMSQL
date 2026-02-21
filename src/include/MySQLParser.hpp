#pragma once
#include "SQLObjects.hpp"

// This file includes conversion functions which will take in a string, 
// and then output the global SQL object, just for MySQL SQL

// ==== SQL Objects Parser ====
ColumnDefinition parseColumn(const Row& metadataRow);
Row parseRow(const std::string& sql);
Table parseTable(const std::string& sql);

// ==== Main SQL Parser ====
std::vector<Table> parseSQL(const std::string& sql);
// DataVault: a tiny in-memory database engine (Week 1)
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using Record = std::map<std::string, std::string>;  // one row: column -> value
using Table = std::vector<Record>;                  // all rows

// "insert" -> "INSERT", so commands work in any letter case
std::string toUpper(std::string text) {
    for (char& c : text) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return text;
}

// Split a line into words; extra spaces and tabs are ignored
std::vector<std::string> split(const std::string& line) {
    std::istringstream stream(line);
    std::vector<std::string> tokens;
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

// INSERT key=value [key=value ...]
void insertRecord(Table& table, const std::vector<std::string>& tokens) {
    if (tokens.size() < 2) {
        std::cout << "Error: nothing to insert. Example: INSERT name=Asha age=21\n";
        return;
    }

    Record record;
    for (std::size_t i = 1; i < tokens.size(); ++i) {
        const std::string& token = tokens[i];
        std::size_t pos = token.find('=');

        if (pos == std::string::npos) {
            std::cout << "Error: '" << token << "' is missing '='. Use key=value.\n";
            return;
        }

        std::string key = token.substr(0, pos);
        std::string value = token.substr(pos + 1);

        if (key.empty() || value.empty()) {
            std::cout << "Error: '" << token << "' needs both a key and a value.\n";
            return;
        }
        if (record.count(key) > 0) {
            std::cout << "Error: column '" << key << "' is given twice.\n";
            return;
        }
        record[key] = value;
    }

    table.push_back(record);  // only reached if every pair was valid
    std::cout << "1 record inserted.\n";
}

// SELECT ALL: print every record as an aligned table
void selectAll(const Table& table) {
    if (table.empty()) {
        std::cout << "The table is empty.\n";
        return;
    }

    // Collect every column name used by any record
    std::set<std::string> columns;
    for (const Record& record : table) {
        for (const auto& field : record) {
            columns.insert(field.first);
        }
    }

    // Each column is as wide as its longest entry
    std::map<std::string, std::size_t> width;
    for (const std::string& column : columns) {
        width[column] = column.size();
        for (const Record& record : table) {
            auto found = record.find(column);
            if (found != record.end()) {
                width[column] = std::max(width[column], found->second.size());
            }
        }
    }

    std::cout << std::left;
    for (const std::string& column : columns) {
        std::cout << std::setw(static_cast<int>(width[column])) << column << "  ";
    }
    std::cout << '\n';
    for (const std::string& column : columns) {
        std::cout << std::string(width[column], '-') << "  ";
    }
    std::cout << '\n';

    for (const Record& record : table) {
        for (const std::string& column : columns) {
            auto found = record.find(column);
            std::string value = found != record.end() ? found->second : "-";
            std::cout << std::setw(static_cast<int>(width[column])) << value << "  ";
        }
        std::cout << '\n';
    }
    std::cout << table.size() << " record(s).\n";
}

void printHelp() {
    std::cout << "Commands:\n"
              << "  INSERT key=value [key=value ...]   add a record\n"
              << "  SELECT ALL                         show all records\n"
              << "  HELP                               show this list\n"
              << "  QUIT                               exit\n";
}

int main() {
    Table table;
    std::string line;

    std::cout << "DataVault. Type HELP to see the commands.\n";

    while (true) {
        std::cout << "datavault> ";
        if (!std::getline(std::cin, line)) {
            break;  // input closed (Ctrl+Z on Windows)
        }

        std::vector<std::string> tokens = split(line);
        if (tokens.empty()) {
            continue;
        }

        std::string command = toUpper(tokens[0]);

        if (command == "INSERT") {
            insertRecord(table, tokens);
        } else if (command == "SELECT" && tokens.size() == 2 && toUpper(tokens[1]) == "ALL") {
            selectAll(table);
        } else if (command == "SELECT") {
            std::cout << "Error: use SELECT ALL.\n";
        } else if (command == "HELP" && tokens.size() == 1) {
            printHelp();
        } else if (command == "QUIT" && tokens.size() == 1) {
            break;
        } else {
            std::cout << "Error: unknown command. Type HELP to see the commands.\n";
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}

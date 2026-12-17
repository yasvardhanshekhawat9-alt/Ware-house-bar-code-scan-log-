// Warehouse Barcode Scan Log
// C++17 console application. Stores scan records in warehouse_scans.csv.

#include <algorithm>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

struct ScanRecord {
    std::string timestamp;
    std::string barcode;
    std::string action;
    int quantity{};
    std::string location;
    std::string operatorName;
};

std::string currentTimestamp() {
    const std::time_t now = std::time(nullptr);
    std::tm localTime{};
#ifdef _WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif
    std::ostringstream out;
    out << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

std::string csvEscape(const std::string& value) {
    std::string escaped = "\"";
    for (char ch : value) {
        if (ch == '"') escaped += "\"\"";
        else escaped += ch;
    }
    escaped += '"';
    return escaped;
}

std::vector<std::string> parseCsvLine(const std::string& line) {
    std::vector<std::string> fields;
    std::string field;
    bool inQuotes = false;

    for (std::size_t i = 0; i < line.size(); ++i) {
        const char ch = line[i];
        if (ch == '"') {
            if (inQuotes && i + 1 < line.size() && line[i + 1] == '"') {
                field += '"';
                ++i;
            } else {
                inQuotes = !inQuotes;
            }
        } else if (ch == ',' && !inQuotes) {
            fields.push_back(field);
            field.clear();
        } else {
            field += ch;
        }
    }
    fields.push_back(field);
    return fields;
}

const std::string DATA_FILE = "warehouse_scans.csv";

void ensureCsvFile() {
    std::ifstream input(DATA_FILE);
    if (input.good()) return;

    std::ofstream output(DATA_FILE);
    output << "timestamp,barcode,action,quantity,location,operator\n";
}

bool loadRecords(std::vector<ScanRecord>& records) {
    ensureCsvFile();
    std::ifstream file(DATA_FILE);
    if (!file) {
        std::cerr << "Error: Could not open " << DATA_FILE << ".\n";
        return false;
    }

    std::string line;
    std::getline(file, line); // Skip CSV header.
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        const auto fields = parseCsvLine(line);
        if (fields.size() != 6) continue;

        try {
            records.push_back({
                fields[0], fields[1], fields[2], std::stoi(fields[3]),
                fields[4], fields[5]
            });
        } catch (...) {
            // Ignore malformed rows rather than stopping the whole log.
        }
    }
    return true;
}

bool appendRecord(const ScanRecord& record) {
    ensureCsvFile();
    std::ofstream file(DATA_FILE, std::ios::app);
    if (!file) {
        std::cerr << "Error: Could not write to " << DATA_FILE << ".\n";
        return false;
    }

    file << csvEscape(record.timestamp) << ','
         << csvEscape(record.barcode) << ','
         << csvEscape(record.action) << ','
         << record.quantity << ','
         << csvEscape(record.location) << ','
         << csvEscape(record.operatorName) << '\n';
    return static_cast<bool>(file);
}

std::string readNonEmptyLine(const std::string& prompt) {
    std::string value;
    do {
        std::cout << prompt;
        std::getline(std::cin, value);
        if (value.empty()) std::cout << "This field cannot be empty. Please try again.\n";
    } while (value.empty());
    return value;
}

int readPositiveQuantity() {
    while (true) {
        std::cout << "Quantity: ";
        std::string line;
        std::getline(std::cin, line);
        std::istringstream input(line);
        int quantity;
        char extra;
        if (input >> quantity && !(input >> extra) && quantity > 0) return quantity;
        std::cout << "Enter a whole number greater than zero.\n";
    }
}

void addScan() {
    ScanRecord record;
    record.timestamp = currentTimestamp();
    record.barcode = readNonEmptyLine("Scan or enter barcode: ");

    while (true) {
        std::cout << "Action (1 = IN / received, 2 = OUT / dispatched): ";
        std::string choice;
        std::getline(std::cin, choice);
        if (choice == "1") {
            record.action = "IN";
            break;
        }
        if (choice == "2") {
            record.action = "OUT";
            break;
        }
        std::cout << "Please enter 1 or 2.\n";
    }

    record.quantity = readPositiveQuantity();
    record.location = readNonEmptyLine("Warehouse location (e.g. Aisle-2-Shelf-4): ");
    record.operatorName = readNonEmptyLine("Operator name: ");

    if (appendRecord(record)) {
        std::cout << "\nScan saved successfully.\n"
                  << "Time: " << record.timestamp
                  << " | Barcode: " << record.barcode
                  << " | Action: " << record.action
                  << " | Quantity: " << record.quantity << "\n";
    }
}

void printHeader() {
    std::cout << "\n"
              << std::left
              << std::setw(20) << "Timestamp"
              << std::setw(20) << "Barcode"
              << std::setw(10) << "Action"
              << std::setw(10) << "Qty"
              << std::setw(22) << "Location"
              << "Operator\n"
              << std::string(92, '-') << '\n';
}

void printRecord(const ScanRecord& r) {
    std::cout << std::left
              << std::setw(20) << r.timestamp
              << std::setw(20) << r.barcode
              << std::setw(10) << r.action
              << std::setw(10) << r.quantity
              << std::setw(22) << r.location
              << r.operatorName << '\n';
}

void viewAllScans() {
    std::vector<ScanRecord> records;
    if (!loadRecords(records)) return;
    if (records.empty()) {
        std::cout << "\nNo scan records found yet.\n";
        return;
    }

    printHeader();
    for (const auto& record : records) printRecord(record);
    std::cout << "\nTotal records: " << records.size() << '\n';
}

void searchBarcode() {
    const std::string barcode = readNonEmptyLine("Enter barcode to search: ");
    std::vector<ScanRecord> records;
    if (!loadRecords(records)) return;

    bool found = false;
    for (const auto& record : records) {
        if (record.barcode == barcode) {
            if (!found) printHeader();
            printRecord(record);
            found = true;
        }
    }

    if (!found) std::cout << "\nNo records found for barcode: " << barcode << '\n';
}

void showMenu() {
    std::cout << "\n====================================\n"
              << "     WAREHOUSE BARCODE SCAN LOG\n"
              << "====================================\n"
              << "1. Add / record a barcode scan\n"
              << "2. View all scan records\n"
              << "3. Search records by barcode\n"
              << "4. Exit\n"
              << "Choose an option: ";
}

int main() {
    ensureCsvFile();
    std::cout << "Warehouse Barcode Scan Log\n"
              << "Records are saved locally in " << DATA_FILE << ".\n";

    while (true) {
        showMenu();
        std::string choice;
        std::getline(std::cin, choice);

        if (choice == "1") {
            addScan();
        } else if (choice == "2") {
            viewAllScans();
        } else if (choice == "3") {
            searchBarcode();
        } else if (choice == "4") {
            std::cout << "Exiting. Your scan records are saved.\n";
            break;
        } else {
            std::cout << "Invalid option. Please choose 1, 2, 3, or 4.\n";
        }
    }
    return 0;
}

# Warehouse Barcode Scan Log

A simple C++17 console project for recording warehouse barcode scans. It can record stock received (`IN`) and stock dispatched (`OUT`), display the scan history, and search by barcode.

## Features

- Record a barcode scan.
- Select an `IN` (received) or `OUT` (dispatched) transaction.
- Store quantity, warehouse location, operator name, and date/time.
- View all saved scan records.
- Search the log for a specific barcode.
- Save records locally in a CSV file that can be opened with Excel or other spreadsheet software.

## Project files

- `warehouse_barcode_scan_log.cpp` — C++ source code.
- `README.md` — project instructions.
- `warehouse_scans.csv` — created automatically the first time the program runs.

## Requirements

- A C++ compiler with C++17 support (for example, GCC, Clang, or a recent Microsoft Visual C++ compiler).

## Compile and run

### Windows (MinGW / GCC)

Open Command Prompt in the project folder:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic warehouse_barcode_scan_log.cpp -o warehouse_log.exe
warehouse_log.exe
```

### macOS or Linux

Open Terminal in the project folder:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic warehouse_barcode_scan_log.cpp -o warehouse_log
./warehouse_log
```

## How to use

1. Start the program.
2. Choose `1` to record a scan.
3. Scan a barcode using a USB/Bluetooth barcode scanner, or type the barcode. Most scanners behave like a keyboard and enter the barcode into the prompt.
4. Choose `IN` for received goods or `OUT` for dispatched goods.
5. Enter the quantity, warehouse location, and operator name.
6. Choose `2` to view all records or `3` to search for a barcode.
7. Choose `4` to exit.

## Data storage and backup

The program writes `warehouse_scans.csv` in the folder from which it is run. Keep this file to preserve the scan history. Back it up regularly. Do not delete or move it while the program is running.

Each row contains:

| Column | Description |
|---|---|
| timestamp | Date and local time of the scan |
| barcode | Scanned or entered product barcode |
| action | `IN` or `OUT` |
| quantity | Number of units |
| location | Warehouse aisle, shelf, or storage location |
| operator | Person recording the scan |

## Notes and limitations

- This is a starter/demo project. It stores a scan history; it does not maintain live stock balances or prevent dispatching more stock than is available.
- It uses a local CSV file, not a shared database. Multiple users or computers should not write to the same file simultaneously.
- The scanner must be configured to send the barcode as keyboard input. The program does not directly control a scanner or use a manufacturer-specific scanner SDK.
- Use unique product barcodes and consistent location names for reliable searching and reporting.

## Possible future improvements

- Product master list and product descriptions.
- Automatic inventory balance by barcode and location.
- Low-stock alerts and dispatch validation.
- User login and role permissions.
- Database storage and multi-user support.
- Reports by date, product, location, or operator.

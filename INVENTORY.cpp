#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>      // for formatted output
#include <windows.h> 
#include <cstdio>       
#include <cstring>      

using namespace std;

// ======================== DATABASE PATH ========================
const string FILE_NAME = "C:\\CP-PROJECT\\DATABASE-INVENTORY.csv";

// ======================== DATABASE FUNCTIONS ========================

void initializeDatabase() {
    FILE* fileCheck = fopen(FILE_NAME.c_str(), "r");
    if (fileCheck == NULL) {
        FILE* newFile = fopen(FILE_NAME.c_str(), "w");
        if (newFile != NULL) {
            // Header: ProductID,ProductName,Quantity,Price
            fputs("ProductID,ProductName,Quantity,Price\n", newFile);
            fclose(newFile);
            cout << "[System] Created new database: " << FILE_NAME << "\n";
        } else {
            cout << "[Error] Cannot create database file. Check folder C:\\CP-PROJECT exists.\n";
        }
    } else {
        cout << "[System] Database linked successfully.\n";
        fclose(fileCheck);
    }
}

bool isUnique(string id) {
    FILE* file = fopen(FILE_NAME.c_str(), "r");
    if (file == NULL) return true; 

    char buf[256];
    while (fgets(buf, sizeof(buf), file)) {
        buf[strcspn(buf, "\n")] = '\0';
        char bufCopy[256];
        strcpy(bufCopy, buf);
        char* currentID = strtok(bufCopy, ",");
        if (currentID != NULL && string(currentID) == id) {
            fclose(file);
            return false; 
        }
    }
    fclose(file);
    return true; 
}

void appendRecord(string data) {
    stringstream ss(data);
    string id;
    getline(ss, id, ',');
    if (isUnique(id)) {
        FILE* file = fopen(FILE_NAME.c_str(), "a");
        if (file != NULL) {
            fputs((data + "\n").c_str(), file);
            fclose(file);
            cout << "[Success] Record added.\n";
        } else {
            cout << "[Error] Could not open file for writing.\n";
        }
    } else {
        cout << "[Error] ID '" << id << "' already exists! Record not added.\n";
    }
}

void searchByID(string targetID) {
    FILE* file = fopen(FILE_NAME.c_str(), "r");
    if (file == NULL) {
        cout << "[Error] Could not open database.\n";
        return;
    }
    
    char buf[256];
    bool found = false;
    while (fgets(buf, sizeof(buf), file)) {
        buf[strcspn(buf, "\n")] = '\0';
        string line(buf);
        
        // Check if line starts with targetID (followed by comma)
        if (line.substr(0, targetID.length()) == targetID && line[targetID.length()] == ',') {
            cout << "\n>>> MATCH FOUND: " << line << endl;
            found = true;
            break;
        }
    }
    if (!found) cout << "[Warning] ID '" << targetID << "' not found in database.\n";
    fclose(file);
}

void updateRecord(string id, string newData) {
    FILE* fileIn = fopen(FILE_NAME.c_str(), "r");
    FILE* fileOut = fopen("temp.csv", "w");
    if (fileIn == NULL || fileOut == NULL) {
        if (fileIn) fclose(fileIn);
        if (fileOut) fclose(fileOut);
        cout << "[Error] File error during update.\n";
        return;
    }

    char buf[256];
    bool updated = false;
    while (fgets(buf, sizeof(buf), fileIn)) {
        buf[strcspn(buf, "\n")] = '\0';
        
        char bufCopy[256];
        strcpy(bufCopy, buf);
        char* currentID = strtok(bufCopy, ",");
        
        if (currentID != NULL && string(currentID) == id) {
            if (newData.empty()) {
                // Skip writing this line ? delete the record
                updated = true;
            } else {
                fputs((newData + "\n").c_str(), fileOut);
                updated = true;
            }
        } else {
            fputs((string(buf) + "\n").c_str(), fileOut);
        }
    }
    fclose(fileIn);
    fclose(fileOut);
    
    remove(FILE_NAME.c_str());
    rename("temp.csv", FILE_NAME.c_str());
    if (updated) cout << "[Success] Record updated/deleted.\n";
    else cout << "[Error] ID not found.\n";
}

// ======================== RETAIL SPECIFIC FUNCTIONS ========================

void displayAllProducts() {
    FILE* file = fopen(FILE_NAME.c_str(), "r");
    if (file == NULL) {
        cout << "[Error] Cannot open database.\n";
        return;
    }
    
    char buf[256];
    bool hasData = false;
    int count = 0;
    
    // Print header
    cout << "\n================================================================================\n";
    cout << left << setw(12) << "Product ID"
         << setw(30) << "Product Name"
         << setw(10) << "Quantity"
         << setw(10) << "Price ($)" << endl;
    cout << "================================================================================\n";
    
    // Read and skip first line (header)
    if (fgets(buf, sizeof(buf), file)) {
        // header line ignored
    }
    
    while (fgets(buf, sizeof(buf), file)) {
        buf[strcspn(buf, "\n")] = '\0';
        string line(buf);
        if (line.empty()) continue;
        
        hasData = true;
        count++;
        
        // Parse line
        stringstream ss(line);
        string id, name, qty, price;
        getline(ss, id, ',');
        getline(ss, name, ',');
        getline(ss, qty, ',');
        getline(ss, price, ',');
        
        cout << left << setw(12) << id
             << setw(30) << name
             << setw(10) << qty
             << "$" << fixed << setprecision(2) << price << endl;
    }
    fclose(file);
    
    if (!hasData) {
        cout << "No products found in database.\n";
    } else {
        cout << "================================================================================\n";
        cout << "Total products: " << count << endl;
    }
}

void deleteProductByID(string id) {
    // First, verify existence
    FILE* check = fopen(FILE_NAME.c_str(), "r");
    if (!check) { cout << "[Error] Cannot open database.\n"; return; }
    char buf[256];
    bool exists = false;
    while (fgets(buf, sizeof(buf), check)) {
        buf[strcspn(buf, "\n")] = '\0';
        string line(buf);
        if (line.substr(0, id.length()) == id && line[id.length()] == ',') {
            exists = true;
            break;
        }
    }
    fclose(check);
    
    if (!exists) {
        cout << "[Error] Product ID '" << id << "' not found.\n";
        return;
    }
    
    char confirm;
    cout << "Are you sure you want to delete product ID " << id << "? (y/n): ";
    cin >> confirm;
    if (confirm == 'y' || confirm == 'Y') {
        // Call updateRecord with empty newData ? deletion
        updateRecord(id, "");
    } else {
        cout << "Deletion cancelled.\n";
    }
}

// ======================== ESP32 HARDWARE INTEGRATION (Optional) ========================

string requestKeyFromESP32(string portName) {
    HANDLE hSerial = CreateFile(portName.c_str(), GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (hSerial == INVALID_HANDLE_VALUE) return "PORT_ERROR";

    DCB dcbSerialParams = {0};
    dcbSerialParams.DCBlength = sizeof(dcbSerialParams);
    GetCommState(hSerial, &dcbSerialParams);
    dcbSerialParams.BaudRate = CBR_115200;
    dcbSerialParams.ByteSize = 8;
    dcbSerialParams.StopBits = ONESTOPBIT;
    dcbSerialParams.Parity = NOPARITY;
    SetCommState(hSerial, &dcbSerialParams);

    COMMTIMEOUTS timeouts = {0};
    timeouts.ReadIntervalTimeout = 50;
    timeouts.ReadTotalTimeoutConstant = 500;
    timeouts.ReadTotalTimeoutMultiplier = 10;
    timeouts.WriteTotalTimeoutConstant = 50;
    timeouts.WriteTotalTimeoutMultiplier = 10;
    SetCommTimeouts(hSerial, &timeouts);

    cout << "[System] Waiting 2 seconds for ESP32 to boot..." << endl;
    Sleep(2000);
    PurgeComm(hSerial, PURGE_RXCLEAR | PURGE_TXCLEAR);

    string cmd = "SEND_KEY\n";
    DWORD written;
    WriteFile(hSerial, cmd.c_str(), (DWORD)cmd.length(), &written, NULL);

    Sleep(200);
    char buf[64] = {0};
    DWORD read;
    if (ReadFile(hSerial, buf, sizeof(buf) - 1, &read, NULL) && read > 0) {
        string key = string(buf);
        key.erase(key.find_last_not_of(" \n\r\t") + 1);
        key.erase(0, key.find_first_not_of(" \n\r\t"));
        CloseHandle(hSerial);
        return key;
    }

    CloseHandle(hSerial);
    return "NO_RESPONSE";
}

// ======================== MAIN MENU ========================

int main() {
    initializeDatabase();
    int choice;
    string port = "\\\\.\\COM9";   // <--- CHANGE TO YOUR ESP32 COM PORT

    while (true) {
        cout << "\n========== RETAIL INVENTORY MANAGEMENT SYSTEM ==========\n";
        cout << "  1. Hardware Search (Request Key from ESP32)\n";
        cout << "  2. Manual Add Product\n";
        cout << "  3. Update Product\n";
        cout << "  4. Delete Product\n";
        cout << "  5. Display All Products\n";
        cout << "  6. Exit\n";
        cout << "========================================================\n";
        cout << "Selection: ";
        cin >> choice;

        if (choice == 1) {
            cout << "[Action] Signaling ESP32..." << endl;
            string key = requestKeyFromESP32(port);
            if (key == "PORT_ERROR") {
                cout << "[Error] Cannot open " << port << ". Check COM port number and close Serial Monitor.\n";
            } else if (key == "NO_RESPONSE") {
                cout << "[Error] ESP32 did not respond. Check wiring and ESP32 code.\n";
            } else {
                cout << "[Hardware] ESP32 Sent Key: [" << key << "]" << endl;
                searchByID(key);
            }
        } 
        else if (choice == 2) {
            string id, name, qty, price;
            cout << "Product ID: "; cin >> id;
            cout << "Product Name: "; cin >> name;
            cout << "Quantity: "; cin >> qty;
            cout << "Price: $"; cin >> price;
            appendRecord(id + "," + name + "," + qty + "," + price);
        }
        else if (choice == 3) {
            string id, name, qty, price;
            cout << "Product ID to update: "; cin >> id;
            cout << "New Name: "; cin >> name;
            cout << "New Quantity: "; cin >> qty;
            cout << "New Price: $"; cin >> price;
            updateRecord(id, id + "," + name + "," + qty + "," + price);
        }
        else if (choice == 4) {
            string id;
            cout << "Product ID to delete: "; cin >> id;
            deleteProductByID(id);
        }
        else if (choice == 5) {
            displayAllProducts();
        }
        else if (choice == 6) {
            cout << "Exiting system. Goodbye!\n";
            break;
        }
        else {
            cout << "Invalid choice. Please enter 1-6.\n";
        }
    }
    return 0;
}

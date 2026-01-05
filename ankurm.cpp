#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

class Record {
public:
    int id;
    string name;
    int age;

    void input() {
        cout << "Enter ID   : ";
        cin >> id;
        cin.ignore();
        cout << "Enter Name : ";
        getline(cin, name);
        cout << "Enter Age  : ";
        cin >> age;
    }

    void display() const {
        cout << "ID: " << id << ", Name: " << name << ", Age: " << age << endl;
    }
};

class MiniDatabase {
private:
    vector<Record> records;
    const string filename = "database.txt";

public:
    MiniDatabase() {
        loadFromFile();
    }

    // LOAD DATA FROM FILE
    void loadFromFile() {
        ifstream file(filename);
        Record r;
        while (file >> r.id) {
            file.ignore();
            getline(file, r.name);
            file >> r.age;
            records.push_back(r);
        }
        file.close();
    }

    // SAVE DATA TO FILE
    void saveToFile() {
        ofstream file(filename);
        for (const auto& r : records) {
            file << r.id << endl;
            file << r.name << endl;
            file << r.age << endl;
        }
        file.close();
    }

    // CREATE
    void addRecord() {
        Record r;
        r.input();
        records.push_back(r);
        saveToFile();
        cout << "Record added successfully.\n";
    }

    // READ
    void viewRecords() const {
        if (records.empty()) {
            cout << "No records found.\n";
            return;
        }
        cout << "\n--- Database Records ---\n";
        for (const auto& r : records)
            r.display();
    }

    // UPDATE
    void updateRecord() {
        int searchId;
        cout << "Enter ID to update: ";
        cin >> searchId;

        for (auto& r : records) {
            if (r.id == searchId) {
                cout << "Enter new details:\n";
                r.input();
                saveToFile();
                cout << "Record updated successfully.\n";
                return;
            }
        }
        cout << "Record not found.\n";
    }

    // DELETE
    void deleteRecord() {
        int searchId;
        cout << "Enter ID to delete: ";
        cin >> searchId;

        for (auto it = records.begin(); it != records.end(); ++it) {
            if (it->id == searchId) {
                records.erase(it);
                saveToFile();
                cout << "Record deleted successfully.\n";
                return;
            }
        }
        cout << "Record not found.\n";
    }
};

int main() {
    MiniDatabase db;
    int choice;

    cout << "===== Mini Database System (With File Handling) =====\n";

    do {
        cout << "\n1. Add Record";
        cout << "\n2. View Records";
        cout << "\n3. Update Record";
        cout << "\n4. Delete Record";
        cout << "\n5. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: db.addRecord(); break;
            case 2: db.viewRecords(); break;
            case 3: db.updateRecord(); break;
            case 4: db.deleteRecord(); break;
            case 5: cout << "Exiting system...\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 5);

    return 0;
}

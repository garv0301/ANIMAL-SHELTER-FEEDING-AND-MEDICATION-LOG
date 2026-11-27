#include <iostream>
#include <fstream>
#include <string>
using namespace std;
enum MenuOption {
    ADD_RECORD = 1,
    DISPLAY_ALL,
    SEARCH_RECORD,
    UPDATE_RECORD,
    SHOW_TOTAL,
    EXIT_PROGRAM
};
inline char toUpperCase(char c) {
    if (c >= 'a' && c <= 'z') return c - 'a' + 'A';
    return c;
}
void copyText(char *dest, const char *src, int size) {
    int i = 0;
    while (*(src + i) != '\0' && i < size - 1) {
        *(dest + i) = *(src + i);
        i++;
    }
    while (i < size) {          
        *(dest + i) = '\0';
        i++;
    }
}

class Animal {
private:
    int id;
    char name[30];
    char type[30];
    float food;
    char medicine[30];
    char status;
    static int cnt;             
public:
    Animal() : id(0), food(0.0f), status('N') {
        copyText(name, "", sizeof(name));
        copyText(type, "", sizeof(type));
        copyText(medicine, "None", sizeof(medicine));
    }

    Animal(int i, const char n[], const char t[], float f = 0.0f,
           const char m[] = "None", char s = 'N')
        : id(i), food(f), status(s) {
        copyText(name, n, sizeof(name));
        copyText(type, t, sizeof(type));
        copyText(medicine, m, sizeof(medicine));
    }

    Animal(const Animal &a) : id(a.id), food(a.food), status(a.status) {
        copyText(name, a.name, sizeof(name));
        copyText(type, a.type, sizeof(type));
        copyText(medicine, a.medicine, sizeof(medicine));
    }
    ~Animal() {}
    int getId() const {
        return id;
    }
    bool operator==(int searchId) const {
        return id == searchId;
    }
    void setUpdatedDetails(float food, const char medicine[], char status) {
        this->food = food;
        copyText(this->medicine, medicine, sizeof(this->medicine));
        this->status = status;
    }
    friend ostream &operator<<(ostream &out, const Animal &a);

    static void setCount(int n) {
        cnt = n;
    }

    static void increaseCount() {
        ++cnt;
    }

    static int getCount() {
        return cnt;
    }
};

int Animal::cnt = 0;

ostream &operator<<(ostream &out, const Animal &a) {
    out.setf(ios::left);            
    out.width(8);  out << a.id;
    out.width(20); out << a.name;
    out.width(18); out << a.type;
    out.setf(ios::fixed);          
    out.precision(2);
    out.width(12); out << a.food;
    out.width(20); out << a.medicine;
    out << a.status;
    return out;
}

const char *FILE_NAME = "data/records.dat";
void printHeader() {
    string line;
    line.assign(83, '-');
    cout.setf(ios::left);
    cout.width(8);  cout << "ID";
    cout.width(20); cout << "Name";
    cout.width(18); cout << "Type";
    cout.width(12); cout << "Food(kg)";
    cout.width(20); cout << "Medicine";
    cout << "Given\n";
    cout << line << '\n';
}

bool readText(const char *prompt, string &text, int maxLen) {
    cout << prompt;
    getline(cin, text);
    int len = text.length();
    if (cin.fail() || len == 0 || len > maxLen) {
        cout << "Invalid input. Enter 1 to " << maxLen << " characters.\n";
        cin.clear();
        return false;
    }
    return true;
}

bool readCareDetails(float &food, string &medicine, char &status) {
    cout << "Enter daily food quantity in kg: ";
    if (!(cin >> food) || food < 0) {
        cout << "Food quantity must be a non-negative number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }
    cin.ignore(1000, '\n');

    if (!readText("Enter medicine name (or None): ", medicine, 29)) {
        return false;
    }

    cout << "Was medicine given? (Y/N): ";
    if (!(cin >> status)) {
        cout << "Invalid status.\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }
    cin.ignore(1000, '\n');
    status = toUpperCase(status);
    if (status != 'Y' && status != 'N') {
        cout << "Status must be Y or N.\n";
        return false;
    }
    return true;
}

bool fileExistsAndCounts() {
    ifstream in(FILE_NAME, ios::binary | ios::ate);
    if (!in.is_open()) {
        Animal::setCount(0);
        return true;
    }

    long bytes = in.tellg();   
    in.close();

    long recSize = sizeof(Animal);
    if (bytes < 0 || bytes % recSize != 0) {
        cout << "File size is invalid. Please check records.dat.\n";
        return false;
    }

    int total = bytes / recSize;
    Animal::setCount(total);
    return true;
}

bool idExists(int searchId) {
    ifstream in(FILE_NAME, ios::binary);
    if (!in.is_open()) return false;

    Animal temp;
    while (in.read((char *)&temp, sizeof(Animal))) {
        if (temp == searchId) {
            in.close();
            return true;
        }
    }
    in.close();
    return false;
}

void addAnimal() {
    int id;
    string name, type, medicine;
    float food;
    char status;

    cout << "Enter positive animal ID: ";
    if (!(cin >> id) || id <= 0) {
        cout << "Invalid ID. Enter a positive integer.\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    cin.ignore(1000, '\n');

    if (idExists(id)) {
        cout << "Duplicate ID. This animal record already exists.\n";
        return;
    }

    if (!readText("Enter animal name (max 29 characters): ", name, 29)) return;
    if (!readText("Enter animal type (max 29 characters): ", type, 29)) return;
    if (!readCareDetails(food, medicine, status)) {
        cout << "Record not saved.\n";
        return;
    }

    Animal a(id, name.c_str(), type.c_str(), food, medicine.c_str(), status);

    ofstream out;
    out.open(FILE_NAME, ios::binary | ios::app);
    if (!out.is_open()) {
        cout << "Cannot open file. Create the data folder beside the program.\n";
        return;
    }
    out.write((const char *)&a, sizeof(Animal));
    if (!out) {
        cout << "Error while saving the record.\n";
        out.close();
        return;
    }
    out.close();

    Animal::increaseCount();
    cout << "Animal record saved in file.\n";
}

void displayAll() {
    if (Animal::getCount() == 0) {
        cout << "No records available.\n";
        return;
    }

    ifstream in(FILE_NAME, ios::binary);
    if (!in.is_open()) {
        cout << "No records available.\n";
        return;
    }

    Animal temp;
    printHeader();

    while (in.read((char *)&temp, sizeof(Animal))) {
        cout << temp << '\n';
    }
    in.close();
}

void searchAnimal() {
    int searchId;
    cout << "Enter animal ID to search: ";
    if (!(cin >> searchId)) {
        cout << "Invalid ID.\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    cin.ignore(1000, '\n');

    ifstream in(FILE_NAME, ios::binary);
    if (!in.is_open()) {
        cout << "No records available.\n";
        return;
    }

    Animal temp;
    int position = 0;
    while (in.read((char *)&temp, sizeof(Animal))) {
        if (temp == searchId) {
            in.clear();
            long offset = position * sizeof(Animal);
            in.seekg(offset, ios::beg);

            Animal found;
            if (in.read((char *)&found, sizeof(Animal))) {
                cout << "\nRecord found:\n";
                printHeader();
                cout << found << '\n';
            }
            in.close();
            return;
        }
        ++position;
    }
    in.close();
    cout << "Animal record not found.\n";
}

void updateAnimal() {
    int searchId;
    cout << "Enter animal ID to update: ";
    if (!(cin >> searchId)) {
        cout << "Invalid ID.\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    cin.ignore(1000, '\n');

    fstream file(FILE_NAME, ios::binary | ios::in | ios::out);
    if (!file.is_open()) {
        cout << "No records file found.\n";
        return;
    }

    Animal temp;
    int position = 0;
    while (file.read((char *)&temp, sizeof(Animal))) {
        if (temp == searchId) {
            cout << "\nOld record:\n";
            printHeader();
            cout << temp << '\n';

            float newFood;
            string newMedicine;
            char newStatus;
            if (!readCareDetails(newFood, newMedicine, newStatus)) {
                cout << "Update cancelled.\n";
                file.close();
                return;
            }

            Animal updated(temp);      
            updated.setUpdatedDetails(newFood, newMedicine.c_str(), newStatus);
            file.clear();
            long offset = position * sizeof(Animal);
            file.seekp(offset, ios::beg);
            file.write((const char *)&updated, sizeof(Animal));

            if (file) {
                cout << "\nUpdated record:\n";
                printHeader();
                cout << updated << '\n';
                cout << "Record updated successfully in file.\n";
            } else {
                cout << "Error while updating the record.\n";
            }
            file.close();
            return;
        }
        ++position;
    }
    file.close();
    cout << "Animal record not found.\n";
}

int main() {
    cout << "============================================\n";
    cout << " ANIMAL SHELTER FEEDING AND MEDICATION LOG\n";
    cout << "============================================\n";

    if (!fileExistsAndCounts()) return 1;
    cout << "Records already in file = " << Animal::getCount() << '\n';

    int choice = 0;
    do {
        cout << "\n----------- MAIN MENU -----------\n";
        cout << "1. Add Animal Record\n";
        cout << "2. Display All Records\n";
        cout << "3. Search Animal by ID (seekg)\n";
        cout << "4. Update Feeding/Medication (seekp)\n";
        cout << "5. Show Total Records\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cout << "Please enter a valid menu number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
            case ADD_RECORD:    addAnimal(); break;
            case DISPLAY_ALL:   displayAll(); break;
            case SEARCH_RECORD: searchAnimal(); break;
            case UPDATE_RECORD: updateAnimal(); break;
            case SHOW_TOTAL:    cout << "Total animal records = " << Animal::getCount() << '\n'; break;
            case EXIT_PROGRAM:  cout << "Program closed. Records remain saved in the file.\n"; break;
            default:            cout << "Invalid choice. Select 1 to 6.\n";
        }
    } while (choice != EXIT_PROGRAM);

    return 0;
}


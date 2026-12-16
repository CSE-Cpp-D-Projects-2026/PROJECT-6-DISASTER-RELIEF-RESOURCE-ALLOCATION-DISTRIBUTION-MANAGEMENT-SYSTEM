#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <limits>
using namespace std;
class Disaster {
private:
    int id;
    string name, location, contact;
    int families;
    int severity; // 1 = Low, 2 = Medium, 3 = High, 4 = Critical
public:
    Disaster() : id(0), families(0), severity(1) {}
    Disaster(int i, string n, string l, string c, int f, int s)
        : id(i), name(n), location(l), contact(c), families(f), severity(s) {}

    int getId() const { return id; }
    int getSeverity() const { return severity; }
    string getName() const { return name; }
    string getLocation() const { return location; }
    int getFamilies() const { return families; }

    void modify() {
        cout << "Enter new area name: "; getline(cin, name);
        cout << "Enter new location: "; getline(cin, location);
        cout << "Enter contact number: "; getline(cin, contact);
        families = readNumber("Enter family count: ", 1, 100000);
        severity = readNumber("Severity (1-Low, 2-Medium, 3-High, 4-Critical): ", 1, 4);
    }

    static int readNumber(const string &message, int low, int high) {
        int value;
        while (true) {
            cout << message;
            if (cin >> value && value >= low && value <= high) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            cout << "Invalid input. Try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    void display() const {
        cout << left << setw(8) << id << setw(22) << name << setw(22) << location
             << setw(12) << families << setw(12) << severity << contact << '\n';
    }

    string toFile() const {
        ostringstream out;
        out << id << '|' << name << '|' << location << '|' << contact << '|'
            << families << '|' << severity;
        return out.str();
    }
};

struct ReliefRequest {
    int requestId, areaId, quantity, priority;
    string item, status;
};

struct Resource {
    string item, unit;
    int quantity;
    string storage;
};

struct Distribution {
    int requestId, areaId, quantity;
    string item, destination, vehicle, date;
};

class ReliefSystem {
private:
    vector<Disaster> areas;
    vector<ReliefRequest> requests;
    vector<Resource> stock;
    vector<Distribution> history;
    int nextRequestId = 1;

    int findArea(int id) const {
        for (int i = 0; i < (int)areas.size(); ++i)
            if (areas[i].getId() == id) return i;
        return -1;
    }
    int findRequest(int id) const {
        for (int i = 0; i < (int)requests.size(); ++i)
            if (requests[i].requestId == id) return i;
        return -1;
    }
    int findStock(const string &item) const {
        for (int i = 0; i < (int)stock.size(); ++i)
            if (stock[i].item == item) return i;
        return -1;
    }
    static string readText(const string &message) {
        string value;
        do {
            cout << message;
            getline(cin, value);
            if (value.empty()) cout << "This field cannot be empty.\n";
        } while (value.empty() || value.find('|') != string::npos);
        return value;
    }
    static int readInt(const string &message, int low, int high) {
        return Disaster::readNumber(message, low, high);
    }
    void saveAreas() const {
        ofstream file("areas.txt");
        if (!file) throw runtime_error("Unable to save areas.txt");
        for (const auto &a : areas) file << a.toFile() << '\n';
    }
    void saveRequests() const {
        ofstream file("requests.txt");
        if (!file) throw runtime_error("Unable to save requests.txt");
        for (const auto &r : requests)
            file << r.requestId << '|' << r.areaId << '|' << r.item << '|'
                 << r.quantity << '|' << r.priority << '|' << r.status << '\n';
    }
    void saveStock() const {
        ofstream file("stock.txt");
        if (!file) throw runtime_error("Unable to save stock.txt");
        for (const auto &s : stock)
            file << s.item << '|' << s.unit << '|' << s.quantity << '|' << s.storage << '\n';
    }
    void saveHistory() const {
        ofstream file("distribution_history.txt");
        if (!file) throw runtime_error("Unable to save distribution_history.txt");
        for (const auto &d : history)
            file << d.requestId << '|' << d.areaId << '|' << d.item << '|'
                 << d.quantity << '|' << d.destination << '|' << d.vehicle << '|' << d.date << '\n';
    }
    static vector<string> split(const string &line) {
        vector<string> fields;
        string field;
        stringstream ss(line);
        while (getline(ss, field, '|')) fields.push_back(field);
        return fields;
    }
    void loadData() {
        string line;
        ifstream aFile("areas.txt");
        while (getline(aFile, line)) {
            try {
                auto f = split(line);
                if (f.size() == 6)
                    areas.emplace_back(stoi(f[0]), f[1], f[2], f[3], stoi(f[4]), stoi(f[5]));
            } catch (...) { cout << "Skipped an invalid area record.\n"; }
        }
        ifstream rFile("requests.txt");
        while (getline(rFile, line)) {
            try {
                auto f = split(line);
                if (f.size() == 6) {
                    ReliefRequest r{stoi(f[0]), stoi(f[1]), stoi(f[3]), stoi(f[4]), f[2], f[5]};
                    requests.push_back(r);
                    nextRequestId = max(nextRequestId, r.requestId + 1);
                }
            } catch (...) { cout << "Skipped an invalid request record.\n"; }
        }
        ifstream sFile("stock.txt");
        while (getline(sFile, line)) {
            try {
                auto f = split(line);
                if (f.size() == 4) stock.push_back({f[0], f[1], stoi(f[2]), f[3]});
            } catch (...) { cout << "Skipped an invalid stock record.\n"; }
        }
        ifstream hFile("distribution_history.txt");
        while (getline(hFile, line)) {
            try {
                auto f = split(line);
                if (f.size() == 7)
                    history.push_back({stoi(f[0]), stoi(f[1]), stoi(f[3]), f[2], f[4], f[5], f[6]});
            } catch (...) { cout << "Skipped an invalid history record.\n"; }
        }
    }

public:
    ReliefSystem() { loadData(); }

    void addArea() {
        int id = readInt("Enter Area ID: ", 1, 999999);
        if (findArea(id) != -1) throw runtime_error("Duplicate Area ID. Record rejected.");
        string name = readText("Enter affected area name: ");
        string location = readText("Enter location: ");
        string contact = readText("Enter contact number: ");
        int families = readInt("Enter number of families: ", 1, 100000);
        int severity = readInt("Severity (1-Low, 2-Medium, 3-High, 4-Critical): ", 1, 4);
        areas.emplace_back(id, name, location, contact, families, severity);
        saveAreas();
        cout << "Affected area registered successfully.\n";
    }

    void modifyArea() {
        int id = readInt("Enter Area ID to modify: ", 1, 999999);
        int pos = findArea(id);
        if (pos == -1) throw runtime_error("Area not found.");
        areas[pos].modify();
        saveAreas();
        cout << "Area details updated.\n";
    }

    void searchArea() const {
        int id = readInt("Enter Area ID to search: ", 1, 999999);
        int pos = findArea(id);
        if (pos == -1) cout << "Area not found.\n";
        else { cout << "ID     Name                  Location              Families    Severity    Contact\n"; areas[pos].display(); }
    }

    void displayAreas() const {
        if (areas.empty()) { cout << "No affected areas registered.\n"; return; }
        cout << "ID     Name                  Location              Families    Severity    Contact\n";
        for (const auto &a : areas) a.display();
    }

    void addRequest() {
        int areaId = readInt("Enter Area ID: ", 1, 999999);
        int pos = findArea(areaId);
        if (pos == -1) throw runtime_error("Unknown Area ID.");
        string item = readText("Enter required item (food/water/medicine/shelter): ");
        int qty = readInt("Enter required quantity: ", 1, 1000000);
        int priority = readInt("Priority (1-Low, 2-Medium, 3-High, 4-Critical): ", 1, 4);
        requests.push_back({nextRequestId++, areaId, qty, priority, item, "PENDING"});
        saveRequests();
        cout << "Request registered. Request ID: " << nextRequestId - 1 << '\n';
    }

    void modifyRequest() {
        int id = readInt("Enter Request ID to modify: ", 1, 999999);
        int pos = findRequest(id);
        if (pos == -1) throw runtime_error("Request not found.");
        if (requests[pos].status != "PENDING") throw runtime_error("Only pending requests can be modified.");
        requests[pos].item = readText("Enter new required item: ");
        requests[pos].quantity = readInt("Enter new quantity: ", 1, 1000000);
        requests[pos].priority = readInt("Priority (1-Low to 4-Critical): ", 1, 4);
        saveRequests();
        cout << "Request updated.\n";
    }

    void displayRequests(bool pendingOnly = false) const {
        cout << "Request ID  Area ID  Item                 Quantity  Priority  Status\n";
        bool found = false;
        for (const auto &r : requests) {
            if (!pendingOnly || r.status == "PENDING") {
                cout << left << setw(12) << r.requestId << setw(9) << r.areaId
                     << setw(21) << r.item << setw(10) << r.quantity
                     << setw(10) << r.priority << r.status << '\n';
                found = true;
            }
        }
        if (!found) cout << "No matching requests.\n";
    }

    void addStock() {
        string item = readText("Enter item name: ");
        string unit = readText("Enter unit (kg/litre/box/etc.): ");
        int qty = readInt("Enter quantity to add: ", 1, 10000000);
        string storage = readText("Enter storage location: ");
        int pos = findStock(item);
        if (pos == -1) stock.push_back({item, unit, qty, storage});
        else { stock[pos].quantity += qty; stock[pos].unit = unit; stock[pos].storage = storage; }
        saveStock();
        cout << "Stock updated successfully.\n";
    }

    void updateStock() {
        string item = readText("Enter item name to update: ");
        int pos = findStock(item);
        if (pos == -1) throw runtime_error("Item not found in inventory.");
        stock[pos].quantity = readInt("Enter corrected available quantity: ", 0, 10000000);
        stock[pos].storage = readText("Enter storage location: ");
        saveStock();
        cout << "Inventory record updated.\n";
    }

    void displayStock() const {
        if (stock.empty()) { cout << "Inventory is empty.\n"; return; }
        cout << left << setw(22) << "Item" << setw(12) << "Unit" << setw(14) << "Quantity" << "Storage\n";
        for (const auto &s : stock)
            cout << setw(22) << s.item << setw(12) << s.unit << setw(14) << s.quantity << s.storage << '\n';
    }

    void allocateAndDispatch() {
        vector<int> order;
        for (int i = 0; i < (int)requests.size(); ++i)
            if (requests[i].status == "PENDING") order.push_back(i);
        if (order.empty()) { cout << "There are no pending requests.\n"; return; }
        sort(order.begin(), order.end(), [&](int a, int b) {
            if (requests[a].priority != requests[b].priority)
                return requests[a].priority > requests[b].priority;
            return requests[a].requestId < requests[b].requestId;
        });
        cout << "Pending requests sorted by priority (highest first):\n";
        for (int index : order) {
            ReliefRequest &r = requests[index];
            int stockPos = findStock(r.item);
            if (stockPos == -1 || stock[stockPos].quantity == 0) {
                cout << "Request " << r.requestId << ": stock unavailable.\n";
                continue;
            }
            int amount = min(r.quantity, stock[stockPos].quantity);
            cout << "Request " << r.requestId << " needs " << r.quantity
                 << ", available " << stock[stockPos].quantity << ".\n";
            cout << "Quantity to dispatch (0 to skip, maximum " << amount << "): ";
            int dispatchQty = readInt("", 0, amount);
            if (dispatchQty == 0) continue;
            int areaPos = findArea(r.areaId);
            string destination = areas[areaPos].getLocation();
            string vehicle = readText("Enter vehicle number/name: ");
            string date = readText("Enter dispatch date (DD-MM-YYYY): ");
            stock[stockPos].quantity -= dispatchQty;
            history.push_back({r.requestId, r.areaId, dispatchQty, r.item, destination, vehicle, date});
            if (dispatchQty == r.quantity) r.status = "COMPLETED";
            else r.status = "PARTIAL";
            cout << "Dispatch recorded. Delivered: " << dispatchQty
                 << ", shortfall: " << (r.quantity - dispatchQty) << '\n';
        }
        saveStock(); saveRequests(); saveHistory();
    }

    void acknowledgeDistribution() {
        int id = readInt("Enter Request ID to acknowledge: ", 1, 999999);
        int pos = findRequest(id);
        if (pos == -1) throw runtime_error("Request not found.");
        if (requests[pos].status == "PENDING") throw runtime_error("No dispatch has been recorded for this request.");
        requests[pos].status = "ACKNOWLEDGED";
        saveRequests();
        cout << "Distribution acknowledgement saved.\n";
    }

    void beneficiaryHistory() const {
        int areaId = readInt("Enter Area ID: ", 1, 999999);
        if (findArea(areaId) == -1) throw runtime_error("Area not found.");
        cout << "Distribution history for Area " << areaId << ":\n";
        cout << "Request  Item                 Quantity  Destination           Vehicle       Date\n";
        bool found = false;
        for (const auto &d : history) if (d.areaId == areaId) {
            cout << left << setw(9) << d.requestId << setw(21) << d.item << setw(10) << d.quantity
                 << setw(22) << d.destination << setw(14) << d.vehicle << d.date << '\n';
            found = true;
        }
        if (!found) cout << "No distribution history for this area.\n";
    }

    void reports() const {
        cout << "\n--- RELIEF MANAGEMENT REPORTS ---\n";
        cout << "1. Pending requests\n2. Stock balance\n3. Area-wise distribution\n4. Shortages\n5. Resource utilization\n";
        int choice = readInt("Choose report: ", 1, 5);
        if (choice == 1) displayRequests(true);
        else if (choice == 2) displayStock();
        else if (choice == 3) {
            for (const auto &a : areas) {
                int total = 0;
                for (const auto &d : history) if (d.areaId == a.getId()) total += d.quantity;
                cout << "Area " << a.getId() << " - " << a.getName() << ": " << total << " units distributed\n";
            }
        } else if (choice == 4) {
            bool found = false;
            for (const auto &r : requests) if (r.status == "PARTIAL" || r.status == "PENDING") {
                cout << "Request " << r.requestId << ", Area " << r.areaId << ", " << r.item
                     << ", requested " << r.quantity << ", status " << r.status << '\n';
                found = true;
            }
            if (!found) cout << "No pending or partial shortages.\n";
        } else {
            for (const auto &s : stock) {
                int distributed = 0;
                for (const auto &d : history) if (d.item == s.item) distributed += d.quantity;
                cout << s.item << ": " << distributed << " units distributed; "
                     << s.quantity << " units currently available\n";
            }
        }
    }

    void saveAll() const { saveAreas(); saveRequests(); saveStock(); saveHistory(); }

    void menu() {
        int choice;
        do {
            cout << "\n==============================================\n";
            cout << " DISASTER RELIEF RESOURCE MANAGEMENT SYSTEM\n";
            cout << "==============================================\n";
            cout << "1. Register affected area\n2. Modify affected area\n3. Search affected area\n4. Display all areas\n";
            cout << "5. Register relief request\n6. Modify relief request\n7. Display requests\n";
            cout << "8. Add resources to inventory\n9. Update inventory\n10. Display stock\n";
            cout << "11. Priority allocation and dispatch\n12. Acknowledge distribution\n13. Beneficiary-wise history\n";
            cout << "14. Reports\n0. Save and Exit\n";
            choice = readInt("Enter your choice: ", 0, 14);
            try {
                switch (choice) {
                    case 1: addArea(); break;
                    case 2: modifyArea(); break;
                    case 3: searchArea(); break;
                    case 4: displayAreas(); break;
                    case 5: addRequest(); break;
                    case 6: modifyRequest(); break;
                    case 7: displayRequests(); break;
                    case 8: addStock(); break;
                    case 9: updateStock(); break;
                    case 10: displayStock(); break;
                    case 11: allocateAndDispatch(); break;
                    case 12: acknowledgeDistribution(); break;
                    case 13: beneficiaryHistory(); break;
                    case 14: reports(); break;
                    case 0: saveAll(); cout << "Data saved. Thank you.\n"; break;
                }
            } catch (const exception &e) {
                cout << "[ERROR] " << e.what() << '\n';
            }
        } while (choice != 0);
    }
};

int main() {
    try {
        ReliefSystem system;
        system.menu();
    } catch (const exception &e) {
        cout << "Program error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}

#include <iostream>
#include <string>

using namespace std;

// OOP: Encapsulation - Private data members
class exp_data {
private:
    string category;
    string description;
    string date;
    int amount;

public:
    exp_data* next;

    exp_data(string c, string d, string dt, int amt) {
        category = c;
        description = d;
        date = dt;
        amount = amt;
        next = nullptr;
    }

    // Getters for OOP structure
    string getCategory() { return category; }
    string getDesc() { return description; }
    string getDate() { return date; }
    int getAmount() { return amount; }

    // Setter for Sorting logic
    void setData(string c, string d, string dt, int amt) {
        category = c;
        description = d;
        date = dt;
        amount = amt;
    }
};

class exp_manager {
private:
    exp_data* head;

public:
    exp_manager() { head = nullptr; }

    // OOP: Destructor to clean memory
    ~exp_manager() {
        exp_data* current = head;
        while (current != nullptr) {
            exp_data* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    // DSA: Add at End
    void add_exp(string c, string d, string dt, int amt) {
        exp_data* e = new exp_data(c, d, dt, amt);
        if (head == nullptr) {
            head = e;
        } else {
            exp_data* temp = head;
            while (temp->next != nullptr) temp = temp->next;
            temp->next = e;
        }
        cout << "Expense Added Successfully!" << endl;
    }

    // DSA: Linear Search by Category
    void search_by_category(string cat) {
        if (head == nullptr) {
            cout << "No data to search." << endl;
            return;
        }
        bool found = false;
        exp_data* temp = head;
        cout << "\n--- Search Results for: " << cat << " ---" << endl;
        while (temp != nullptr) {
            if (temp->getCategory() == cat) {
                cout << temp->getDate() << " | " << temp->getAmount() << " Rs | " << temp->getDesc() << endl;
                found = true;
            }
            temp = temp->next;
        }
        if (!found) cout << "No expenses found in this category." << endl;
    }

    // DSA: Bubble Sort (By Amount)
    void sort_by_amount() {
        if (head == nullptr || head->next == nullptr) return;
        bool swapped;
        exp_data* ptr1;
        exp_data* lptr = nullptr;

        do {
            swapped = false;
            ptr1 = head;
            while (ptr1->next != lptr) {
                if (ptr1->getAmount() > ptr1->next->getAmount()) {
                    // Swapping data
                    string tCat = ptr1->getCategory();
                    string tDesc = ptr1->getDesc();
                    string tDate = ptr1->getDate();
                    int tAmt = ptr1->getAmount();

                    ptr1->setData(ptr1->next->getCategory(), ptr1->next->getDesc(), ptr1->next->getDate(), ptr1->next->getAmount());
                    ptr1->next->setData(tCat, tDesc, tDate, tAmt);
                    swapped = true;
                }
                ptr1 = ptr1->next;
            }
            lptr = ptr1;
        } while (swapped);
        cout << "Sorted by amount (Low to High)!" << endl;
    }

    // DSA: Delete by Description
    void delete_exp(string desc) {
        if (head == nullptr) return;
        if (head->getDesc() == desc) {
            exp_data* temp = head;
            head = head->next;
            delete temp;
            cout << "Record Deleted!" << endl;
            return;
        }
        exp_data* curr = head;
        exp_data* prev = nullptr;
        while (curr != nullptr && curr->getDesc() != desc) {
            prev = curr;
            curr = curr->next;
        }
        if (curr == nullptr) {
            cout << "Description not found!" << endl;
            return;
        }
        prev->next = curr->next;
        delete curr;
        cout << "Record Deleted!" << endl;
    }

    void display_all() {
        if (head == nullptr) {
            cout << "No expenses found!" << endl;
            return;
        }
        exp_data* temp = head;
        cout << "\n--- ALL RECORDS ---" << endl;
        while (temp != nullptr) {
            cout << temp->getCategory() << " | Rs " << temp->getAmount() << " | " << temp->getDate() << " | " << temp->getDesc() << endl;
            temp = temp->next;
        }
    }
};

int main() {
    exp_manager manager;
    int choice;
    while (true) {
        cout << "\n1. Add 2. Display 3. Search 4. Sort 5. Delete 6. Exit\nChoice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: {
                string c, d, dt; int a;
                cout << "Category: "; getline(cin, c);
                cout << "Date: "; getline(cin, dt);
                cout << "Description: "; getline(cin, d);
                cout << "Amount: "; cin >> a;
                manager.add_exp(c, d, dt, a);
                break;
            }
            case 2: manager.display_all(); break;
            case 3: {
                string c;
                cout << "Enter category to search: "; getline(cin, c);
                manager.search_by_category(c);
                break;
            }
            case 4: manager.sort_by_amount(); break;
            case 5: {
                string d;
                cout << "Enter description to delete: "; getline(cin, d);
                manager.delete_exp(d);
                break;
            }
            case 6: return 0;
            default: cout << "Invalid Option!";
        }
    }
}
#include <iostream>
using namespace std;

class webpage{
    private:
        string url;
        int data;
        float recent_time;
        

    public:
        webpage* next; // Pointer to the next webpage
        webpage* prev; // Pointer to the previous webpage
        webpage(string u, float s) : url(u),recent_time(s) {}
        webpage(): url(""), recent_time(0) {}
        void display() {
            cout << "URL: " << url <<" Data: "<< data << "last visit "<<recent_time << endl;
        }

        void setNode() {
            cout << "Enter url of node "<< endl;
            cin >> url;
            cout << "Enter data of node " << endl;
            cin >> data;
            cout << "Enter recent time of node " << endl;
            cin >> recent_time;
        }    
        string getUrl() {
            return url;
        }
        
        float getTime() {
            return recent_time;
        }
};

class browser{
    private:
        webpage* head;
        webpage* current;
        int count=0;
    public:
    browser() : head(nullptr) {
    }
    void addPage() {
        webpage* newPage = new webpage();
        newPage->setNode();
        if (head == nullptr) {
            head = newPage;
            count++; // Initialize count to 1 for the first page
        } else {
            webpage* temp = head;
            while (temp->next != NULL) {
                temp = temp->next; // Traverse to the end
            }
            temp->next = newPage; // Add new page at the end
            temp->next->prev = temp; // Set the previous pointer of the new page
            count++; // Increment the count for each new page
        }
        current = newPage; // Set current to the newly added page
        current->display();
    }
    void traverse(int n) {
        if (count == 0 ||head == nullptr) {
            cout << "No pages to traverse." << endl;
            return;
        }
        else{
            if (n== 0) {
                current = current->prev;
                current->display();
            }
            else if (n == 1) {
                current = head;
                current->display();
            }
            else if (n == 2) {
                current = current->next;
                if (current != nullptr) {
                    current->display();
                } else {
                    cout << "No next page available." << endl;
                    current = head; // Reset to head if no next page
                    current->display();
                }
            } 
        }
    }
    void deletePage() {
        cout<<"Do you want to delete the current page? (1 for Yes, 0 for No): ";
        int choice;
        cin >> choice;
        if (choice == 1) {
            if (current == nullptr) {
                cout << "No current page to delete." << endl;
                current = head; // Reset to head if no current page
                current->display();
                return;
            }
            if (current->prev != nullptr && current->next != nullptr) {
                current->prev->next = current->next; // Bypass the current page
                delete current; // Delete the current page
                current=head; // Reset current to head
                current->display();
            } else if(current == head) {
                head = current->next; // If it's the head, update head
                delete current; // Delete the current page
                current= head; // Reset current to head
                current->display();
                return;
            } else if (current->next == nullptr) {
                current->prev->next = nullptr; // If it's the last page, set next of previous to nullptr
                delete current; // Delete the current page
                current = head; // Reset current to head
                current->display();
            }
    
        }
    }
    void searchPage() {
        cout << "Enter the URL to search: ";
        string searchUrl;
        cin >> searchUrl;
        webpage* temp = head;
        while (temp != nullptr) {
            if (temp->getUrl() == searchUrl) {
                cout << "Page found: ";
                temp->display();
                return;
            }
            temp = temp->next;
        }
        cout << "Page not found." << endl;
    }
    void displayAllPages() {
        if (head == nullptr) {
            cout << "No pages to display." << endl;
            return;
        }
        webpage* temp = head;
        while (temp != nullptr) {
            temp->display();
            temp = temp->next;
        }
    }


};

int main() {
    browser b;
    int choice;
    do {
        cout << "1. Add Page\n2. Traverse Pages\n3. Delete Page\n4. Search Page\n5. Display All Pages\n6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                b.addPage();
                break;
            case 2: {
                int n;
                cout << "Enter 0 for previous, 1 for first, 2 for next: ";
                cin >> n;
                b.traverse(n);
                break;
            }
            case 3:
                b.deletePage();
                break;
            case 4:
                b.searchPage();
                break;
            case 5:
                b.displayAllPages();
                break;
            case 6:
                cout << "Exiting the browser." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
            }
    } while (choice != 6);
    return 0;
}
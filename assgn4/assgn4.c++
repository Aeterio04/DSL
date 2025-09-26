#include <iostream>
#include <string>

using namespace std;

class Media {
private:
    int media_id;
    string media_title;
    float media_duration;
    static int number;
public:
    Media* next;
    Media() {
        next = nullptr;
        number++;
        media_id = number;
    }
    void input_media() {
        cout << "What is the title of the song? " << endl;
        cin.ignore();
        getline(cin, media_title);
        cout << "What is the duration of the song?" << endl;
        cout << "How many minutes: ";
        cin >> media_duration;
    }
    void output_media() {
        cout << "Media Details are:\n ID: " << media_id << "\n Name: " << media_title << "\n Duration: " << media_duration << " minutes\n";
    }
};

int Media::number = 0;

class Cassette {
private:
    Media* head = nullptr;
    int len = 0;
public:
    void insert_at_pos(int posn) {
        if (posn < 1 || posn > len + 1) {
            cout << "Invalid position. Please enter a position between 1 and " << len + 1 << "." << endl;
            return;
        }

        Media* newmedia = new Media;
        newmedia->input_media();

        if (posn == 1) {
            newmedia->next = head;
            head = newmedia;
        } else {
            Media* temp = head;
            for (int i = 1; i < posn - 1; ++i) {
                temp = temp->next;
            }
            newmedia->next = temp->next;
            temp->next = newmedia;
        }
        len++;
        cout << "Media inserted successfully!" << endl;
    }

    void delete_at_pos(int posn) {
        if (head == nullptr) {
            cout << "List is empty." << endl;
            return;
        }
        if (posn < 1 || posn > len) {
            cout << "Invalid position for deletion. Please enter a position between 1 and " << len << "." << endl;
            return;
        }
        
        Media* temp_to_delete;
        if (posn == 1) {
            temp_to_delete = head;
            head = head->next;
        } else {
            Media* temp = head;
            for (int i = 1; i < posn - 1; ++i) {
                temp = temp->next;
            }
            temp_to_delete = temp->next;
            temp->next = temp_to_delete->next;
        }
        delete temp_to_delete;
        len--;
        cout << "Media deleted successfully!" << endl;
    }

    void display_all() {
        if (head == nullptr) {
            cout << "The cassette is empty." << endl;
            return;
        }
        Media* temp = head;
        cout << "--- Cassette Contents ---" << endl;
        while (temp != nullptr) {
            temp->output_media();
            cout << endl;
            temp = temp->next;
        }
    }

    // Destructor to free memory
    ~Cassette() {
        Media* current = head;
        while (current != nullptr) {
            Media* next_node = current->next;
            delete current;
            current = next_node;
        }
        head = nullptr;
        len = 0;
    }
};

void display_menu() {
    cout << "\n--- Cassette Management System ---" << endl;
    cout << "1. Insert a new media item" << endl;
    cout << "2. Delete a media item" << endl;
    cout << "3. Display all media items" << endl;
    cout << "4. Exit" << endl;
    cout << "----------------------------------" << endl;
    cout << "Enter your choice: ";
}

int main() {
    Cassette c1;
    int choice;
    int posn;

    while (true) {
        display_menu();
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter the position to insert at: ";
                cin >> posn;
                c1.insert_at_pos(posn);
                break;
            case 2:
                cout << "Enter the position to delete: ";
                cin >> posn;
                c1.delete_at_pos(posn);
                break;
            case 3:
                c1.display_all();
                break;
            case 4:
                cout << "Exiting program. Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    }
    return 0;
}
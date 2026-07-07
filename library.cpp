#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

// Helper to split a string by a delimiter
vector<string> split(const string& s, char delimiter) {
    vector<string> tokens;
    string token;
    istringstream tokenStream(s);
    while (getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

// Struct representing a Book
struct Book {
    int id;
    string title;
    string author;
    int total_copies;
    int available_copies;

    // Serialize to string
    string serialize() const {
        return to_string(id) + "|" + title + "|" + author + "|" + to_string(total_copies) + "|" + to_string(available_copies);
    }

    // Deserialize from string
    static Book deserialize(const string& line, bool& success) {
        Book book = {0, "", "", 0, 0};
        success = false;
        vector<string> parts = split(line, '|');
        if (parts.size() == 5) {
            try {
                book.id = stoi(parts[0]);
                book.title = parts[1];
                book.author = parts[2];
                book.total_copies = stoi(parts[3]);
                book.available_copies = stoi(parts[4]);
                success = true;
            } catch (...) {
                success = false;
            }
        }
        return book;
    }
};

// Struct representing a Student
struct Student {
    int id;
    string name;
    vector<int> issued_book_ids;

    // Serialize to string
    string serialize() const {
        string issued_str = "";
        for (size_t i = 0; i < issued_book_ids.size(); ++i) {
            issued_str += to_string(issued_book_ids[i]);
            if (i < issued_book_ids.size() - 1) {
                issued_str += ",";
            }
        }
        return to_string(id) + "|" + name + "|" + issued_str;
    }

    // Deserialize from string
    static Student deserialize(const string& line, bool& success) {
        Student student = {0, "", {}};
        success = false;
        vector<string> parts = split(line, '|');
        if (parts.size() >= 2 && parts.size() <= 3) {
            try {
                student.id = stoi(parts[0]);
                student.name = parts[1];
                if (parts.size() == 3 && !parts[2].empty()) {
                    vector<string> id_strs = split(parts[2], ',');
                    for (const string& id_str : id_strs) {
                        if (!id_str.empty()) {
                            student.issued_book_ids.push_back(stoi(id_str));
                        }
                    }
                }
                success = true;
            } catch (...) {
                success = false;
            }
        }
        return student;
    }
};

class LibrarySystem {
private:
    vector<Book> books;
    vector<Student> students;
    const string books_file = "books.txt";
    const string students_file = "students.txt";

    // Helper to find a book index by ID
    int findBookIndex(int id) {
        for (size_t i = 0; i < books.size(); ++i) {
            if (books[i].id == id) return i;
        }
        return -1;
    }

    // Helper to find a student index by ID
    int findStudentIndex(int id) {
        for (size_t i = 0; i < students.size(); ++i) {
            if (students[i].id == id) return i;
        }
        return -1;
    }

    // Input cleaning / validation utility
    void clearInputBuffer() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int getValidatedInt(const string& prompt) {
        int val;
        while (true) {
            cout << prompt;
            if (cin >> val) {
                clearInputBuffer();
                return val;
            } else {
                cout << "Invalid input. Please enter a valid number.\n";
                clearInputBuffer();
            }
        }
    }

    string getValidatedString(const string& prompt) {
        string val;
        while (true) {
            cout << prompt;
            getline(cin, val);
            if (!val.empty() && val.find('|') == string::npos) {
                return val;
            } else if (val.empty()) {
                cout << "Input cannot be empty. Please enter again.\n";
            } else {
                cout << "Input cannot contain the character '|'. Please enter again.\n";
            }
        }
    }

public:
    LibrarySystem() {
        loadData();
    }

    ~LibrarySystem() {
        saveData();
    }

    void loadData() {
        books.clear();
        students.clear();

        // Load Books
        ifstream b_file(books_file);
        if (b_file.is_open()) {
            string line;
            while (getline(b_file, line)) {
                if (line.empty()) continue;
                bool success;
                Book book = Book::deserialize(line, success);
                if (success) {
                    books.push_back(book);
                }
            }
            b_file.close();
        }

        // Load Students
        ifstream s_file(students_file);
        if (s_file.is_open()) {
            string line;
            while (getline(s_file, line)) {
                if (line.empty()) continue;
                bool success;
                Student student = Student::deserialize(line, success);
                if (success) {
                    students.push_back(student);
                }
            }
            s_file.close();
        }
    }

    void saveData() {
        // Save Books
        ofstream b_file(books_file);
        if (b_file.is_open()) {
            for (const auto& book : books) {
                b_file << book.serialize() << "\n";
            }
            b_file.close();
        } else {
            cerr << "Error: Could not save books data to " << books_file << "\n";
        }

        // Save Students
        ofstream s_file(students_file);
        if (s_file.is_open()) {
            for (const auto& student : students) {
                s_file << student.serialize() << "\n";
            }
            s_file.close();
        } else {
            cerr << "Error: Could not save students data to " << students_file << "\n";
        }
    }

    // ==========================================
    // BOOK MANAGEMENT
    // ==========================================
    void addBook() {
        cout << "\n--- Add New Book ---\n";
        int id = getValidatedInt("Enter Book ID (Integer): ");
        if (findBookIndex(id) != -1) {
            cout << "Error: A book with ID " << id << " already exists!\n";
            return;
        }

        string title = getValidatedString("Enter Book Title: ");
        string author = getValidatedString("Enter Book Author: ");
        int copies = getValidatedInt("Enter Total Copies: ");
        if (copies < 0) {
            cout << "Error: Total copies cannot be negative. Setting to 0.\n";
            copies = 0;
        }

        Book book = {id, title, author, copies, copies};
        books.push_back(book);
        saveData();
        cout << "Book added successfully!\n";
    }

    void displayBooks() const {
        cout << "\n--- Book List ---\n";
        if (books.empty()) {
            cout << "No books registered in the system.\n";
            return;
        }

        cout << left << setw(10) << "Book ID" 
             << setw(35) << "Title" 
             << setw(25) << "Author" 
             << setw(15) << "Total Copies" 
             << setw(15) << "Available" << "\n";
        cout << string(95, '-') << "\n";

        for (const auto& book : books) {
            cout << left << setw(10) << book.id 
                 << setw(35) << (book.title.length() > 32 ? book.title.substr(0, 29) + "..." : book.title)
                 << setw(25) << (book.author.length() > 22 ? book.author.substr(0, 19) + "..." : book.author)
                 << setw(15) << book.total_copies 
                 << setw(15) << book.available_copies << "\n";
        }
        cout << string(95, '-') << "\n";
    }

    void searchBook() {
        cout << "\n--- Search Book ---\n";
        cout << "1. Search by ID\n";
        cout << "2. Search by Title\n";
        int choice = getValidatedInt("Enter choice: ");

        if (choice == 1) {
            int id = getValidatedInt("Enter Book ID to search: ");
            int idx = findBookIndex(id);
            if (idx != -1) {
                cout << "\nBook Found:\n";
                cout << "ID: " << books[idx].id << "\n";
                cout << "Title: " << books[idx].title << "\n";
                cout << "Author: " << books[idx].author << "\n";
                cout << "Total Copies: " << books[idx].total_copies << "\n";
                cout << "Available Copies: " << books[idx].available_copies << "\n";
            } else {
                cout << "Book with ID " << id << " not found.\n";
            }
        } else if (choice == 2) {
            string query = getValidatedString("Enter Title keyword to search: ");
            transform(query.begin(), query.end(), query.begin(), ::tolower);
            
            bool found = false;
            for (const auto& book : books) {
                string title_lower = book.title;
                transform(title_lower.begin(), title_lower.end(), title_lower.begin(), ::tolower);
                if (title_lower.find(query) != string::npos) {
                    if (!found) {
                        cout << "\nMatching Books Found:\n";
                        cout << left << setw(10) << "Book ID" << setw(35) << "Title" << setw(25) << "Author" << setw(15) << "Available" << "\n";
                        cout << string(85, '-') << "\n";
                        found = true;
                    }
                    cout << left << setw(10) << book.id 
                         << setw(35) << (book.title.length() > 32 ? book.title.substr(0, 29) + "..." : book.title)
                         << setw(25) << (book.author.length() > 22 ? book.author.substr(0, 19) + "..." : book.author)
                         << setw(15) << book.available_copies << "\n";
                }
            }
            if (found) {
                cout << string(85, '-') << "\n";
            } else {
                cout << "No books matching title '" << query << "' found.\n";
            }
        } else {
            cout << "Invalid search choice.\n";
        }
    }

    void modifyBook() {
        cout << "\n--- Modify Book Details ---\n";
        int id = getValidatedInt("Enter Book ID to modify: ");
        int idx = findBookIndex(id);
        if (idx == -1) {
            cout << "Error: Book with ID " << id << " not found.\n";
            return;
        }

        cout << "Current details of the book:\n";
        cout << "Title: " << books[idx].title << "\n";
        cout << "Author: " << books[idx].author << "\n";
        cout << "Total Copies: " << books[idx].total_copies << " (Available: " << books[idx].available_copies << ")\n\n";

        string new_title = getValidatedString("Enter New Title (or press enter/type '.' to keep current): ");
        if (new_title != "." && !new_title.empty()) {
            books[idx].title = new_title;
        }

        string new_author = getValidatedString("Enter New Author (or press enter/type '.' to keep current): ");
        if (new_author != "." && !new_author.empty()) {
            books[idx].author = new_author;
        }

        cout << "Do you want to change the number of total copies? (y/n): ";
        char ch;
        cin >> ch;
        clearInputBuffer();
        if (ch == 'y' || ch == 'Y') {
            int new_total = getValidatedInt("Enter New Total Copies: ");
            if (new_total < 0) {
                cout << "Error: Total copies cannot be negative.\n";
            } else {
                int issued_copies = books[idx].total_copies - books[idx].available_copies;
                if (new_total < issued_copies) {
                    cout << "Warning: New total copies (" << new_total << ") is less than currently issued copies (" << issued_copies << ").\n";
                    cout << "Setting available copies to 0.\n";
                    books[idx].total_copies = new_total;
                    books[idx].available_copies = 0;
                } else {
                    books[idx].available_copies = new_total - issued_copies;
                    books[idx].total_copies = new_total;
                }
            }
        }

        saveData();
        cout << "Book modified successfully!\n";
    }

    void deleteBook() {
        cout << "\n--- Delete Book ---\n";
        int id = getValidatedInt("Enter Book ID to delete: ");
        int idx = findBookIndex(id);
        if (idx == -1) {
            cout << "Error: Book with ID " << id << " not found.\n";
            return;
        }

        // Check if any student currently has this book issued
        bool is_issued = false;
        for (const auto& student : students) {
            if (find(student.issued_book_ids.begin(), student.issued_book_ids.end(), id) != student.issued_book_ids.end()) {
                is_issued = true;
                break;
            }
        }

        if (is_issued) {
            cout << "Error: Cannot delete book. It is currently issued to one or more students.\n";
            return;
        }

        books.erase(books.begin() + idx);
        saveData();
        cout << "Book deleted successfully!\n";
    }

    // ==========================================
    // STUDENT MANAGEMENT
    // ==========================================
    void addStudent() {
        cout << "\n--- Add New Student ---\n";
        int id = getValidatedInt("Enter Student ID (Integer): ");
        if (findStudentIndex(id) != -1) {
            cout << "Error: A student with ID " << id << " already exists!\n";
            return;
        }

        string name = getValidatedString("Enter Student Name: ");
        Student student = {id, name, {}};
        students.push_back(student);
        saveData();
        cout << "Student added successfully!\n";
    }

    void displayStudents() const {
        cout << "\n--- Student List ---\n";
        if (students.empty()) {
            cout << "No students registered in the system.\n";
            return;
        }

        cout << left << setw(12) << "Student ID" 
             << setw(30) << "Name" 
             << "Issued Book IDs" << "\n";
        cout << string(65, '-') << "\n";

        for (const auto& student : students) {
            cout << left << setw(12) << student.id 
                 << setw(30) << (student.name.length() > 27 ? student.name.substr(0, 24) + "..." : student.name);
            
            if (student.issued_book_ids.empty()) {
                cout << "None";
            } else {
                for (size_t i = 0; i < student.issued_book_ids.size(); ++i) {
                    cout << student.issued_book_ids[i];
                    if (i < student.issued_book_ids.size() - 1) cout << ", ";
                }
            }
            cout << "\n";
        }
        cout << string(65, '-') << "\n";
    }

    void searchStudent() {
        cout << "\n--- Search Student ---\n";
        cout << "1. Search by ID\n";
        cout << "2. Search by Name\n";
        int choice = getValidatedInt("Enter choice: ");

        if (choice == 1) {
            int id = getValidatedInt("Enter Student ID to search: ");
            int idx = findStudentIndex(id);
            if (idx != -1) {
                cout << "\nStudent Found:\n";
                cout << "ID: " << students[idx].id << "\n";
                cout << "Name: " << students[idx].name << "\n";
                cout << "Issued Books: ";
                if (students[idx].issued_book_ids.empty()) {
                    cout << "None";
                } else {
                    for (size_t i = 0; i < students[idx].issued_book_ids.size(); ++i) {
                        cout << students[idx].issued_book_ids[i];
                        if (i < students[idx].issued_book_ids.size() - 1) cout << ", ";
                    }
                }
                cout << "\n";
            } else {
                cout << "Student with ID " << id << " not found.\n";
            }
        } else if (choice == 2) {
            string query = getValidatedString("Enter Name keyword to search: ");
            transform(query.begin(), query.end(), query.begin(), ::tolower);

            bool found = false;
            for (const auto& student : students) {
                string name_lower = student.name;
                transform(name_lower.begin(), name_lower.end(), name_lower.begin(), ::tolower);
                if (name_lower.find(query) != string::npos) {
                    if (!found) {
                        cout << "\nMatching Students Found:\n";
                        cout << left << setw(12) << "Student ID" << setw(30) << "Name" << "Issued Book IDs" << "\n";
                        cout << string(65, '-') << "\n";
                        found = true;
                    }
                    cout << left << setw(12) << student.id 
                         << setw(30) << student.name;
                    if (student.issued_book_ids.empty()) {
                        cout << "None";
                    } else {
                        for (size_t i = 0; i < student.issued_book_ids.size(); ++i) {
                            cout << student.issued_book_ids[i];
                            if (i < student.issued_book_ids.size() - 1) cout << ", ";
                        }
                    }
                    cout << "\n";
                }
            }
            if (found) {
                cout << string(65, '-') << "\n";
            } else {
                cout << "No students matching name '" << query << "' found.\n";
            }
        } else {
            cout << "Invalid search choice.\n";
        }
    }

    // ==========================================
    // ISSUE & RETURN OPERATIONS
    // ==========================================
    void issueBook() {
        cout << "\n--- Issue Book ---\n";
        int student_id = getValidatedInt("Enter Student ID: ");
        int s_idx = findStudentIndex(student_id);
        if (s_idx == -1) {
            cout << "Error: Student with ID " << student_id << " not found.\n";
            return;
        }

        int book_id = getValidatedInt("Enter Book ID: ");
        int b_idx = findBookIndex(book_id);
        if (b_idx == -1) {
            cout << "Error: Book with ID " << book_id << " not found.\n";
            return;
        }

        // Check if student already has this book issued
        auto& issued = students[s_idx].issued_book_ids;
        if (find(issued.begin(), issued.end(), book_id) != issued.end()) {
            cout << "Error: Student already has this book issued.\n";
            return;
        }

        // Check if book has available copies
        if (books[b_idx].available_copies <= 0) {
            cout << "Error: No copies of this book are currently available.\n";
            return;
        }

        // Perform transaction
        books[b_idx].available_copies--;
        students[s_idx].issued_book_ids.push_back(book_id);
        saveData();
        
        cout << "Book issued successfully!\n";
        cout << "Book: '" << books[b_idx].title << "' -> Student: '" << students[s_idx].name << "'\n";
    }

    void returnBook() {
        cout << "\n--- Return Book ---\n";
        int student_id = getValidatedInt("Enter Student ID: ");
        int s_idx = findStudentIndex(student_id);
        if (s_idx == -1) {
            cout << "Error: Student with ID " << student_id << " not found.\n";
            return;
        }

        int book_id = getValidatedInt("Enter Book ID to return: ");
        auto& issued = students[s_idx].issued_book_ids;
        auto it = find(issued.begin(), issued.end(), book_id);
        if (it == issued.end()) {
            cout << "Error: This book is not issued to the student.\n";
            return;
        }

        int b_idx = findBookIndex(book_id);
        if (b_idx == -1) {
            // Book was deleted somehow while issued
            cout << "Warning: Book record not found in system, but removing issue record from student.\n";
            issued.erase(it);
            saveData();
            return;
        }

        // Perform transaction
        books[b_idx].available_copies++;
        issued.erase(it);
        saveData();

        cout << "Book returned successfully!\n";
        cout << "Book: '" << books[b_idx].title << "' returned by Student: '" << students[s_idx].name << "'\n";
    }
};

int main() {
    LibrarySystem system;
    int choice = 0;

    while (true) {
        cout << "\n=====================================\n";
        cout << "      LIBRARY MANAGEMENT SYSTEM      \n";
        cout << "=====================================\n";
        cout << "1. Book Management\n";
        cout << "2. Student Management\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Exit\n";
        cout << "=====================================\n";

        // Read choice
        cout << "Enter your choice (1-5): ";
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 5) {
            cout << "Saving data and exiting. Goodbye!\n";
            break;
        }

        switch (choice) {
            case 1: {
                int book_choice = 0;
                bool back = false;
                while (!back) {
                    cout << "\n--- Book Management ---\n";
                    cout << "1. Add New Book\n";
                    cout << "2. Display All Books\n";
                    cout << "3. Search Book\n";
                    cout << "4. Modify Book Details\n";
                    cout << "5. Delete Book\n";
                    cout << "6. Back to Main Menu\n";
                    cout << "-----------------------\n";
                    cout << "Enter choice: ";
                    if (!(cin >> book_choice)) {
                        cout << "Invalid input. Please enter a number.\n";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    switch (book_choice) {
                        case 1: system.addBook(); break;
                        case 2: system.displayBooks(); break;
                        case 3: system.searchBook(); break;
                        case 4: system.modifyBook(); break;
                        case 5: system.deleteBook(); break;
                        case 6: back = true; break;
                        default: cout << "Invalid choice. Please select 1-6.\n"; break;
                    }
                }
                break;
            }
            case 2: {
                int student_choice = 0;
                bool back = false;
                while (!back) {
                    cout << "\n--- Student Management ---\n";
                    cout << "1. Add New Student\n";
                    cout << "2. Display All Students\n";
                    cout << "3. Search Student\n";
                    cout << "4. Back to Main Menu\n";
                    cout << "--------------------------\n";
                    cout << "Enter choice: ";
                    if (!(cin >> student_choice)) {
                        cout << "Invalid input. Please enter a number.\n";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    switch (student_choice) {
                        case 1: system.addStudent(); break;
                        case 2: system.displayStudents(); break;
                        case 3: system.searchStudent(); break;
                        case 4: back = true; break;
                        default: cout << "Invalid choice. Please select 1-4.\n"; break;
                    }
                }
                break;
            }
            case 3:
                system.issueBook();
                break;
            case 4:
                system.returnBook();
                break;
            default:
                cout << "Invalid choice. Please select 1-5.\n";
                break;
        }
    }

    return 0;
}
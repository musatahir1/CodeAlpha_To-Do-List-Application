#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

// Class representing a Task
class Task {
private:
    string description;
    bool completed;
    string category;

public:
    // Constructor
    Task(string desc, string cat = "General") {
        description = desc;
        category = cat;
        completed = false;
    }

    // Mark task as completed
    void markCompleted() {
        completed = true;
    }

    // Get task description
    string getDescription() const {
        return description;
    }

    // Get category
    string getCategory() const {
        return category;
    }

    // Check if task is completed
    bool isCompleted() const {
        return completed;
    }

    // Save task data as string
    string toString() const {
        return description + "|" + category + "|" + (completed ? "1" : "0");
    }

    // Load task from string
    static Task fromString(const string& str) {
        size_t pos1 = str.find('|');
        size_t pos2 = str.find('|', pos1 + 1);

        string desc = str.substr(0, pos1);
        string cat = str.substr(pos1 + 1, pos2 - pos1 - 1);
        bool comp = (str.substr(pos2 + 1) == "1");

        Task task(desc, cat);
        if (comp) task.markCompleted();
        return task;
    }
};

// Class representing the To-Do List
class ToDoList {
private:
    vector<Task> tasks;

public:
    // Add a task
    void addTask(const string& desc, const string& cat = "General") {
        tasks.push_back(Task(desc, cat));
    }

    // Mark task as completed
    void completeTask(int index) {
        if (index >= 0 && index < tasks.size()) {
            tasks[index].markCompleted();
            cout << "? Task marked as completed!\n";
        } else {
            cout << "? Invalid task number.\n";
        }
    }

    // View all tasks
    void viewTasks(bool showCompleted = true, bool showPending = true) {
        cout << "\n?? To-Do List:\n";
        for (int i = 0; i < tasks.size(); i++) {
            if ((tasks[i].isCompleted() && showCompleted) ||
                (!tasks[i].isCompleted() && showPending)) {
                cout << i << ". [" 
                     << (tasks[i].isCompleted() ? "?" : "?") 
                     << "] " << tasks[i].getDescription() 
                     << " (Category: " << tasks[i].getCategory() << ")\n";
            }
        }
    }

   // Save tasks to file
void saveToFile(const string& filename) {
    ofstream file(filename.c_str()); 
    for (size_t i = 0; i < tasks.size(); i++) {
        file << tasks[i].toString() << endl;
    }
    file.close();
    cout << "Tasks saved successfully!\n";
}

// Load tasks from file
void loadFromFile(const string& filename) {
    ifstream file(filename.c_str()); 
    string line;
    tasks.clear();
    while (getline(file, line)) {
        tasks.push_back(Task::fromString(line));
    }
    file.close();
    cout << "Tasks loaded successfully!\n";
}
};

// Main function with menu-driven interface
int main() {
    ToDoList todo;
    int choice;
    string desc, cat;
    int index;

    // Load existing tasks
    todo.loadFromFile("tasks.txt");

    do {
        cout << "\n===== TO-DO LIST MENU =====\n";
        cout << "1. Add Task\n";
        cout << "2. Mark Task as Completed\n";
        cout << "3. View All Tasks\n";
        cout << "4. View Pending Tasks\n";
        cout << "5. View Completed Tasks\n";
        cout << "6. Save & Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            cout << "Enter task description: ";
            getline(cin, desc);
            cout << "Enter category (default: General): ";
            getline(cin, cat);
            if (cat.empty()) cat = "General";
            todo.addTask(desc, cat);
            break;

        case 2:
            todo.viewTasks();
            cout << "Enter task number to mark as completed: ";
            cin >> index;
            todo.completeTask(index);
            break;

        case 3:
            todo.viewTasks();
            break;

        case 4:
            todo.viewTasks(false, true);
            break;

        case 5:
            todo.viewTasks(true, false);
            break;

        case 6:
            todo.saveToFile("tasks.txt");
            cout << "?? Exiting...\n";
            break;

        default:
            cout << "? Invalid choice.\n";
        }
    } while (choice != 6);

    return 0;
}

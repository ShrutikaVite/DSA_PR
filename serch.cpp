#include <iostream>
#include <cstring>      // for strcpy, strcmp
#include <cstdlib>      // for malloc, realloc

using namespace std;

struct Student {
    int id;
    char name[50];
    float cgpa;
};

// Global comparison counters for performance
int linearComparisons = 0, binaryComparisons = 0;

// Function Prototypes
void addStudent(Student* &arr, int &size);
void display(Student* arr, int size);
void bubbleSortByName(Student* arr, int size);
void selectionSortByCGPA(Student* arr, int size, bool ascending);
int linearSearch(Student* arr, int size, int key);
int binarySearch(Student* arr, int size, int key);
void sortByID(Student* arr, int size);

int main() {
    Student *students = NULL;
    int size = 0;
    int choice, id, result;

    while(true) {
        cout << "\n===== Student Database Menu =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Linear Search by ID\n";
        cout << "4. Binary Search by ID (After Sorting by ID)\n";
        cout << "5. Sort by Name (Bubble Sort)\n";
        cout << "6. Sort by CGPA (Selection Sort)\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        switch(choice) {
            case 1:
                addStudent(students, size);
                break;
            case 2:
                display(students, size);
                break;
            case 3:
                cout << "Enter ID to search: ";
                cin >> id;
                result = linearSearch(students, size, id);
                if(result != -1)
                    cout << "Student Found: " << students[result].name << " | CGPA: " << students[result].cgpa << endl;
                else
                    cout << "Student Not Found\n";
                cout << "Linear Search Comparisons: " << linearComparisons << endl;
                break;
            case 4:
                sortByID(students, size);
                cout << "Enter ID to search: ";
                cin >> id;
                result = binarySearch(students, size, id);
                if(result != -1)
                    cout << "Student Found: " << students[result].name << " | CGPA: " << students[result].cgpa << endl;
                else
                    cout << "Student Not Found\n";
                cout << "Binary Search Comparisons: " << binaryComparisons << endl;
                break;
            case 5:
                bubbleSortByName(students, size);
                cout << "Students sorted alphabetically by Name.\n";
                break;
            case 6:
                int order;
                cout << "1. Ascending\n2. Descending\nEnter order: ";
                cin >> order;
                selectionSortByCGPA(students, size, (order == 1));
                cout << "Students sorted by CGPA.\n";
                break;
            case 7:
                free(students);
                cout << "Exiting Program...\n";
                return 0;
            default:
                cout << "Invalid Choice!\n";
        }
    }
}

// Add student with realloc
void addStudent(Student* &arr, int &size) {
    size++;
    arr = (Student*)realloc(arr, size * sizeof(Student));

    cout << "Enter ID: ";
    cin >> arr[size - 1].id;
    cout << "Enter Name: ";
    cin >> arr[size - 1].name;
    cout << "Enter CGPA: ";
    cin >> arr[size - 1].cgpa;
}

// Display all students
void display(Student* arr, int size) {
    if(size == 0) {
        cout << "No records available.\n";
        return;
    }
    cout << "\nID\tName\tCGPA\n";
    for(int i = 0; i < size; i++)
        cout << arr[i].id << "\t" << arr[i].name << "\t" << arr[i].cgpa << endl;
}

// Linear Search
int linearSearch(Student* arr, int size, int key) {
    linearComparisons = 0;
    for(int i = 0; i < size; i++) {
        linearComparisons++;
        if(arr[i].id == key)
            return i;
    }
    return -1;
}

// Sort by ID for Binary Search
void sortByID(Student* arr, int size) {
    for(int i = 0; i < size-1; i++) {
        for(int j = 0; j < size-i-1; j++) {
            if(arr[j].id > arr[j+1].id) {
                Student temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

// Binary Search
int binarySearch(Student* arr, int size, int key) {
    binaryComparisons = 0;
    int low = 0, high = size - 1;
    while(low <= high) {
        binaryComparisons++;
        int mid = (low + high) / 2;
        if(arr[mid].id == key)
            return mid;
        else if(arr[mid].id < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

// Bubble Sort by Name
void bubbleSortByName(Student* arr, int size) {
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(strcmp(arr[j].name, arr[j+1].name) > 0) {
                Student temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

// Selection Sort by CGPA
void selectionSortByCGPA(Student* arr, int size, bool ascending) {
    for(int i = 0; i < size - 1; i++) {
        int target = i;
        for(int j = i + 1; j < size; j++) {
            if(ascending) {
                if(arr[j].cgpa < arr[target].cgpa)
                    target = j;
            } else {
                if(arr[j].cgpa > arr[target].cgpa)
                    target = j;
            }
        }
        if(target != i) {
            Student temp = arr[i];
            arr[i] = arr[target];
            arr[target] = temp;
        }
    }
}

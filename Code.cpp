#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip> // For formatted output
#include <algorithm> // For sorting
#include <chrono> // For high-resolution timing
using namespace std;

class User {
public:
    int id;
    float revenue;
};

// Partition function for QuickSort
int partition(User data[], int low, int high) {
    User pivot = data[high];
    int i = low - 1;
    for (int j = low; j <= high - 1; j++) {
        if (data[j].id < pivot.id) {  // Compare based on id
            i++;
            swap(data[i], data[j]);
        }
    }
    swap(data[i + 1], data[high]);
    return (i + 1);
}

// QuickSort function
void quickSort(User data[], int low, int high) {
    while (low < high) {
        int pi = partition(data, low, high);
        if (pi - low < high - pi) {
            quickSort(data, low, pi - 1);
            low = pi + 1;
        } else {
            quickSort(data, pi + 1, high);
            high = pi - 1;
        }
    }
}

// Display data
void printData(User data[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "ID: S" << data[i].id << "BX"
             << " Revenue: RM" << fixed << setprecision(2) << data[i].revenue << endl;
    }
}

// Function to reset the array with new random data
void resetData(User*& data, int& n) {
    delete[] data; // Free the old array memory
    data = new User[n]; // Allocate new array memory
    for (int i = 0; i < n; i++) {
        data[i].id = rand() % 1000000; // Generate 6-digit random ID
        data[i].revenue = static_cast<float>(rand()); // Generate revenue
    }
}

int main() {
    srand(static_cast<unsigned>(time(0)));//Create different random number
    int n;
    int ch;

    cout << "Please enter the size of array: ";
    cin >> n;

    User* data = new User[n];
    resetData(data, n); // Initialize array with data

    do {
        cout << "\nMENU" << endl;
        cout << "1. Output unsorted data randomly" << endl;
        cout << "2. Output data in ascending order of ID" << endl;
        cout << "3. Output data in descending order of ID" << endl;
        cout << "4. Output sorted data using QuickSort(random)" << endl;
        cout << "5. Output sorted data using QuickSort(ascending)" << endl;
        cout << "6. Output sorted data using QuickSort(descending)" << endl;
        cout << "7. Change the value of n" << endl;
        cout << "Enter choice (or -1 to exit): ";
        cin >> ch;

        switch (ch) {
            case 1:
                cout << "\nUnsorted Data (Random):\n";
                printData(data, n);
                break;

            case 2:
                cout << "\nData in Ascending Order of ID:\n";
                sort(data, data + n, [](User a, User b) { return a.id < b.id; });
                printData(data, n);
                break;

            case 3:
                cout << "\nData in Descending Order of ID:\n";
                sort(data, data + n, [](User a, User b) { return a.id > b.id; });
                printData(data, n);
                break;

            case 4: {
                auto start = chrono::high_resolution_clock::now();
                quickSort(data, 0, n - 1);
                auto end = chrono::high_resolution_clock::now();
                double microseconds = chrono::duration_cast<chrono::microseconds>(end - start).count();
                cout << "\nSorted Data using QuickSort(random):\n";
                printData(data, n);
                cout << "Time cost: " << fixed << setprecision(4) << microseconds << " microseconds" << endl;
                break;
            }

            case 5: {
                sort(data, data + n, [](User a, User b) { return a.id < b.id; });
                auto start = chrono::high_resolution_clock::now();
                quickSort(data, 0, n - 1);
                auto end = chrono::high_resolution_clock::now();
                double microseconds = chrono::duration_cast<chrono::microseconds>(end - start).count();
                cout << "\nSorted Data using QuickSort(ascending):\n";
                printData(data, n);
                cout << "Time cost: " << fixed << setprecision(4) << microseconds << " microseconds" << endl;
                break;
            }

            case 6: {
                sort(data, data + n, [](User a, User b) { return a.id > b.id; });
                auto start = chrono::high_resolution_clock::now();
                quickSort(data, 0, n - 1);
                auto end = chrono::high_resolution_clock::now();
                double microseconds = chrono::duration_cast<chrono::microseconds>(end - start).count();
                cout << "\nSorted Data using QuickSort(descending):\n";
                printData(data, n);
                cout << "Time cost: " << fixed << setprecision(4) << microseconds << " microseconds" << endl;
                break;
            }

            case 7:
                cout << "Please enter the new size of array: ";
                cin >> n;
                resetData(data, n); // Reset data with new size and values
                break;

            case -1:
                cout << "Exiting the program." << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
                break;
        }
    } while (ch != -1);

    delete[] data; // Free allocated memory
    return 0;
}


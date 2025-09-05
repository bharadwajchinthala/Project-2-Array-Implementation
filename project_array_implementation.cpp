#include <iostream>
using namespace std;

// Structure to hold each non-zero element as a triplet
struct SparseMatrixEntry {
    int entryRowIndex;   // Row position of the element
    int entryColIndex;   // Column position of the element
    int entryValue;      // Actual value of the non-zero element
};

// Class to represent a sparse matrix using an array
class SparseMatrixArray {
private:
    int totalRows;               // Number of rows in the matrix
    int totalCols;               // Number of columns in the matrix
    int totalNonZero;            // Count of non-zero elements
    SparseMatrixEntry *sparseEntryList;  // Array to store all non-zero elements

public:
    // Constructor to initialize the sparse matrix with dimensions and non-zero count
    SparseMatrixArray(int inputRows, int inputCols, int inputNonZero) {
        totalRows = inputRows;
        totalCols = inputCols;
        totalNonZero = inputNonZero;
        sparseEntryList = new SparseMatrixEntry[totalNonZero]; // Allocate memory for triplets
    }

    // Destructor to release the allocated memory
    ~SparseMatrixArray() {
        delete[] sparseEntryList;
    }

    // Method to insert a non-zero element into the array
    void addSparseEntry(int entryIndex, int rowPosition, int colPosition, int elementValue) {
        if (entryIndex < totalNonZero) {  // Check for valid index
            sparseEntryList[entryIndex].entryRowIndex = rowPosition;
            sparseEntryList[entryIndex].entryColIndex = colPosition;
            sparseEntryList[entryIndex].entryValue = elementValue;
        }
    }

    // Method to display the sparse matrix in triplet format
    void showTripletForm() {
        cout << "\nSparse Matrix in Triplet Form:\n";
        cout << "Row  Col  Value\n";
        for (int index = 0; index < totalNonZero; index++) {
            cout << sparseEntryList[index].entryRowIndex << "    "
                 << sparseEntryList[index].entryColIndex << "    "
                 << sparseEntryList[index].entryValue << "\n";
        }
    }

    // Method to display the complete matrix including zero elements
    void showFullMatrix() {
        cout << "\nFull Matrix Representation:\n";

        int sparseIndexTracker = 0; // Tracks the next non-zero element to insert
        // Iterate over each row
        for (int rowLoop = 0; rowLoop < totalRows; rowLoop++) {
            // Iterate over each column
            for (int colLoop = 0; colLoop < totalCols; colLoop++) {
                // Place non-zero value if it matches current position
                if (sparseIndexTracker < totalNonZero &&
                    sparseEntryList[sparseIndexTracker].entryRowIndex == rowLoop &&
                    sparseEntryList[sparseIndexTracker].entryColIndex == colLoop) {
                    cout << sparseEntryList[sparseIndexTracker].entryValue << " ";
                    sparseIndexTracker++; // Move to next non-zero element
                } else {
                    cout << "0 "; // Print zero for empty positions
                }
            }
            cout << endl; // Go to next row
        }
    }
};

// Main function to run the program
int main() {
    // Variables to store user input for matrix size and non-zero elements
    int inputTotalRows, inputTotalCols, inputNonZeroElements;

    // Get matrix dimensions and non-zero count from the user
    cout << "Enter total number of rows: ";
    cin >> inputTotalRows;
    cout << "Enter total number of columns: ";
    cin >> inputTotalCols;
    cout << "Enter total number of non-zero elements: ";
    cin >> inputNonZeroElements;

    // Create an object of SparseMatrixArray
    SparseMatrixArray sparseMatrixObject(inputTotalRows, inputTotalCols, inputNonZeroElements);

    // Accept each non-zero element from the user
    cout << "\nEnter non-zero elements (row col value):\n";
    for (int entryCounter = 0; entryCounter < inputNonZeroElements; entryCounter++) {
        int elementRow, elementCol, elementValue;
        cout << "Entry " << entryCounter + 1 << ": ";
        cin >> elementRow >> elementCol >> elementValue;

        // Store the input element in the sparse array
        sparseMatrixObject.addSparseEntry(entryCounter, elementRow, elementCol, elementValue);
    }

    // Show the sparse matrix in triplet form
    sparseMatrixObject.showTripletForm();

    // Display the complete matrix including zeros
    sparseMatrixObject.showFullMatrix();

    return 0;
}

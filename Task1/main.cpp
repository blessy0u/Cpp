#include <iostream>
#include <limits>

using namespace std;

struct Matrix {
    int rows;
    int cols;
    int **data;
    
    Matrix() : rows(0), cols(0), data(nullptr) {}
    
    ~Matrix() {
        if (data != nullptr) {
            for (int i = 0; i < rows; i++) {
                delete[] data[i];
            }
            delete[] data;
        }
    }
};

int safeInput(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value > 0) {
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Error! Enter positive number." << endl;
    }
}

void inputMatrix(Matrix &m) {
    m.rows = safeInput("Enter rows: ");
    m.cols = safeInput("Enter columns: ");
    
    m.data = new int*[m.rows];
    for (int i = 0; i < m.rows; i++) {
        m.data[i] = new int[m.cols];
    }

    cout << "Enter matrix elements:" << endl;
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            cout << "m[" << i << "][" << j << "] = ";
            while (!(cin >> m.data[i][j])) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Error! Enter number: m[" << i << "][" << j << "] = ";
            }
        }
    }
}

void processMatrix(const Matrix &m) {
    if (m.rows == 0 || m.cols == 0) {
        cout << "Matrix is empty!" << endl;
        return;
    }
    
    int maxVal = m.data[0][0];
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            if (m.data[i][j] > maxVal) {
                maxVal = m.data[i][j];
            }
        }
    }

    cout << "\nMax element: " << maxVal << endl;
    
    cout << "Rows containing max element: ";
    bool found = false;
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            if (m.data[i][j] == maxVal) {
                cout << i << " ";
                found = true;
                break; 
            }
        }
    }
    
    if (!found) {
        cout << "none";
    }
    cout << endl;
    
    int count = 0;
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            if (m.data[i][j] == maxVal) {
                count++;
            }
        }
    }
    cout << "Max element occurs " << count << " time(s) in the matrix" << endl;
}

void outputMatrix(const Matrix &m) {
    if (m.rows == 0 || m.cols == 0) {
        cout << "Matrix is empty!" << endl;
        return;
    }
    
    cout << "\nMatrix:" << endl;
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            cout << m.data[i][j] << "\t";
        }
        cout << endl;
    }
}

int main() {
    Matrix mat; 
    
    inputMatrix(mat);
    
    outputMatrix(mat);
    
    processMatrix(mat);
    
    cout << "\nPress Enter to exit...";
    cin.get(); 
    cin.get(); 
    
    return 0;
}
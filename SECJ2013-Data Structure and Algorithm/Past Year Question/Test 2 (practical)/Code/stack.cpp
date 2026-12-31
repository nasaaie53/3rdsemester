
#include <iostream>
#include <iomanip>
using namespace std;

const int size = 5;

class IntStack {
private:
    int top;
    int data[size];

public:
    void createStack() {
        top = -1;
    }

    bool isFull() {
        return top == size - 1;
    }

    bool isEmpty() {
        return top == -1;
    }

    void push(int newitem) {
        if (isFull()) {
            cout << "Cannot push book ID " << newitem
                 << ". Stack is full!" << endl;
        }
        else {
            top++;
            data[top] = newitem;
        }
    }

    void pop() {
        if (isEmpty()) {
            cout << "Cannot pop. Stack is empty!" << endl;
        }
        else {
            top--;
        }
    }

    int stackTop() {
        if (isEmpty()) {
            cout << "Cannot get top. Stack is empty!" << endl;
            return -1;
        }

        return data[top];
    }
};

// TASK 4: Get Book Price
double GetBookPrice(int id) {
    if (id == 101)
        return 25.50;
    else if (id == 102)
        return 42.00;
    else if (id == 103)
        return 69.90;
    else if (id == 104)
        return 35.60;
    else if (id == 105)
        return 56.20;
    else if (id == 108)
        return 88.00;
    else
        return 0.0;
}

// TASK 4: Display Statistics
void DisplayStatistics(IntStack& books) {
    IntStack temp;
    temp.createStack();

    int count = 0;
    int highestID = -1;
    double total = 0.0;
    double highestPrice = 0.0;

    while (!books.isEmpty()) {
        int id = books.stackTop();

        books.pop();
        temp.push(id);

        double price = GetBookPrice(id);

        total = total + price;
        count++;

        if (count == 1 || price > highestPrice) {
            highestPrice = price;
            highestID = id;
        }
    }

    // Restore the original stack
    while (!temp.isEmpty()) {
        int id = temp.stackTop();

        temp.pop();
        books.push(id);
    }

    cout << fixed << setprecision(2);

    cout << "Number of books     : " << count << endl;
    cout << "Total price         : RM " << total << endl;

    if (count == 0) {
        cout << "Average price       : RM 0.00" << endl;
        cout << "Most expensive book : No books in stack" << endl;
    }
    else {
        cout << "Average price       : RM "
             << total / count << endl;

        cout << "Most expensive book : " << highestID
             << " (RM " << highestPrice << ")" << endl;
    }
}

int main() {
    IntStack books;

    // Step 1: Create stack
    books.createStack();

    cout << "Is the stack empty? ";
    if (books.isEmpty())
        cout << "Yes" << endl;
    else
        cout << "No" << endl;

    // Step 2: Push book IDs
    books.push(105);
    books.push(102);
    books.push(108);
    books.push(104);

    // Step 3: Display top
    cout << "Top book ID: " << books.stackTop() << endl;

    // Step 4: Display and pop
    cout << "Popping book ID: " << books.stackTop() << endl;
    books.pop();

    // Step 5: Push more book IDs
    books.push(103);
    books.push(101);

    // Step 6: Check full
    cout << "Is the stack full? ";
    if (books.isFull())
        cout << "Yes" << endl;
    else
        cout << "No" << endl;

    // Step 7: Attempt to push when full
    books.push(104);

    // Step 8: Display current top
    cout << "Top book ID: " << books.stackTop() << endl;

    // TASK 4: Book Value Statistics
    cout << endl << "===== BOOK VALUE STATISTICS =====" << endl;

    cout << "Top before statistics: " << books.stackTop() << endl;

    DisplayStatistics(books);

    cout << "Top after statistics: " << books.stackTop() << endl;

    // Pop one book
    cout << endl << "Popping book ID: " << books.stackTop() << endl;
    books.pop();

    // Updated statistics
    cout << endl << "===== UPDATED BOOK VALUE STATISTICS =====" << endl;

    DisplayStatistics(books);

    // Underflow test
    while (!books.isEmpty()) {
        cout << "Popping book ID: " << books.stackTop() << endl;
        books.pop();
    }

    books.pop();

    return 0;
}

#include <iostream>
#include <string>
using namespace std;

const int size = 100;

class stack
{
    private:
        int top;
        char data[size];

    public:
        void createStack();
        void push(char);
        void pop();
        char stackTop();
        bool isFull();
        bool isEmpty();
};

void stack::createStack()
{
    top = -1;
}

bool stack::isFull()
{
    return (top == size - 1);
}

bool stack::isEmpty()
{
    return (top == -1);
}

void stack::push(char newitem)
{
    if (isFull())
        cout << "Stack is full!" << endl;
    else
    {
        top = top + 1;
        data[top] = newitem;
    }
}

void stack::pop()
{
    if (!isEmpty())
        top = top - 1;
}

char stack::stackTop()
{
    if (isEmpty())
        return '\0';
    else
        return data[top];
}

bool CheckBalanced(string inputString)
{
    stack s;
    s.createStack();

    for (int i = 0; i < inputString.length(); i++)
    {
        char ch = inputString[i];

        if (ch == '(')
        {
            s.push('(');
        }
        else if (ch == ')')
        {
            if (s.isEmpty())
                return false;
            else
                s.pop();
        }
    }

    if (s.isEmpty())
        return true;
    else
        return false;
}

int main()
{
    string inputString = "(a + b) * (c - d)";

    cout << "Expression: " << inputString << endl;

    if (CheckBalanced(inputString))
        cout << "Balanced" << endl;
    else
        cout << "Not Balanced" << endl;

    system("pause");
    return 0;
}
#include <iostream>
#include <string>
#include <cctype>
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

int precedence(char op)
{
    if (op == '+' || op == '-')
        return 1;
    else if (op == '*' || op == '/')
        return 2;
    else
        return 0;
}

string InfixToPostfix(string inputString)
{
    stack s;
    s.createStack();

    string output = "";

    for (int i = 0; i < inputString.length(); i++)
    {
        char ch = inputString[i];

        if (isspace(static_cast<unsigned char>(ch)))
            continue;

        if (isalnum(static_cast<unsigned char>(ch)))
        {
            output = output + ch;
        }
        else if (ch == '(')
        {
            s.push(ch);
        }
        else if (ch == ')')
        {
            while (!s.isEmpty() && s.stackTop() != '(')
            {
                output = output + s.stackTop();
                s.pop();
            }

            if (s.isEmpty())
                return "Invalid Expression";

            s.pop();
        }
        else if (ch == '+' || ch == '-' || ch == '*' || ch == '/')
        {
            while (!s.isEmpty() &&
                   s.stackTop() != '(' &&
                   precedence(s.stackTop()) >= precedence(ch))
            {
                output = output + s.stackTop();
                s.pop();
            }

            s.push(ch);
        }
        else
        {
            return "Invalid Expression";
        }
    }

    while (!s.isEmpty())
    {
        if (s.stackTop() == '(')
            return "Invalid Expression";

        output = output + s.stackTop();
        s.pop();
    }

    return output;
}

int main()
{
    string inputString = "(a + b) * c";

    cout << "Infix Expression: " << inputString << endl;

    string postfix = InfixToPostfix(inputString);

    cout << "Postfix Expression: " << postfix << endl;

    system("pause");
    return 0;
}
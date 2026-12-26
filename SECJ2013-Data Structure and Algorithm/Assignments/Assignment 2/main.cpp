#include <iostream>
#include <stack>
#include <string>
#include <cctype>
using namespace std;

bool checkBalanced(const string& inputString)
{
    stack<char> s;

    for (char ch : inputString)
    {
        if (ch == '(')
        {
            s.push('(');
        }
        else if (ch == ')')
        {
            if (s.empty())
            {
                return false;
            }

            s.pop();
        }
    }

    return s.empty();
}

int precedence(char op)
{
    if (op == '+' || op == '-')
        return 1;

    if (op == '*' || op == '/')
        return 2;

    return 0;
}

string infixToPostfix(const string& inputString)
{
    stack<char> s;
    string output;

    for (char ch : inputString)
    {
        
        if (isspace(static_cast<unsigned char>(ch)))
            continue;

        if (isalnum(static_cast<unsigned char>(ch)))
        {
            output += ch;
        }

        else if (ch == '+' || ch == '-' ||
                 ch == '*' || ch == '/')
        {
            while (!s.empty() &&
                   s.top() != '(' &&
                   precedence(s.top()) >= precedence(ch))
            {
                output += s.top();
                s.pop();
            }

            s.push(ch);
        }

        else if (ch == '(')
        {
            s.push(ch);
        }

        else if (ch == ')')
        {
            while (!s.empty() && s.top() != '(')
            {
                output += s.top();
                s.pop();
            }

            if (!s.empty() && s.top() == '(')
            {
                s.pop();
            }
        }
    }

    while (!s.empty())
    {
        output += s.top();
        s.pop();
    }

    return output;
}

int main()
{
    string parenthesesInput = "(a + b) * (c - d)";
    string infixInput = "(a + b) * c";

    cout << "Part 1: Parentheses Balancing"<< endl;
    cout << "Input: " << parenthesesInput << endl;

    if (checkBalanced(parenthesesInput))
    {
        cout << "Result: Balanced"<< endl << endl;
    }
    else
    {
        cout << "Result: Not Balanced" << endl << endl;
    }

    cout << "Part 2: Infix to Postfix" << endl;
    cout << "Input: " << infixInput << endl;
    cout << "Postfix: " << infixToPostfix(infixInput) << endl;


    system("pause");
    return 0;
}
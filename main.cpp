#include <iostream>
#include "stak.h"
#include <string>
#include <cstdlib>

using namespace std;

int getPriority(char op) {
    if(op == '='){
        return 1;
    }
    else if(op == '('){
        return 2;
    }
    else if(op == '+' or op == '-'){
        return 3;
    }
    else if(op == '*' or op == '/'){
        return 4;
    }
    else{
        return 0;
    }
}

double parseNumber(const string& str, size_t& index) {
    size_t start = index;
    if (str[index] == '+' || str[index] == '-') {
        index++;
    }

    while (index < str.length() && isdigit(str[index])) {
        index++;
    }
    if (index < str.length() && (str[index] == '.' || str[index] == ',')) {
        index++;
        while(index < str.length() && isdigit(str[index])){
            index++;
        }
    }

    if (index < str.length() && (str[index] == 'e' || str[index] == 'E')) {
        index++;
        if (index < str.length() && (str[index] == '+' || str[index] == '-')) {
            index++;
        }
        while(index < str.length() && isdigit(str[index])){
            index++;
        }
    }
    string numStr = str.substr(start, index - start);
    return atof(numStr.c_str());
}
double applyop(double a, double b, char c){
    switch(c){
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/':
            if(abs(b) < 1e-6){
                cout << "Деление на 0";
                exit(1);
            }
            return a / b;
        default: return 0;

    }
}
int main() {
    setlocale(LC_ALL, "Russian");

    //7+((6+2)/(1+1)-3)*(9+(2+5)*2)=
    string input;
    cin >> input;

    list<double> *X = NULL;
    list<char> *Y = NULL;
    string postfixstr = "";

    size_t i = 0;
    while (i < input.length()) {
        char token = input[i];
        if (token == ' ') {
            i++;
            continue;
        }

        bool isUnary = (token == '-' || token == '+') && (i == 0 || input[i - 1] == '(');

        if (isdigit(token) || isUnary) {
            double val = parseNumber(input, i);
            push(X, val);
            postfixstr += to_string(val) + " ";
            continue;
        }

        if (token == '(') {
            push(Y, token);
            i++;
            continue;
        }
        if (token == ')') {
            while (!isEmpty(Y) && top(Y) != '(') {
                char op = pop(Y);
                postfixstr += string(1, op) + " ";
                double val2 = pop(X);
                double val1 = pop(X);
                double result = applyop(val1, val2, op);
                push(X, result);
            }
            if (!isEmpty(Y)) pop(Y);
            i++;
            continue;
        }

        if (token == '+' || token == '-' || token == '*' || token == '/' || token == '=') {
            while (!isEmpty(Y) && top(Y) != '(' && getPriority(top(Y)) >= getPriority(token)) {
                char op = pop(Y);
                postfixstr += string(1, op) + " ";

                double val2 = pop(X);
                double val1 = pop(X);
                double result = applyop(val1, val2, op);
                push(X, result);
            }

            if (token != '=') {
                push(Y, token);
            } else {
                postfixstr += "= ";
            }
            i++;
        }
    }
    cout << "\nПостфиксная форма: " << postfixstr << endl;
    if (!isEmpty(X)) {
        cout << top(X) << endl;
    } else {
        cout << "Ошибка: выражение не было вычислено." << endl;
    }

    return 0;
}

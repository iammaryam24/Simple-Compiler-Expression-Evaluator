#include <iostream>
#include <stack>
#include <cctype>
using namespace std;

int evaluate(string expr) {
    stack<int> values;
    stack<char> ops;

    for (int i=0;i<expr.length();i++) {
        if (isdigit(expr[i])) {
            int val=0;
            while(i<expr.length() && isdigit(expr[i])) {
                val = (val*10) + (expr[i]-'0');
                i++;
            }
            values.push(val);
            i--;
        }
        else if (expr[i]=='(') ops.push('(');
        else if (expr[i]==')') {
            while(!ops.empty() && ops.top()!='(') {
                int b=values.top(); values.pop();
                int a=values.top(); values.pop();
                char op=ops.top(); ops.pop();
                if(op=='+') values.push(a+b);
                if(op=='-') values.push(a-b);
                if(op=='*') values.push(a*b);
                if(op=='/') values.push(a/b);
            }
            ops.pop();
        }
        else if (expr[i]=='+'||expr[i]=='-'||expr[i]=='*'||expr[i]=='/') {
            while(!ops.empty() && (ops.top()=='*'||ops.top()=='/')) {
                int b=values.top(); values.pop();
                int a=values.top(); values.pop();
                char op=ops.top(); ops.pop();
                if(op=='+') values.push(a+b);
                if(op=='-') values.push(a-b);
                if(op=='*') values.push(a*b);
                if(op=='/') values.push(a/b);
            }
            ops.push(expr[i]);
        }
    }
    while(!ops.empty()) {
        int b=values.top(); values.pop();
        int a=values.top(); values.pop();
        char op=ops.top(); ops.pop();
        if(op=='+') values.push(a+b);
        if(op=='-') values.push(a-b);
        if(op=='*') values.push(a*b);
        if(op=='/') values.push(a/b);
    }
    return values.top();
}

int main() {
    string expr;
    cout << "Enter expression (e.g., 3+2*4): ";
    cin >> expr;
    cout << "Result = " << evaluate(expr) << endl;
    return 0;
}

#include <iostream>
#include <stack>
#include <queue>
#include <string>
using namespace std;


//  1.1

class StackArray {
    int arr[100];
    int topIndex;

public:
    StackArray() {
        topIndex = -1;
    }

    bool isEmpty() {
        return topIndex == -1;
    }

    void push(int x) {
        if(topIndex == 99){
            cout << "Stack overflow\n";
            return;
        }
        arr[++topIndex] = x;
    }

    int pop() {
        if(isEmpty()){
            cout << "Stack empty\n";
            return -1;
        }
        return arr[topIndex--];
    }

    int peek() {
        if(isEmpty()){
            cout << "Stack empty\n";
            return -1;
        }
        return arr[topIndex];
    }
};


//  1.2 

bool checkBrackets(string s){
    stack<char> st;

    for(char c : s){

        if(c=='(' || c=='[' || c=='{')
            st.push(c);

        if(c==')' || c==']' || c=='}'){

            if(st.empty())
                return false;

            char t = st.top();
            st.pop();

            if((c==')' && t!='(') ||
               (c==']' && t!='[') ||
               (c=='}' && t!='{'))
               return false;
        }
    }

    return st.empty();
}

//  1.3

string reverseString(string s){

    stack<char> st;

    for(char c : s)
        st.push(c);

    string result="";

    while(!st.empty()){
        result += st.top();
        st.pop();
    }

    return result;
}

//  1.4 

int postfix(string exp){

    stack<int> st;

    for(int i=0;i<exp.size();i++){

        if(exp[i]==' ')
            continue;

        if(isdigit(exp[i])){
            st.push(exp[i]-'0');
        }

        else{
            int b = st.top(); st.pop();
            int a = st.top(); st.pop();

            if(exp[i]=='+') st.push(a+b);
            if(exp[i]=='-') st.push(a-b);
            if(exp[i]=='*') st.push(a*b);
            if(exp[i]=='/') st.push(a/b);
        }
    }

    return st.top();
}

//  2.1 

class QueueArray{

    int arr[100];
    int front;
    int rear;
    int count;

public:

    QueueArray(){
        front = 0;
        rear = -1;
        count = 0;
    }

    bool isEmpty(){
        return count==0;
    }

    void enqueue(int x){
        if(count==100){
            cout<<"Queue full\n";
            return;
        }

        rear = (rear+1)%100;
        arr[rear]=x;
        count++;
    }

    int dequeue(){

        if(isEmpty()){
            cout<<"Queue empty\n";
            return -1;
        }

        int x = arr[front];
        front = (front+1)%100;
        count--;

        return x;
    }

    int peek(){
        return arr[front];
    }
};

//  2.2 

void binaryNumbers(int n){

    queue<string> q;

    q.push("1");

    for(int i=0;i<n;i++){

        string s=q.front();
        q.pop();

        cout<<s<<" ";

        q.push(s+"0");
        q.push(s+"1");
    }

    cout<<endl;
}

// 2.3 
void reverseK(queue<int>& q, int k){

    stack<int> st;

    for(int i=0;i<k;i++){
        st.push(q.front());
        q.pop();
    }

    while(!st.empty()){
        q.push(st.top());
        st.pop();
    }

    int size = q.size()-k;

    for(int i=0;i<size;i++){
        q.push(q.front());
        q.pop();
    }
}


//  3.1 

class QueueTwoStacks{

    stack<int> s1,s2;

public:

    void enqueue(int x){
        s1.push(x);
    }

    int dequeue(){

        if(s2.empty()){
            while(!s1.empty()){
                s2.push(s1.top());
                s1.pop();
            }
        }

        int x=s2.top();
        s2.pop();
        return x;
    }
};


//  3.2

class MinStack{

    stack<int> s;
    stack<int> minStack;

public:

    void push(int x){

        s.push(x);

        if(minStack.empty() || x<=minStack.top())
            minStack.push(x);
    }

    void pop(){

        if(s.top()==minStack.top())
            minStack.pop();

        s.pop();
    }

    int top(){
        return s.top();
    }

    int getMin(){
        return minStack.top();
    }
};

// MAIN

int main(){

    cout<<"Task 1.1\n";
    StackArray st;
    st.push(10);
    st.push(20);
    cout<<st.pop()<<endl;

    cout<<"\nTask 1.2\n";
    cout<<checkBrackets("(a+[b*c])")<<endl;

    cout<<"\nTask 1.3\n";
    cout<<reverseString("Hello")<<endl;

    cout<<"\nTask 1.4\n";
    cout<<postfix("231*+9-")<<endl;

    cout<<"\nTask 2.1\n";
    QueueArray q;
    q.enqueue(10);
    q.enqueue(20);
    cout<<q.dequeue()<<endl;

    cout<<"\nTask 2.2\n";
    binaryNumbers(5);

    cout<<"\nTask 2.3\n";
    queue<int> q2;
    q2.push(10); q2.push(20); q2.push(30); q2.push(40); q2.push(50);
    reverseK(q2,3);

    while(!q2.empty()){
        cout<<q2.front()<<" ";
        q2.pop();
    }

    cout<<"\n\nTask 3.1\n";
    QueueTwoStacks q3;
    q3.enqueue(5);
    q3.enqueue(7);
    cout<<q3.dequeue()<<endl;

    cout<<"\nTask 3.2\n";
    MinStack ms;
    ms.push(5);
    ms.push(2);
    ms.push(8);
    cout<<"min="<<ms.getMin()<<endl;

}
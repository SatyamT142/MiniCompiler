// THE OWN MINI - COMPILER  MINI-C IN IN C +++ ...............
#include<iostream> 
#include<vector>
#include<string>
#include<cctype> // a header file that provides functions to check and convert chars
using namespace std ; 

// instructions for our virtual machine ....
enum Opcode { // FOR DEFINING AND CLASSIFICATION AND IT DEFAULT START WITH 0 .. 
  PUSH, 
  ADD,
  SUB,
  MUL,
  DIV,
}; 


struct Instruction { // humne operation or value jaise related info ko ek sath rakha  
  Opcode operation; 
  int value ; 
}; 


class MiniCompiler {
  vector<string> tokens;  // tokens ki storage  , PUSH , 10 , PUSH, 20 , ADD  
  vector<Instruction> code ; // Storage of operation and value , PUSH , 10  
 int pos = 0 ; // compiler currently at which token position ... 

 public: 
// LEXER ... 

void TOKENIZE(string input) { // push 10 
 for(int i  = 0 ; i < input.length() ; i ++) {

if(isspace(input[i]))
 continue ; 

 if(isdigit(input[i])){
 string number=""; 
 while(i < input.length() && isdigit(input[i])){
   number+= input[i] ; 
   i ++ ; 

 }
 tokens.push_back(number);
  i -- ;  // if its 123A the i -- ensures that a doesnt get skipped 
 } else {

tokens.push_back(string(1,input[i])); // current character ko string banao
 }
 }
}

// add instructions to generate code 
void emit(Opcode op , int value = 0 ){ // emit(PUSH,10)
 
 code.push_back({op,value});
}
// PARSER: Handles addtion and sbustraction 
void expression() {


term(); 

while(pos < tokens.size() && (tokens[pos] == "+"||tokens[pos]=="-")){

string op = tokens[pos++];
term();

if(op == "+")
  emit(ADD) ; 
  else 
  emit(SUB);
}
}
//Handles multiplication and division 
void term() {


factor() ;

while(pos < tokens.size() && (tokens[pos] == "*" || tokens[pos] == "/")) {

string op = tokens[pos++];
factor();

if(op == "*")
  emit(MUL);
  else
  emit(DIV);
}
}

// Handles numbers and parentheses 
void factor() {

if(tokens[pos] == "("){
    pos++ ; 
    expression() ; 
 pos++ ; // skip closing bracket
}else {


    int number = stoi(tokens[pos++]);
    emit (PUSH , number);
}
}

//COMPILER ENTRY POINT 
void compile (string input) {

tokens.clear() ; 
code.clear();
pos = 0 ;
TOKENIZE(input);
expression(); 
}

//VIRTUAL MCHINE 
void execute() {


    vector<int> stack ; 
    for(auto instruction : code) { // code = {op,value} ,instruct = {PUSH,10}
    if(instruction.operation == PUSH) {

// stack back give the last element of the stack .... 
        stack.push_back(instruction.value);
    }
    else {

int b = stack.back() ; 
stack.pop_back() ; 

int a = stack.back(); 
stack.pop_back();

int result = 0 ; 

switch 
(instruction.operation) {

case ADD: result= a + b ; break ; // case milgya bahar nikal jao 
case SUB: result = a - b ; 
break ; 
case MUL: result = a *b ; 
break ; 
case DIV : result = a /b ;
break ; 
default: break ;  
} 

stack.push_back(result);
    }
}
cout<<"Final Output: "<<stack.back()<<endl; 
}

 // Display generated instructions
    void showCode() {

        cout << "\nGenerated Instructions:\n";

        for (auto instruction : code) {

            switch (instruction.operation) { // instrcution.op = PUSH 

                case PUSH:
                    cout << "PUSH " << instruction.value << endl;
                    break;

                case ADD: cout << "ADD" << endl; break;
                case SUB: cout << "SUB" << endl; break;
                case MUL: cout << "MUL" << endl; break;
                case DIV: cout << "DIV" << endl; break;
            }
        }
    }
};

int main() {

    MiniCompiler compiler;

    string input;

    cout << "Enter expression: ";
    getline(cin, input);

    compiler.compile(input);

    compiler.showCode();

    compiler.execute();

    return 0;
}

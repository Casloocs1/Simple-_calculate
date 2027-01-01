#include "lib.h"
#include "data_structure.h"
#include "sub_function.h"

void Algorithm(std::string s,std::queue<std::string>& q,std::stack<std::string>& st){
	while (!q.empty()) q.pop();
	while (!st.empty()) st.pop();
	//clean stack
	int size = s.length();
	int is_operand = 1;//init with ~ first
	//init
	
	//loop check
	for (int i=0;i<size;i++){
		if (isdigit(s[i])||s[i]=='.') {
			is_operand = 0;//digit is -
			std::string number="";
			while(isdigit(s[i])||s[i]=='.') number+=s[i++];
			i--;
			q.push(number);//push number to Queue
		}
		else{
			// just + or -
			if (s[i]=='+'||s[i]=='-'){
				if (is_operand&&s[i]=='-') s[i]='~';//change to ~ if ~ and input is -
				is_operand = 1;// + - is ~
				std::string op="";//~ is first piority //s[i] == ~ ignore it
				while(s[i]!='~'&&!st.empty()&&(st.top()=="-"||st.top()=="+"||st.top()=="*"||st.top()=="/"||st.top()=="~")){
					q.push(st.top());
					st.pop();//if +/- higher or equal piority push higher or equal to queue
				}
				op+=s[i];
				st.push(op);//push the operator to stack
			}
			// just / or *
			else if (s[i]=='*'||s[i]=='/'){
				is_operand = 1;// * / is ~
				std::string op="";//~ is first piority
				while(!st.empty()&&(st.top()=="*"||st.top()=="/"||st.top()=="~")){
					q.push(st.top());
					st.pop();//if */'/' higher or equal piority push higher or equal to queue
				}
				op+=s[i];
				st.push(op);//push the operator to stack
			}
			// just )
			else if (s[i]==')'){ 
				is_operand = 0;// ) is -
				while (!st.empty() && st.top()!="("){
					q.push(st.top());//move all operator from stack to queue if see ')'
					st.pop();
				}
				if(!st.empty()&&st.top()=="(") st.pop(); //pop '('
			}
			// just (
			else if (s[i]== '(') {
				is_operand = 1;// is (
				std::string op=""; //only push if  find '(' to avoid ' ' 
				op+=s[i];
				st.push(op);
			}
		}
	}
	//move all 
	while(!st.empty()){ 
		if(st.top()=="("){
			while (!q.empty()) q.pop();//check if (
			return;
		}
		q.push(st.top());//to empty stack and move it to queue
		st.pop();
	}
}
std::string out(std::queue<std::string>& q,std::stack<double>& output,std::stack<std::string> st){
	//check empty
	if (st.empty()&&q.empty()) return "";
	//clean output
	while (!output.empty())output.pop();
	//calc loop
	while (!q.empty()){
		//negative number
		if (q.front()=="~"){
			if(output.empty()) return "ERROR"; //just ~ ERROR
			output.top() = -output.top();//change to negative number
			q.pop();
		}
		//calc with + - * /
		else if (output.size() >= 2 && (q.front()=="+"||q.front()=="-"||q.front()=="*"||q.front()=="/")){//if an operator pick 2 frist number in stack to calculate
			double a=double(output.top());
			output.pop();
			double b=double(output.top());
			output.pop();
			double sol;
			if (q.front()=="+") sol = b+a;
			else if (q.front()=="-") sol = b-a;
			else if (q.front()=="*") sol = b*a;
			else if (q.front()=="/" && a != 0) sol = b/a; //must checking if it divided by 0 //i will fix if it float later 
			else return "Error";
			output.push(sol);//push a number after calculate
			q.pop();
		}
		//push number
		else if (is_number(q.front())){
			double n = std::stod(q.front());
			output.push(n);
			q.pop();//if it is a number just push it to stack
		}
		//check error syntax
		else if (output.size() <2) return "ERROR";
		else q.pop();//if trash value just pop
	}
	//check error syntax
	if (output.size()>1) return "ERROR"; 
	//format result
	std::string res = output.empty()? "ERROR" : std::format("{:.2f}",output.top());//result
	if(!res.empty()){
		res.erase(res.find_last_not_of('0')+1);
		if (res.back()=='.') res.pop_back();
	}
	//return output
	return res;
}

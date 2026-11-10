#include <iostream>
#include <fstream>
using namespace std;

bool isdigit(char c){
	return c >= '0' && c <= '9';
	}
bool isletter(char c){
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
	}



int main(){
	ifstream fin("input.txt");
	
	if(!fin.is_open()){
		cout<<"Error"<<endl;
		return 1;
		}
	
	string mas;
	bool hasword = false;
	int sum = 0;
	
	
	while(fin>>mas){
		int val;
		size_t pos;
		
		try {
			val = stoi(mas, &pos);
			}
		catch(...){
			continue;
			}
		
		bool ok = true;
		
		if(pos < mas.size()){
			char c = mas[pos];
			
			if(isletter(c) || isdigit(c) || c == '+' || c == '-' || c == '.' || c == ','){
				ok = false;
				}
			}
		if(ok) {
			sum += val;
			hasword = true;
			}
	
	}
	
	if(!hasword) {cout<<"Error"<<endl; return 2;}
	
	cout<<sum<<endl;
	
	}

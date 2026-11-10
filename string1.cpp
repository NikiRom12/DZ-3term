#include <iostream>
#include <fstream>
using namespace std;

int main(){
	ifstream fin("input.txt");
	
	if(!fin.is_open()){
		cout<<"Error"<<endl;
		return 1;
		}
	
	string mas;
	int count = 0;
	bool hasword = false;
	
	
	while(fin>>mas){
		int len = mas.length();
		hasword = true;
		
		if(mas[0] == 'a' && mas[len - 1] == 'a') count++;
		}
	
	if(!hasword) {cout<<"Error"<<endl; return 2;}
	
	cout<<"Count = "<<count<<endl;
	
	return 0;
	}

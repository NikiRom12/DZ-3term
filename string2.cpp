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
	size_t found;
	bool hasword = false;
	
	
	while(fin>>mas){
		hasword = true;
		
		found = mas.find("ab");
		
		while(found != string::npos){
			mas.replace(found, 2, "klm");
			found = mas.find("ab", found + 3);
		}	
		
		cout<<mas<<" ";
	
	}
	
	if(!hasword) {cout<<"Error"<<endl; return 2;}
	
	
	
	}

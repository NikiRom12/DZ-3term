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
		
		if(pos == mas.size()){
			sum += val;
			hasword = true;
		
	
	}
}
	if(!hasword) {cout<<"Error0"<<endl; return 2;}
	
	cout<<sum<<endl;
	
	
}

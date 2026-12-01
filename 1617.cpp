#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
using namespace std;

struct users{
	string name;
	string surname;
	int id;
	int dq;
	};
	
	
	
	
	
int main(){
	vector<users> v;
	users u;
	
	ifstream fin("input.txt");
	ofstream fout("output.txt");
	
	
	while(fin >> u.surname >> u.name >> u.id >> u.dq){
		v.push_back(u);
		}
	
	vector<users> ok;
	
	for(size_t i = 0; i < v.size(); i++){
		if( v[i].dq >= 1000){
			ok.push_back(v[i]);
			}
		}
	
	sort(ok.begin(), ok.end(), [](users a, users b){return a.name < b.name;});
		
		for(auto i : ok){
			fout<<"Name: "<<i.name<<" Id: "<<i.id<<endl;
			}
	
	return 0;
	}

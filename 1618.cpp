#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
using namespace std;

struct users{
	string name;
	string surname;
	int dq;
	int id;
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
		if(v[i].dq >= 1000){
			ok.push_back(v[i]);}
		}
	
	sort(ok.begin(), ok.end(), [](users a, users b) {if(a.surname == b.surname) return a.id < b.id; else return a.surname < b.surname;});
	
	
	for(auto i : ok){
		fout<<"Surname: "<<i.surname<<" Id: "<<i.id<<endl;
		
		}
	
	}

#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

struct elem{
	int val;
	elem* left;
	elem* right;
	
	elem(int v = 0, elem* l = nullptr, elem* r = nullptr) : val(v), left(l), right(r) {}
	};
	

class tree{
	private:
	elem* root;
	
	public:
	
	tree() : root(nullptr) {}
	
	void insert(int value){
		elem* newel = new elem(value);
		
		if(root == nullptr) {
			root = newel;
			return;
		}
		
		elem* current = root;
		elem* parent = nullptr;
		
		while(current != nullptr){
			parent = current;
			
			if(value > current->val) {
				current = current->right;
				}
				 
			else if (value < current->val) {
				current = current->left;
				}
			
			else {
				delete newel;
				return;
				}
			
			}
		
		if(value >= parent->val)
			parent->right = newel;
		
		else
			parent->left = newel;
			
			}
		
		
		void find(int value){
			elem* current = root;
			
			while(current != nullptr){	
			if(value == current->val){
				cout<<"Found"<<endl;
				return;
				}	
				
			else if(value >= current->val) {
				current = current->right;
				}
				 
			else if (value < current->val) {
				current = current->left;
				}
				
			
			}
			
			cout<<"Not found"<<endl;	
		}
		
		
		void obxod(){
			if (root == nullptr) {
            cout << "[]" << endl;
            return;
        }
			
			queue<pair<elem*, int>> q;
			vector<pair<elem*, int>> v;
			
			q.push({root, 0});
			
	
			while(!(q.empty())){
				elem* current = q.front().first;
				int index = q.front().second;
				q.pop();
				v.push_back({current, index});
			
				
				if(current != nullptr){
					q.push({current->left, 2*index + 1});
					q.push({current->right, 2*index + 2});				
					}
				}
			
			
			
			
			while(!v.empty() && v.back().first == nullptr){
				v.pop_back();
				}
			
			cout<<endl;
			cout << "[ ";
			
			for(size_t i = 0; i < v.size(); i++){
				if(v[i].first == nullptr){
					cout << "null";
				}
				else {
					cout << v[i].first->val;
				}
					
				if(i != v.size() - 1){
					cout << ", ";
					}	
				}
			if(v.back().second % 2 == 1){
				cout << ", null";
				}
			cout << " ]";
			
			}
		
		
		void count(int n){
			if (root == nullptr) {
            cout << "[]" << endl;
            return;
        }
			int count = 0;
			
			queue<pair<elem*, int>> q;
			
			q.push({root, 0});
			
	
			while(!(q.empty())){
				elem* current = q.front().first;
				int level = q.front().second;
				q.pop();
			
				if (current == nullptr){
					continue;
					}
			
				if (level == n){
					count++;
					}
			
				if(level < n){
					q.push({current->left, level + 1});
					q.push({current->right, level + 1});					
					}
				}
			
			cout<<">Count: "<<count<<endl;
			
			}
		
		
		void remove(int value){
			elem* current = root;
			elem* parent = nullptr;
		

		while (current != nullptr && current->val != value) {
			parent = current;
			if(value >= current->val) {
				current = current->right;
				}
				 
			else if (value < current->val) {
				current = current->left;
				}
			}
		
		if (current == nullptr)
			return;
		
		if (current->left != nullptr && current->right != nullptr) {
			elem* preeParent = current;
			elem* pree = current->right;
		
		while (pree->left != nullptr) {
			preeParent = pree;
			pree = pree->left;
		}
			
		current->val = pree->val;
		
		if (preeParent->left == pree)
			preeParent->left = pree->right;
		else
			preeParent->right = pree->right;
		
		delete pree;
		return;
	}
		
		elem* child;
		if (current->left != nullptr)
			child = current->left;
		else
			child = current->right;

	if (parent == nullptr)
		root = child;
	else if (parent->left == current)
		parent->left = child;
	else{
		parent->right = child;}

		delete current;
		
		
		}
		
		void max(){
			elem* current = root;
			
			while(current != nullptr  && current->right != nullptr){	
					current = current->right;	
			} 
			cout<<"Max: "<<current->val<<endl;
		}	
		
		};
	
	
int main() {
tree t;
tree t1;

for (int x : {50, 30, 70, 100, 20, 60, 75, 80, 10})
	t.insert(x);
	
t.obxod();       
t.find(45);     
t.find(100);    
t1.obxod();


t.max();

int n;
cout << "Level? " << endl;
cin >> n;
t.count(n);
}
	
	
	
	
	
	

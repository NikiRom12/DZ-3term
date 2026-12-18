#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <random>
#include <cmath>
#include <ctime>
using namespace std;

//обьявляем эта
const double eta = 0.001;


struct Point{
	double x, y;
	int mark;
};



double sigmoid(double z){
	return 1.0 / (1.0 + exp(-z));
}


class Layer{
	public:
	int n_in;
	int n_out;
	
	vector<vector<double>> w;
	vector<vector<double>> dw;
	vector<double> b;
	vector<double> db;
	
	vector<double> f;
	vector<double> h;
	vector<double> x;
	vector<double> delta;
	
	Layer(int in, int out, mt19937 &gen) : n_in(in), n_out(out), 
	w(out, vector<double>(in, 0.0)), dw(out, vector<double>(in, 0.0)), 
	b(out, 0.0), db(out, 0.0), 
	f(out, 0.0), h(out, 0.0), 
	x(in, 0.0), delta(out, 0.0)
	{
		uniform_real_distribution<double> dist(-0.1, 0.1);
		for(int i = 0; i < n_out; i++)
			for(int j = 0; j < n_in; j++)
				w[i][j] = dist(gen);
	}
	
	//прямой проход
	void forward(const vector<double> &in, bool is_output){
		x = in;
		for(int i = 0; i < n_out; i++){
			f[i] = b[i];
			for(int j = 0; j < n_in; j++)
				f[i] += w[i][j]*x[j];
			
			if(is_output)
				h[i] = sigmoid(f[i]);
			else
				h[i] = tanh(f[i]);
		}	
	}

	//обратный проход
	vector<double> backward(){
		vector<double> back(n_in, 0.0);
		for(int i = 0; i < n_out; i++){
			db[i] = delta[i];
			for(int j = 0; j < n_in; j++){
				dw[i][j] = delta[i]*x[j]; 
				back[j] += w[i][j]*delta[i];
			}
		}
		return back;
	}
	
	//новые веса и смещения	
	void new_val(double eta){
		for(int i = 0; i < n_out; i++){
			b[i] = b[i] - eta*db[i];
			for(int j = 0; j < n_in; j++)
				w[i][j] = w[i][j] - eta*dw[i][j];
		}
	}		
};

class Nnet{
	public:
	vector<Layer> L;
	
	Nnet(const vector<int> &sizes, mt19937 &gen){
		for(size_t i = 1; i < sizes.size(); i++){
			L.push_back(Layer(sizes[i-1], sizes[i], gen));
		}
	}
	
	//прямой проход
	double forward(const vector<double> &x){
		vector<double> cur = x;
		for(size_t i = 0; i < L.size(); i++){
			L[i].forward(cur, i == L.size() - 1);
			cur = L[i].h;
		}
		return L.back().h[0];
	}
	
	//обратное распространение ошибки
	void backward(int y){
		double p = L.back().h[0];
		L.back().delta[0] = p - y;
		
		for(size_t i = 1; i <= L.size(); i++){
			int index = L.size() - i;
			vector<double> back = L[index].backward();
			if(index > 0){
				for(int j = 0; j < L[index - 1].n_out; j++){
					double h_val = L[index - 1].h[j];
					L[index - 1].delta[j] = (1.0 - h_val * h_val) * back[j];
				}  
			}
		}
	}
 	
	//новые веса и смещения
 	void new_val(double eta){
	 	for(auto &layer : L)
		 	layer.new_val(eta);
	}
 
 	//обучение сети
	void train(Nnet &net, const vector<Point> &v, int k){
		for(int i = 0; i < k; i++){
			for(auto &j : v){
				net.forward({j.x, j.y});
				net.backward(j.mark);
				net.new_val(eta);
			}
		}		
	}

	//проверка точности
	double accuracy(Nnet &net, const vector<Point> &v){
		int correct = 0;
		for(size_t i = 0; i < v.size(); i++){
			double p = net.forward({v[i].x, v[i].y});
			int p_right = (p >= 0.5) ? 1 : 0;
			if(p_right == v[i].mark){
				correct++;
			} 
		}
		return 100.0 * correct / v.size();
	}
};
	
	double loss_function(double p, double y){
		return -(y * log(p) + (1.0 - y) * log(1.0 - p));
	}
	
	double loss(Nnet &net, const vector<Point> &v){
		double total = 0.0;
		for(const auto &pt : v){
			double p = net.forward({pt.x, pt.y});
			total += loss_function(p, pt.mark);
		}
		return total / v.size();
	}


void shuffle_data(vector<Point> &v){
	random_device rd;
	mt19937 gen(rd());
	
	shuffle(v.begin(), v.end(), gen);
}

void normalize_data(vector<Point> &v, double x_min, double x_max, double y_min, double y_max){
	for(size_t i = 0; i < v.size(); i++){
		double x = v[i].x;
		double y = v[i].y;
		v[i].x = (x-x_min)/(x_max - x_min);
		v[i].y = (y-y_min)/(y_max - y_min);
	}
}

int main(){
	
	clock_t start = clock();
	
	ifstream fin1("points_4.txt");
	if(!(fin1.is_open())){
		cout << "Error" << endl;
		return 1;
	}
		
	vector<Point> v1; 
	Point a;
	int n; //количество точек в файле
	
	fin1 >> n;
	
	for(int i = 0; i < n; i++){
		fin1 >> a.x >> a.y >> a.mark;
		v1.push_back(a);
	}
	
	shuffle_data(v1);
	
	vector<Point> v_class0;
	vector<Point> v_class1;
	
	//Заполняем векторы с метками 1 и 0
	for(int i = 0; i < n; i++){
		if(v1[i].mark == 1){
			v_class1.push_back(v1[i]);
		}
		else v_class0.push_back(v1[i]);
	}
	
	shuffle_data(v_class0);
	shuffle_data(v_class1);
	
	size_t train0 = 0.8 * v_class0.size();
	size_t train1 = 0.8 * v_class1.size();
	
	vector<Point> v_train;
	
	//80% Обучающих
	for(size_t i = 0; i < train0; i++){
		v_train.push_back(v_class0[i]);
	}
	
	for(size_t i = 0; i < train1; i++){
		v_train.push_back(v_class1[i]);
	}
	
	shuffle_data(v_train);
	
	vector<Point> v_val;
	
	//20% Валидационных
	for(size_t i = train0; i < v_class0.size(); i++){
		v_val.push_back(v_class0[i]);
	}
	
	for(size_t i = train1; i < v_class1.size(); i++){
		v_val.push_back(v_class1[i]);
	}
	
	shuffle_data(v_val);
	
	auto max_x = max_element(v_train.begin(), v_train.end(), [](Point a, Point b){return a.x < b.x;});
	auto min_x = min_element(v_train.begin(), v_train.end(), [](Point a, Point b){return a.x < b.x;});	
	double x_max = max_x->x;
	double x_min = min_x->x;
	
	auto max_y = max_element(v_train.begin(), v_train.end(), [](Point a, Point b){return a.y < b.y;});
	auto min_y = min_element(v_train.begin(), v_train.end(), [](Point a, Point b){return a.y < b.y;});	
	double y_max = max_y->y;
	double y_min = min_y->y;

	normalize_data(v_train, x_min, x_max, y_min, y_max);
	normalize_data(v_val, x_min, x_max, y_min, y_max);	
	
	random_device rd;
	mt19937 gen(rd());

	
	Nnet net({2, 8, 8, 1}, gen);
	
	net.train(net, v_train, 1000);

	cout << "Train accuracy: " << net.accuracy(net, v_train) << "%" << endl;
	cout << "Val accuracy: " << net.accuracy(net, v_val) << "%" << endl;


	ofstream fout_val("val_pred.txt");
	for (const auto &pt : v_val) {
		double p = net.forward({pt.x, pt.y});
		int pred = (p >= 0.5) ? 1 : 0;
		fout_val << pt.x << " " << pt.y << " " << pt.mark << " " << pred << "\n";
	}
	fout_val.close();

	
	ofstream fout_loss("loss.txt");
	for(int k = 0; k < 1000; k++){
		net.train(net, v_train, 1);                      
		fout_loss << k << " " << loss(net, v_val) <<endl;      
	}
	fout_loss.close();

	cout << "Done!" << endl;
	
	clock_t end = clock();
	
	cout<<"Time(no flags): " << double(end - start) / CLOCKS_PER_SEC << endl;
	
	return 0;

}

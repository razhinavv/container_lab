#include <vector>
#include <list>
#include <set>
#include <fstream>
#include <chrono>
#include <random>

using clock_t = std::chrono::high_resolution_clock;

static int rand_int() {
	static std::mt19937 gen(123);	    
    	static std::uniform_int_distribution<int> dist(0, 1'000'000);	
	return dist(gen);
}

static double measure(auto&& f) {	
    	auto start = clock_t::now();	  
  	f();
	auto end = clock_t::now();	
	return std::chrono::duration<double, std::nano>(end - start).count();
}

int main() {
	std::ofstream out("../data/traversal.csv");	    
    	out << "size,vector,list,set\n";
	std::vector<size_t> sizes = {1000, 5000, 10000, 20000, 50000};	        
	const int REPEATS = 50;		    
	for (auto size : sizes) {				 
     		double v_t = 0, l_t = 0, s_t = 0;				         
	     	for (int r = 0; r < REPEATS; r++) {						
			std::vector<int> v(size, 1);						
			std::list<int> l(size, 1);						
			std::set<int> s;						
			for (int i = 0; i < size; i++) s.insert(i);
			v_t += measure([&]() {								
					for (auto &x : v) x++;					
					});
			l_t += measure([&]() {					
					for (auto &x : l) x++;					
					});					
			s_t += measure([&]() {					
					for (auto it = s.begin(); it != s.end(); ++it) {					
					volatile int x = *it;											
					}							
					});					
		}		
		out << size << "," << v_t / REPEATS << "," << l_t / REPEATS << "," << s_t / REPEATS << "\n";							      
      	}
}

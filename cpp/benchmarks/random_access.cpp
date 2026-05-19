#include <vector>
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
	std::ofstream out("../data/random_access.csv");	   
    	out << "size,std,custom\n";		 
     	std::vector<size_t> sizes = {1000, 5000, 10000, 50000, 100000};		    
    	const int REPEATS = 500;		
	for (auto size : sizes) {				 
     		std::vector<int> v(size, 1);				
		Subvector<int> sv(size, 1);					
		double std_t = 0;					
		double custom_t = 0;				
		for (int r = 0; r < REPEATS; r++) {						
			std_t += measure([&]() {						
					volatile int x = v[rand_int() % size];						
					});
			custom_t += measure([&]() {					
					volatile int x = sv[rand_int() % size];						
					});									
		}		
		out << size << "," << std_t / REPEATS << "," << custom_t / REPEATS << "\n";							
	}
}

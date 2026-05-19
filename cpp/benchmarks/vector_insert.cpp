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
	std::ofstream out("../data/vector_insert.csv");	    
    	out << "size,std,custom\n";
	std::vector<size_t> sizes = {100, 500, 1000, 2000, 5000, 10000, 20000, 50000};		    
    	const int REPEATS = 30;			 
     	for (auto size : sizes) {				 
     		double std_time = 0;				
		double custom_time = 0;			
		for (int r = 0; r < REPEATS; r++) {						
			std::vector<int> v;						
			v.reserve(size);			
			std_time += measure([&]() {					
					for (size_t i = 0; i < size; i++) {						
					auto pos = v.begin() + (rand_int() % (v.size() + 1));									
					v.insert(pos, rand_int());						
					}
								
			});

		}						       
	   	for (int r = 0; r < REPEATS; r++) {						
			Subvector<int> v;						
			v.reserve(size);					
			custom_time += measure([&]() {					
					for (size_t i = 0; i < size; i++) {						
					size_t pos = rand_int() % (v.size() + 1);									
					v.insert(pos, rand_int());										
					}								
					});					
		}							        
	    	out << size << "," << std_time / REPEATS << "," << custom_time / REPEATS << "\n";				
	}
}

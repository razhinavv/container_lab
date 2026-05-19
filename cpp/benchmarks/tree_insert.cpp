#include <set>
#include <map>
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
      	std::ofstream out("../data/tree_insert.csv");	    
    	out << "size,set,map,multiset,multimap\n";		
    	std::vector<size_t> sizes = {100, 500, 1000, 2000, 5000, 10000, 20000, 50000};		  
  	const int REPEATS = 20;		    
	for (auto size : sizes) {				 
     		double set_t = 0, map_t = 0, mset_t = 0, mmap_t = 0;				           
	       	for (int r = 0; r < REPEATS; r++) {						
			set_t += measure([&]() {						
					std::set<int> s;						
					for (size_t i = 0; i < size; i++)							
					s.insert(rand_int());									
					});				
			map_t += measure([&]() {					
					std::map<int,int> m;						
					for (size_t i = 0; i < size; i++)							
					m[rand_int()] = i;									
					});					
			mset_t += measure([&]() {					
					std::multiset<int> s;						
					for (size_t i = 0; i < size; i++)							
					s.insert(rand_int());									
					});					
			mmap_t += measure([&]() {					
					std::multimap<int,int> m;						
					for (size_t i = 0; i < size; i++)								
					m.insert({rand_int(), i});									
					});								
		}		
		out << size << "," << set_t / REPEATS << "," << map_t / REPEATS << "," << mset_t / REPEATS << "," << mmap_t / REPEATS << "\n";							
       	}
}

#include <list>
#include <forward_list>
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
	    std::ofstream out("../data/list_pushfront.csv");	
    	    out << "size,list,forward_list,custom\n";	  
	    std::vector<size_t> sizes = {100, 500, 1000, 2000, 5000, 10000, 20000};	    
	    const int REPEATS = 50;	
	    for (auto size : sizes) {			     
	     	    double list_t = 0;				
		    double fl_t = 0;				
		    double custom_t = 0;					
		    for (int r = 0; r < REPEATS; r++) {						
			    list_t += measure([&]() {						
					    std::list<int> l;						
					    for (size_t i = 0; i < size; i++) l.push_front(rand_int());					    
					    });					
			    fl_t += measure([&]() {					
					    std::forward_list<int> l;						
					    for (size_t i = 0; i < size; i++)								
					    l.push_front(rand_int());									
					    });
			    custom_t += measure([&]() {			
					    SubforwardList<int> l;						
					    for (size_t i = 0; i < size; i++)								
					    l.push_front(rand_int());									
					    });								
		    }		
		    out << size << "," << list_t / REPEATS << "," << fl_t / REPEATS << "," << custom_t / REPEATS << "\n";								    
	    }
}

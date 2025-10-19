#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <numeric>

/**
 * @brief 
 */
void setup_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
}

/**
 * @brief 
 * @param in 
 * @param out 
 */
void solve(std::istream& in, std::ostream& out) {
    long long n, a, b;
    in >> n >> a >> b;


    long long p1 = -1;
    for (long long i = a; i >= 1; --i) {
        if (b % i == 0) {
            p1 = i;
            break;
        }
    }
    
    
    long long p2 = b / p1;

   
    out << p1;
    for (int i = 0; i < n - 1; ++i) {
        out << " " << 1;
    }

    out << " " << p2;
    for (int i = 0; i < n - 1; ++i) {
        out << " " << 1;
    }
    out << "\n";
}

int main() {
    setup_io();

    
    std::ifstream fin("final_product_chapter_1_input.txt");
    std::ofstream fout("output.txt");


    if (!fin.is_open() || !fout.is_open()) {
       
        return 1;
    }
    
    int t = 0;
    
    if (!(fin >> t)) {
        t = 0; 
    }

    for (int i = 1; i <= t; ++i) {
        fout << "Case #" << i << ": ";
        solve(fin, fout);
    }

    return 0;
}

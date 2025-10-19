#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <algorithm>
#include <cmath>

using namespace std;

const long long MOD = 1000000007;

// Fast modular exponentiation
long long mod_pow(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

// Modular inverse using Fermat's little theorem
long long mod_inv(long long a, long long mod) {
    return mod_pow(a, mod - 2, mod);
}

// Precomputed factorials up to a reasonable limit for small exponents
const int MAX_EXP = 150; // Maximum exponent we expect in prime factorization

vector<long long> fact;
vector<long long> inv_fact;

void precompute_factorials(int n) {
    fact.resize(n + 1);
    inv_fact.resize(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; i++) {
        fact[i] = (fact[i - 1] * i) % MOD;
    }
    inv_fact[n] = mod_inv(fact[n], MOD);
    for (int i = n - 1; i >= 0; i--) {
        inv_fact[i] = (inv_fact[i + 1] * (i + 1)) % MOD;
    }
}

// Compute C(n, k) mod MOD for n up to MAX_EXP
long long nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return (fact[n] * inv_fact[r] % MOD) * inv_fact[n - r] % MOD;
}

// Compute C(e + N - 1, N - 1) mod MOD for large N
// Using the formula: C(e + N - 1, N - 1) = ∏_{i=1}^e (N + e - i) / i
long long comb_large_N(long long e, long long N) {
    if (e == 0) return 1;
    
    long long result = 1;
    for (int i = 1; i <= e; i++) {
        // Compute (N + e - i) mod MOD carefully
        long long term = ((N - 1 + e - i + 1) % MOD + MOD) % MOD;
        result = (result * term) % MOD;
        result = (result * mod_inv(i, MOD)) % MOD;
    }
    return result;
}

// Factorize a number into prime factors
vector<pair<long long, int>> factorize(long long n) {
    vector<pair<long long, int>> factors;
    
    // Handle 2 separately
    if (n % 2 == 0) {
        int cnt = 0;
        while (n % 2 == 0) {
            n /= 2;
            cnt++;
        }
        factors.push_back({2, cnt});
    }
    
    // Check odd factors
    for (long long i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            int cnt = 0;
            while (n % i == 0) {
                n /= i;
                cnt++;
            }
            factors.push_back({i, cnt});
        }
    }
    
    // If n is prime
    if (n > 1) {
        factors.push_back({n, 1});
    }
    
    return factors;
}

// Get all divisors of B that are ≤ A
vector<long long> get_divisors(const vector<pair<long long, int>>& factors, long long A) {
    vector<long long> divisors = {1};
    
    for (auto& [p, exp] : factors) {
        int size = divisors.size();
        long long power = 1;
        
        for (int i = 0; i < exp; i++) {
            power *= p;
            for (int j = 0; j < size; j++) {
                long long new_div = divisors[j] * power;
                if (new_div <= A) {
                    divisors.push_back(new_div);
                }
            }
        }
    }
    
    return divisors;
}

// Compute f_N(n) for a number given its prime factorization
long long compute_fN(const vector<pair<long long, int>>& factors, long long N) {
    long long result = 1;
    for (auto& [p, exp] : factors) {
        result = (result * comb_large_N(exp, N)) % MOD;
    }
    return result;
}

// Compute f_N(n) for any number n
long long compute_fN(long long n, long long N, const vector<pair<long long, int>>& B_factors) {
    // Get prime factorization of n using B_factors as a guide
    // Since n divides B, we can get its factors from B_factors
    vector<pair<long long, int>> factors;
    long long temp = n;
    
    for (auto& [p, exp_B] : B_factors) {
        int exp_n = 0;
        while (temp % p == 0) {
            temp /= p;
            exp_n++;
        }
        if (exp_n > 0) {
            factors.push_back({p, exp_n});
        }
    }
    
    return compute_fN(factors, N);
}

void solve() {
    ifstream fin("final_product_chapter_2_input.txt");
    ofstream fout("output.txt");
    
    precompute_factorials(MAX_EXP);
    
    int T;
    fin >> T;
    
    for (int t = 1; t <= T; t++) {
        long long N, A, B;
        fin >> N >> A >> B;
        
        // Special case: if B == 1, then P must be 1
        if (B == 1) {
            if (A >= 1) {
                // f_N(1) = 1 (only sequence of all 1s)
                fout << "Case #" << t << ": " << 1 << endl;
            } else {
                fout << "Case #" << t << ": " << 0 << endl;
            }
            continue;
        }
        
        // Factorize B
        vector<pair<long long, int>> B_factors = factorize(B);
        
        // Get all divisors of B that are ≤ A
        vector<long long> divisors = get_divisors(B_factors, A);
        
        long long answer = 0;
        
        for (long long P : divisors) {
            if (B % P != 0) continue;
            
            long long Q = B / P;
            
            // Compute f_N(P) and f_N(Q)
            long long f1 = compute_fN(P, N, B_factors);
            long long f2 = compute_fN(Q, N, B_factors);
            
            answer = (answer + f1 * f2 % MOD) % MOD;
        }
        
        fout << "Case #" << t << ": " << answer << endl;
    }
    
    fin.close();
    fout.close();
}

int main() {
    solve();
    return 0;
}
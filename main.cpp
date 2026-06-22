#include "Pmergeme.hpp"

int stoi(const std::string& num){
    long long res = 0;
    int sign = 1;
    int i = 0;
    if (num.empty()){
        throw std::invalid_argument("stoi: empty string");
    }
    
    while (i < static_cast<long long>(num.size()) && std::isspace(num[i])){
        ++i;
    }

    if (i < static_cast<long long>(num.size()) && (num[i] == '-' || num[i] == '+')){
        if (num[i] == '-') {
            sign = -1;
        }
        ++i;
    }

    while (i < static_cast<int>(num.length())){
        if (std::isdigit(num[i])){
            int digit = num[i] - '0';
            if (res > (std::numeric_limits<int>::max() - digit) / 10) {
                throw std::out_of_range("stoi: out of range");
            }
            res = res * 10 + digit;
        }else {
            throw std::invalid_argument("stoi: invalid argument");
        }
        ++i;
    }
    res *= sign;
    if (res > std::numeric_limits<int>::max() || res < std::numeric_limits<int>::min())
        throw std::out_of_range("stoi: out of range");
    return static_cast<int>(res);
}

bool fill(std::vector<int> & vec ,char const **av, int ac ){
    vec.clear();
    for (int i = 1; i <ac ;i++)
    {
        try{
            vec.push_back(stoi(std::string(av[i])));
        }catch (std::exception &e){
            std::cout << e.what() << std::endl;
            return false;
        }
    }
    return true;
}

void print_resault(clock_t s, clock_t e, const char *type){
    double elapsed_ms = 1000.0 * (e - s) / CLOCKS_PER_SEC;
    std::cout << "Time took for " << type <<  ": " << elapsed_ms << " ms" << std::endl;
}

bool compare(std::vector<int> vec1, std::vector<int> vec2){
    if (vec1.size()!= vec2.size()) return false;
    size_t sz = vec1.size();
    for (size_t i = 0; i < sz; i++)
    {
        if (vec1[i] != vec2[i]) return false;
    }
    return true;
}

int main(int argc, char const *argv[])
{
    if (argc <= 2)
        return 1;
    std::vector<int> vec(argc-1);
    if (!fill(vec, argv, argc)) return 1;

    std::cout << "Before: ";
    print(vec);

    clock_t s_v = std::clock();
    std::vector<int> v = *vector_func(argc, vec);
    clock_t e_v = std::clock();
    
    clock_t s_d = std::clock();
    std::deque<int> d = *deque_func(argc, vec);
    clock_t e_d = std::clock();

    
    std::cout << "After: ";
    print(d);

    print_resault(s_v, e_v, "vector");
    print_resault(s_d, e_d, "deque");

}

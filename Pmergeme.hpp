#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <deque>
#include <limits>
#include <algorithm>
#include <ctime>


template<typename Container, typename F>
void print(const Container& src, F f){
    typename Container::const_iterator it = src.begin();
    while (it != src.end())
    {
        f(*it);
        ++it;
    }
    std::cout << std::endl;
}

template<typename Container>
void print(const Container& src){
    typename Container::const_iterator it = src.begin();
    while (it != src.end())
    {
        std::cout << *it << " ";
        ++it;
    }
    std::cout << std::endl;
}

struct printPair
{
    inline void operator()(const std::pair<int,int>& p) const {
        std::cout << "[" << p.first << ", " << p.second << "] ";
    }
};
struct printVector
{
    inline void operator()(const std::vector<int>& p) const {
        std::cout << "[" << p[0] << "] ";
    }
};

int stoi(const std::string& num);
std::vector<int> *vector_func(int argc,const std::vector<int>& vec);
std::deque<int> *deque_func(int argc, const std::vector<int>& vec);

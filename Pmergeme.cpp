#include "Pmergeme.hpp"

template<typename T>
void fill(const std::vector<int>& src, T& pairs){
    size_t sz = src.size();
    if (src.size() % 2 != 0){
        sz = src.size() -1;
    }
    pairs.clear();
    for (size_t i = 0; i < sz; i+=2)
    {
        std::pair<int, int> tmp(std::max(src[i], src[i+1]),std::min(src[i], src[i+1]) );
        pairs.push_back(tmp);
    }
}

template<typename T>
void sort(T& begin, T& end){
    if (begin == end)
        return ;
    int dist = std::distance(begin, end);
    if (dist <= 1)
        return;
    if (dist > 2){
        sort(begin, begin + (dist /2 ));
        sort(begin + (dist /2 ),end );
    }
    if (dist == 2){
        if (begin->first > (begin+1)->first){
            T tmp = begin;
            begin = begin + 1;
            begin + 1 = tmp;
        }
    }
}

template<typename T, typename TT>
void Main_Pending_chain(const TT *pairs, T *main, T *pending){
    main->clear();
    pending->clear();
    if (pairs->empty())
        return;
    main->push_back((*pairs)[0].second); // b1
    for (size_t i = 0; i < pairs->size(); ++i) {
        main->push_back((*pairs)[i].first); // a1..an
    }
    for (size_t i = 1; i < pairs->size(); ++i) {
        pending->push_back((*pairs)[i].second); // b2..bn
    }
}

inline std::vector<int> jacob(int n){
    std::vector<int> j(n);
    j.clear();
    j.push_back(0), j.push_back(1);
    while (j.back() < n)
    {
        int sz = j.size();
        int next = j[sz-1] + 2 * j[sz-2];
        j.push_back(next);
    }
    std::vector<int> order;
    for (size_t k = 2; k < j.size(); ++k) {
        int a = j[k-1] + 1;          // start of block (1-based)
        int b = std::min(static_cast<int>(j[k]), n);   // end clipped to n
        if (a > b) continue;
        for (int idx = b; idx >= a; --idx) order.push_back(idx);
        if (a > n) break;
    }

    return order;
}

template<typename T,typename TT>
void insert_pending_with_order(
    T *mainChain,
    const T *pending, // b2..bn
    const TT *pairs, // sorted by a_i
    const std::vector<int>& order1Based // Jacob order: p values (2..n)
) {
    for (size_t t = 0; t < order1Based.size(); ++t) {
        int p = order1Based[t];
        if (p < 2 || p > (int)pairs->size())
            continue;

        size_t pendingIndex = (size_t)(p - 2); // b_p in pending
        if (pendingIndex >= pending->size())
            continue;

        int value = (*pending)[pendingIndex];
        int boundA = (*pairs)[p - 1].first; // a_p

        typename T::iterator boundIt =
            std::find(mainChain->begin(), mainChain->end(), boundA);
        if (boundIt == mainChain->end())
            continue; // safety

        typename T::iterator insPos = std::lower_bound(mainChain->begin(), boundIt + 1, value);

        mainChain->insert(insPos, value);
    }
}

template <typename T>
bool is_sorted(const T& v) {
    for (size_t i = 1; i < v.size(); ++i) {
        if (v[i-1] > v[i])
            return false;
    }
    return true;
}

std::vector<int> *vector_func(int argc,const std::vector<int>& vec ){
    std::vector<std::pair<int, int> > *pairs = new std::vector<std::pair<int, int> >((argc - 1) / 2);
    fill(vec, *pairs);
    int left = -1;
    if (vec.size()%2 != 0){
        left = vec[vec.size()-1];
    }
    sort(pairs->begin(), pairs->end());
    std::vector<int>* main = new std::vector<int>(pairs->size() + 1);
    std::vector<int>* pending = new std::vector<int>(pairs->size() - 1);
    Main_Pending_chain(pairs, main, pending);

    if (left >= 0){
        typename std::vector<int>::iterator pos = std::lower_bound(main->begin(), main->end(), left);
        main->insert(pos, left);
    }

    insert_pending_with_order(main, pending, pairs, jacob(pairs->size()));
    return main;
}

std::deque<int> *deque_func(int argc, const std::vector<int>& vec){
    std::deque<std::pair<int, int> > *pairs = new std::deque<std::pair<int, int> >((argc - 1) / 2);
    fill(vec, *pairs);
    int left = -1;
    if (vec.size()%2 != 0){
        left = vec[vec.size()-1];
    }
    sort(pairs->begin(), pairs->end());
    std::deque<int>* main = new std::deque<int>(pairs->size() + 1);
    std::deque<int>* pending = new std::deque<int>(pairs->size() - 1);
    Main_Pending_chain(pairs, main, pending);
    if (left >= 0){
        typename std::deque<int>::iterator pos = std::lower_bound(main->begin(), main->end(), left);
        main->insert(pos, left);
    }
    insert_pending_with_order(main, pending, pairs, jacob(pairs->size()));
    return main;
}
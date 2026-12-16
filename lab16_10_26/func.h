#ifndef FUNC_H
#define FUNC_H
#include <string>
#include <fstream>
#include <cstdint>
#include "func.h"


template <typename T, typename U>
struct pair{
    T first;
    U second;
};

void checkFile(std::ifstream& fin)
{
    if(!fin.good()) 
        throw "is not exist\n";
    if(!fin)
        throw "input file error\n";
    if (fin.peek() == EOF) 
        throw "file is empty\n";
}

void swap_min_max_word(std::string& str, std::ofstream& fout)
{
    std::string word;
    pair<size_t, size_t> min{0, 0};
    pair<size_t, size_t> max{0, 0};
    size_t max_len = 0;
    size_t min_len = str.length();
    size_t first = str.find_first_not_of(' ');
    size_t pos;
    size_t len_word;
    while(first != std::string::npos)
    {
        pos = str.find(' ', first);
        if(pos == std::string::npos) pos = str.length();
        len_word = pos - first;
        if(len_word < min_len){
            min_len = len_word;
            min = {first, pos - first};
        }
        if(len_word > max_len)
        {
            max_len = len_word;
            max = {first, pos - first};
        }
        first = str.find_first_not_of(' ', pos);
    }
    
    if(max.second == 0 || min.first == max.first) {
        fout << str << '\n';
        return;
    }
    if(max.first < min.first)
        std::swap(max, min);
    std::string max_word = str.substr(max.first, max.second);
    std::string min_word = str.substr(min.first, min.second);
    str.replace(max.first, max.second, min_word);
    str.replace(min.first, min.second, max_word);
    fout << str << '\n';
}

void replace_min_max_word(std::ifstream& fin, std::ofstream& fout)
{
    std::string str;
    while(std::getline(fin, str))
        swap_min_max_word(str, fout);
    fin.clear();
    fin.seekg(0);
    fout.seekp(0);
}
#endif
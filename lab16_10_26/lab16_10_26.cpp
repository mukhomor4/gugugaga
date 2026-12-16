#include <iostream>
#include <fstream>
#include <exception>
#include <string>
#include <cstdio>
#include <windows.h>
#include "func.h"

int main()
{
    try
    {
        setlocale(LC_ALL, "Russian");
        //SetConsoleOutputCP(CP_UTF8);
        //SetConsoleCP(CP_UTF8);
        std::ifstream fin("input.txt");
        checkFile(fin);
        std::ofstream fout("output.txt");
        replace_min_max_word(fin, fout);
        fin.close();
        fout.close();                      
        std::ifstream result("output.txt"); 
        std::string str;
        while (std::getline(result, str))
            std::cout << str << '\n';
        result.close();

        std::remove("input.txt");
        std::rename("output.txt", "input.txt");
    }
    catch (const char* message)
    {
        std::cout << message;
    }
    catch (std::bad_alloc& e)
    {
        std::cerr << e.what();
    }
    std::cin.get();
    return 0;
}
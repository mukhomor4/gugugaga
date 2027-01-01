#include <iostream>
#include <fstream>
#include <cmath>
#include <algorithm> 
#include "Equation.h"
#include "Lin_Equation.h"
#include "Quadrat_Equation.h"
#include <Windows.h>

enum class Type{
    Lin,
    Quad
};

template <typename T>
struct SizedArr{
    T* ptr = nullptr;
    size_t size = 0;
};

bool is_type(Type type, const Equation* eq) {
    if (!eq) return false; 
    switch (type) {
        case Type::Lin:
            return dynamic_cast<const Lin_Equation*>(eq) != nullptr;
        case Type::Quad:
            return dynamic_cast<const Quadrat_Equation*>(eq) != nullptr;
        default:
            return false;
    }
}

size_t calc_count_type(const Type& type, const SizedArr<Equation*>& arr){
    size_t res {0};
    for(size_t i = 0; i < arr.size; ++i){
        if(is_type(type, arr.ptr[i])){
            ++res;
        }
    }
    return res;
}

bool is_no_solution(const Equation* eq){
    std::string str;
    eq->solve(str);
    return (str == "Нигодяйское уравнение!");
}

bool is_value_y_in_x(const Equation* eq, double x, double y){
    return std::abs(eq->value_at_point(x) - y) < Equation::MAX_ACCURACY;
} 

bool is_b_more_the_k(const Equation* eq){
    const auto* lin = dynamic_cast<const Lin_Equation*>(eq);
    return lin != nullptr && (lin->get_b() > lin->get_k());
}

bool is_full_square(const Equation* eq){
    const Quadrat_Equation* quad = dynamic_cast<const Quadrat_Equation*>(eq);
    if (!quad) return false;
    double discriminant = quad->calc_discr();
    return std::abs(discriminant) < Equation::MAX_ACCURACY;
}


bool comp_lin_by_b_desc(const Equation* eq1, const Equation* eq2){
    const Lin_Equation* lin1 = dynamic_cast<const Lin_Equation*>(eq1);
    const Lin_Equation* lin2 = dynamic_cast<const Lin_Equation*>(eq2);
    if (!lin1 || !lin2) return false;
    return lin1->get_b() > lin2->get_b();
}


bool comp_quad_by_a_asc(const Equation* eq1, const Equation* eq2){
    const Quadrat_Equation* q1 = dynamic_cast<const Quadrat_Equation*>(eq1);
    const Quadrat_Equation* q2 = dynamic_cast<const Quadrat_Equation*>(eq2);
    if (!q1 || !q2) return false;
    return q1->get_a() < q2->get_a();
}

size_t find_count_for_cond(bool (*cond)(const Equation*), const SizedArr<Equation*>& arr){
    size_t count {0};
    for(size_t i = 0; i < arr.size; ++i){
        if(arr.ptr[i] && cond(arr.ptr[i])){
             ++count;
        }
    }
    return count;
}

size_t find_count_for_cond(
            bool (*cond)(const Equation*, double, double), 
            const SizedArr<Equation*>& arr, 
            double x = 0.0, double y = 0.0)
{
    size_t count {0};
    for(size_t i = 0; i < arr.size; ++i){
        if(arr.ptr[i] && cond(arr.ptr[i],x,y)){
             ++count;
        }
    }
    return count;
}

void find_for_condition(
            bool (*cond)(const Equation*, double, double), 
            const SizedArr<Equation*>& arr, 
            SizedArr<Equation*>& res, 
            double x = 0.0, double y = 0.0)
{
    size_t cur_idx = 0;
    for(size_t i = 0; i < arr.size; ++i){
        if(arr.ptr[i] && cond(arr.ptr[i], x, y)){
            res.ptr[cur_idx++] = arr.ptr[i];
        }
    }
}

void find_for_condition(bool (*cond)(const Equation*), const SizedArr<Equation*>& arr, SizedArr<Equation*>& res){
    size_t cur_idx = 0;
    for(size_t i = 0; i < arr.size; ++i){
        if(arr.ptr[i] && cond(arr.ptr[i])){
            res.ptr[cur_idx++] = arr.ptr[i];
        }
    }
}

void print_Equation(const SizedArr<Equation*>& arr, std::ostream& os){
    for(size_t i = 0 ;i < arr.size; ++i){
        arr.ptr[i]->print(os);
        os << '\n';
    }
}

void print_Equations_solve(const SizedArr<Equation*>& arr, std::ostream& os){
    for(size_t i = 0 ;i < arr.size; ++i){
        arr.ptr[i]->print(os);
        os << " решение(я): \n";
        arr.ptr[i]->solve(os);
        os << '\n';
    }
}

void clear_Equation_arr(SizedArr<Equation*>& arr){
    for(size_t i = 0; i < arr.size; ++i){
        if(arr.ptr[i]){
            delete arr.ptr[i];
        }
    }
    if(arr.ptr){
        delete[] arr.ptr;
    }
    arr.size = 0;
}

int main(){
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    std::ofstream fout("report.txt");
    const size_t size = 8;
    double x, y;
    SizedArr<Equation*> arr {new Equation*[size]{nullptr}, size};
    
    arr.ptr[0] = new Lin_Equation{3.0, 2.0};
    arr.ptr[1] = new Lin_Equation{0.0, 2.0};
    arr.ptr[2] = new Lin_Equation{3.0, 5.0};
    arr.ptr[3] = new Lin_Equation{1.0, 4.0};
    arr.ptr[4] = new Quadrat_Equation{1.0, 2.0, 3.0};
    arr.ptr[5] = new Quadrat_Equation{1.0, -7.0, 6.0};
    arr.ptr[6] = new Quadrat_Equation{4.0, 4.0, 1.0};
    arr.ptr[7] = new Quadrat_Equation{1.0, -4.0, 4.0};

    print_Equations_solve(arr, fout);
    std::cout << "все ништяки уже загружены в файл\n\n";

    const size_t count_lin = calc_count_type(Type::Lin, arr);
    const size_t count_quad = calc_count_type(Type::Quad, arr);
    std::cout << "1. Количество линейных уравнений: " << count_lin << '\n';
    std::cout << "   Количество квадратичных уравнений: " << count_quad << "\n\n";


    const size_t count_nigodyai = find_count_for_cond(is_no_solution, arr);
    SizedArr<Equation*> nigodyai {new Equation*[count_nigodyai], count_nigodyai};
    find_for_condition(is_no_solution, arr, nigodyai); 
    std::cout << "2. Все нигодяйские без решений:\n";
    print_Equation(nigodyai, std::cout);
    std::cout << '\n';


    std::cout << "3. Попрошу предъявить x, y, пожалуйста: ";
    std::cin >> x >> y;
    const size_t count_val = find_count_for_cond(is_value_y_in_x, arr, x, y);
    SizedArr<Equation*> val_y_in_x {new Equation*[count_val], count_val};
    find_for_condition(is_value_y_in_x, arr, val_y_in_x, x, y);
    std::cout << "Уравнения со значением " << y << " в точке " << x << ":\n";
    print_Equation(val_y_in_x, std::cout);
    std::cout << '\n';

    const size_t count_b_more_then_k = find_count_for_cond(is_b_more_the_k, arr);
    SizedArr<Equation*> b_more_k {new Equation*[count_b_more_then_k], count_b_more_then_k};
    find_for_condition(is_b_more_the_k, arr, b_more_k);
    
    
    std::sort(b_more_k.ptr, b_more_k.ptr + b_more_k.size, comp_lin_by_b_desc);
    std::cout << "4. Линейные уравнения с b > k (по убыванию b):\n";
    print_Equation(b_more_k, std::cout);
    std::cout << '\n';


    const size_t count_full_sq = find_count_for_cond(is_full_square, arr);
    SizedArr<Equation*> full_squares {new Equation*[count_full_sq], count_full_sq};
    find_for_condition(is_full_square, arr, full_squares);

    std::sort(full_squares.ptr, full_squares.ptr + full_squares.size, comp_quad_by_a_asc);
    std::cout << "5. Полные квадраты:\n";
    print_Equation(full_squares, std::cout);

    delete[] nigodyai.ptr;
    delete[] val_y_in_x.ptr;
    delete[] b_more_k.ptr;
    delete[] full_squares.ptr;
    clear_Equation_arr(arr);

    return 0;
}

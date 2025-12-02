// GAUSSmethod.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iomanip>
using namespace std;
template <typename T>
ostream& operator<< (ostream& stream, const vector<T> & vec)
{
    stream << "[";
    for (int i = 0; i < vec.size() - 1; i++)
    {
        stream << vec[i] << ", ";
    }
    stream << vec[vec.size() - 1] << "]";
    return stream;
}
template <typename T>
ostream& operator<< (ostream& stream, const vector<vector<T>>& vec)
{
    stream << "[";

    for (int i = 0; i < vec.size() - 1; ++i)
    {
        stream << vec[i] << ", ";
    }
    stream << vec[vec.size() - 1];
    stream << "]";
    return stream;
}
template <typename T>
vector<T> operator+ (const std::vector<T>& a, const std::vector<T>& b)
{
    vector<T> res;
    for (int i = 0; i < a.size(); ++i)
    {
        res.push_back(a[i] + b[i]);
    }
    return res;
}
template <typename T, typename A>
vector<T> operator* (const std::vector<T>& v, A scalar)
{
    vector<T> res;
    for (int i = 0; i < v.size(); ++i)
    {
        res.push_back(v[i] * scalar);
    }
    return res;
}
template <typename T>
vector<T> operator* (const std::vector<T>& a, const std::vector<T>& b)
{
    vector<T> res;
    for (int i = 0; i < a.size(); ++i)
    {
        res.push_back(a[i] * b[i]);
    }
    return res;
}
template <typename T>
T scal(const std::vector<T>& a, const std::vector<T>& b)
{
    T res = 0;
    for (int i = 0; i < a.size(); ++i)
    {
        res += (a[i] * b[i]);
    }
    return res;
}

template <typename T>
vector<T> operator* (const std::vector<vector<T>>& A, const std::vector<T>& b)
{
    vector<T> res;
    for (int i = 0; i < A.size(); ++i)
    {
        res.push_back(scal(A[i], b));
    }
    return res;
}


template <typename T>
vector<T> operator- (const std::vector<T>& v)
{
    vector<T> res;
    for (int i = 0; i < v.size(); ++i)
    {
        res.push_back(-v[i]);
    }
    return res;
}
template <typename T>
vector<T> operator- (const std::vector<T>& a, const std::vector<T>& b)
{
    return a + (-b);
}
void init_zd1(vector<vector<double>>& A, vector<double>& B)
{
    A = 
    {
        {5, 1, 1.4},
        {1, 4, 2.5},
        {1.4, 2.5, 4.5}
    };
    B = { 1.2, 2.2, 3.1 };
}
void init_zd2(vector<vector<double>>& A, vector<double>& B)
{
    A =
    {
        {3, 1, 1},
        {1, 3, 0},
        {1, 0, 1}
    };
    B = { 0.2, 2.2, 3.6 };
}
void init_zd3(vector<vector<double>>& A, vector<double>& B)
{
    A =
    {
        {4.9, 0.7, 1},
        {0.7, 5.1, 1},
        {1, 1, 6.1}
    };
    B = { -5.2, 2.2, 3.6 };
}
void init_zd4(vector<vector<double>>& A, vector<double>& B)
{
    A =
    {
        {4, 1, 1.9},
        {1, 4, 1.9},
        {1.9, 1.9, 6}
    };
    B = { 3.2, 5.2, 3.6 };
}
void init_zd5(vector<vector<double>>& A, vector<double>& B)
{
    A =
    {
        {2, 0.9, 1},
        {0.9, 2, 0.3},
        {1, 0.3, 2}
    };
    B = { -0.2, 1.2, 2.6 };
}
void init_zd6(vector<vector<double>>& A, vector<double>& B)
{
    A =
    {
        {5.1, 2, 1},
        {2, 6, 3},
        {1, 3, 5}
    };
    B = { 8.2, 5.1, 3.6 };
}

void init_zd7(vector<vector<double>>& A, vector<double>& B)
{
    A =
    {
        {1, 1, 0},
        {1, 2, 2},
        {0, 2, 5}
    };
    B = { 8.2, 5.1, 3.6 };
}

void init_zd8(vector<vector<double>>& A, vector<double>& B)
{
    A =
    {
        {2, 2, -2},
        {2, 5, -4},
        {-2, -4, 5}
    };
    B = { 10.2, -1.1, 3 };
}

void init_zd9(vector<vector<double>>& A, vector<double>& B)
{
    A =
    {
        {5, -2, -2},
        {-2, 6, 0},
        {-2, 0, 4}
    };
    B = { 1.2, 1.1, 0.9 };
}

void init_zd10(vector<vector<double>>& A, vector<double>& B)
{
    A =
    {
        {6, 0.6, 0.7},
        {0.6, 3, -0.3},
        {0.7, -0.3, 4}
    };
    B = { 5.1, 5.1, 2.9 };
}
vector<vector<double>> find_normal(vector<vector<double>>& A)//преобразование AX = b -> X = BX + g
{
    //1. сделать вид -AX + b = 0
    // -AX + b = X - X
    // -AX + b + X = X
    // X(1 - A) + b = X where 1 = [[1,1,1],[1,1,1],[1,1,1]] etc
    //2. добавить и отнять X получим X = BX + g
    vector<vector<double>> X(A.size(), vector<double>(A.size()));
    for (int i = 0; i < A.size(); ++i)
    {
        for (int j = 0; j < A.size(); ++j)
        {
            X[i][j] = A[i][j] - 1;
        }
    }
    return X;
}

vector<double> find_xk_plus_1(vector<vector<double>>& A, vector<double> b, vector<double>& xk)
{

    vector<double> Rk = b - (A * xk);//Rk = b - Akx
    double lk = scal(Rk, Rk) / scal((A * Rk), Rk);//lk = (Rk * Rk) / (ARk * Rk)
    vector<double> xk_plus_1 = xk + (Rk * lk);//xk+1 = xk + lk * Rk
    return xk_plus_1;

}

template <typename T>
T norm_L1(vector<T> A)
{
    T res = 0;
    for (int i = 0; i < A.size(); ++i)
    {
        res += abs(A[i]);
    }
    return res;
}
template <typename T>
T norm_L2(vector<T> A)
{
    T res = sqrt(scal(A, A));
    return res;
}
template <typename T>
T norm_L3(vector<T> A)
{
    T res = 0;
    for (int i = 0; i < A.size(); ++i)
    {
        res = max(res, abs(A[i]));
    }
    return res;
}
void print_answer(vector<vector<double>> &A, vector<double>& b, vector<double>&xk)
{
    for (int i = 0; i < A.size(); ++i)
    {
        for (int j = 0; j < xk.size(); ++j)
        {
            cout << xk[j] << " * " << left << setw(4) << A[i][j];
            if (j < xk.size() - 1)
                cout << " + ";
        }

        //cout << " = ";
        double sum_ = 0;
        for (int j = 0; j < xk.size(); ++j)
        {
            //cout << left << setw(10) << xk[j] * A[i][j];
            //if (j < xk.size() - 1)
            //    cout << " + ";
            sum_ += xk[j] * A[i][j];
        }
        cout << " = " << left << setw(10) << sum_ << " ~ " << left << setw(4) << b[i] << " = ";
        for (int j = 0; j < A.size(); ++j)
        {
            cout << "(" << left << setw(4) << A[i][j] << "* x" << j + 1 << ")";
            if (j < xk.size() - 1)
                cout << " + ";
        }
        cout << '\n';
    }
}
void make_iterations(vector<vector<double>>& A, vector<double>& b, vector<double>& xk, vector<double>& xk_plus_1, vector<vector<double>>& all_xk)
{
    double delta = 1;
    while (delta >= 0.01)
    {
        xk_plus_1 = find_xk_plus_1(A, b, xk);
        all_xk.push_back(xk_plus_1);
        delta = norm_L1(xk_plus_1 - xk) / norm_L1(xk);
        xk = xk_plus_1;
    }
}

typedef void (*InitFunction)(vector<vector<double>>&, vector<double>&);
void build_solution(InitFunction init_func)
{
    vector<vector<double>> all_xk;
    vector<double> xk_plus_1;
    vector<vector<double>> A;
    vector<double> b;
    init_func(A, b);
    //A = find_normal(A);
    vector<double> xk(A.size(), 0);
    all_xk.push_back(xk);
    make_iterations(A, b, xk, xk_plus_1, all_xk);
    print_answer(A, b, xk);
    cout << "all generated xk: \n" << all_xk;
}

int main()
{
    cout << "number 1: " << "\n";
    build_solution(init_zd1);
    cout << "\n\n" "number 2: " << "\n";
    build_solution(init_zd2);
    cout << "\n\n" "number 3: " << "\n";
    build_solution(init_zd3);
    cout << "\n\n" "number 4: " << "\n";
    build_solution(init_zd4);
    cout << "\n\n" "number 5: " << "\n";
    build_solution(init_zd5);
    cout << "\n\n" "number 6: " << "\n";
    build_solution(init_zd6);
    cout << "\n\n" "number 7: " << "\n";
    build_solution(init_zd7);
    cout << "\n\n" "number 8: " << "\n";
    build_solution(init_zd8);
    cout << "\n\n" "number 9: " << "\n";
    build_solution(init_zd9);
    cout << "\n\n" "number 10: " << "\n";
    build_solution(init_zd10);
    
    

    
 

    
}

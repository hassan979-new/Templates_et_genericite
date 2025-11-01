#include <iostream>
#include <initializer_list>
#include <stdexcept>
using namespace std;

template <typename T, size_t N, size_t M>
class Matrice
{
private:
    T data[N][M];

public:
    Matrice()
    {
        for (size_t i = 0; i < N; ++i)
            for (size_t j = 0; j < M; ++j)
                data[i][j] = T();
    }

    Matrice(initializer_list<initializer_list<T>> liste)
    {
        size_t i = 0;
        for (auto &ligne : liste)
        {
            size_t j = 0;
            for (auto &val : ligne)
            {
                if (i < N && j < M)
                    data[i][j] = val;
                ++j;
            }
            ++i;
        }
    }

    Matrice<T, N, M> operator+(const Matrice<T, N, M> &autre) const
    {
        Matrice<T, N, M> resultat;
        for (size_t i = 0; i < N; ++i)
            for (size_t j = 0; j < M; ++j)
                resultat.data[i][j] = data[i][j] + autre.data[i][j];
        return resultat;
    }

    Matrice<T, N, M> operator-(const Matrice<T, N, M> &autre) const
    {
        Matrice<T, N, M> resultat;
        for (size_t i = 0; i < N; ++i)
            for (size_t j = 0; j < M; ++j)
                resultat.data[i][j] = data[i][j] - autre.data[i][j];
        return resultat;
    }

    template <size_t P>
    Matrice<T, N, P> operator*(const Matrice<T, M, P> &autre) const
    {
        Matrice<T, N, P> resultat;
        for (size_t i = 0; i < N; ++i)
            for (size_t j = 0; j < P; ++j)
            {
                resultat(i, j) = T();
                for (size_t k = 0; k < M; ++k)
                    resultat(i, j) += data[i][k] * autre(k, j);
            }
        return resultat;
    }

    T &operator()(size_t i, size_t j)
    {
        if (i >= N || j >= M)
            throw out_of_range("Index hors limites");
        return data[i][j];
    }

    const T &operator()(size_t i, size_t j) const
    {
        if (i >= N || j >= M)
            throw out_of_range("Index hors limites");
        return data[i][j];
    }

    friend ostream &operator<<(ostream &os, const Matrice<T, N, M> &mat)
    {
        for (size_t i = 0; i < N; ++i)
        {
            for (size_t j = 0; j < M; ++j)
                os << mat.data[i][j] << "\t";
            os << "\n";
        }
        return os;
    }
};

int main()
{
    Matrice<int, 2, 2> A{{1, 2}, {3, 4}};
    Matrice<int, 2, 2> B{{5, 6}, {7, 8}};

    cout << "Matrice A :\n"
         << A;
    cout << "Matrice B :\n"
         << B;

    auto C = A + B;
    cout << "A + B = \n"
         << C;

    auto D = A - B;
    cout << "A - B = \n"
         << D;

    Matrice<int, 2, 3> X{{1, 2, 3}, {4, 5, 6}};
    Matrice<int, 3, 2> Y{{7, 8}, {9, 10}, {11, 12}};

    auto Z = X * Y;
    cout << "X * Y = \n"
         << Z;

    Matrice<double, 2, 2> M1{{1.5, 2.5}, {3.5, 4.5}};
    Matrice<double, 2, 2> M2{{0.5, 1.0}, {1.5, 2.0}};
    cout << "M1 + M2 = \n"
         << (M1 + M2);

    return 0;
}

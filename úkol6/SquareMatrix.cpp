

#include <iostream>
#include <array>
#include <utility>
#include <iomanip>
#include <random>

template<typename T, std::size_t N>
class SquareMatrix {
private:
    std::array<std::array<T, N>, N> data;
public:
    SquareMatrix(bool prefill = false) {
        if (prefill) {
            std::mt19937 gen(std::random_device{}());


            auto gen_val = [&]() -> T {
                if constexpr (std::is_integral_v<T>) {
                    std::uniform_int_distribution<T> dis(1, 9);
                    return dis(gen);
                } else {
                    std::uniform_real_distribution<T> dis(1.0, 9.0);
                    return dis(gen);
                }
            };

            for (auto& row : data)
                for (auto& val : row)
                    val = gen_val();




        }

        else {
            for (auto& row : data)
                std::fill(row.begin(), row.end(), T{});
        }
    }


    SquareMatrix(SquareMatrix&& other) noexcept{
        data = std::move(other.data);
    }

    SquareMatrix& operator=(SquareMatrix&& other) noexcept {
        if (this != &other) {
            data = std::move(other.data);
        }
        return *this;
    }

    SquareMatrix(const SquareMatrix& other) = default;

    T& operator()(std::size_t row, std::size_t col) {
        return data[row][col];
    }

    SquareMatrix operator*(const SquareMatrix& other) const {
        SquareMatrix result;

        for (std::size_t i = 0; i < N; i++) {
            for (std::size_t j = 0; j < N; j++) {
                T sum = T{};
                for (std::size_t k = 0; k < N; k++) {
                    sum += data[i][k] * other.data[k][j];
                }
                result.data[i][j] = sum;
            }
        }

        return result;
    }

    void Print() const {
        for (const auto& row : data) {
            for (const auto& val : row) {
                std::cout << std::setw(8) << val << " ";
            }
            std::cout << "\n";
        }
        std::cout << std::endl;
    }



};


int main() {
    SquareMatrix<int, 2> a(true);
    SquareMatrix<int, 2> b(true);

    std::cout << "Matice A:\n";
    a.Print();

    std::cout << "Matice B:\n";
    b.Print();

    auto c = a * b;

    std::cout << "A * B = \n";
    c.Print();


    SquareMatrix<int, 2> movedMat(std::move(a));
    std::cout << "Moved matice:\n";
    movedMat.Print();
}

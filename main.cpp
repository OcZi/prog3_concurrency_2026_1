
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <mutex>
#include <ostream>
#include <random>
#include <thread>
#include <vector>
/*
std::mutex mut;

void sum(int& total, int sum) {
    total += sum;
}

void sum_safe(int& total, int sum) {
    mut.lock();
    total += sum;
    mut.unlock();
}

void race_condition() {
    int total{22};
    std::thread t1(sum_safe, std::ref(total), 10);
    std::thread t2(sum_safe, std::ref(total), 12);
    t1.join();
    t2.join();

    if (total != 44) {
        std::cout << "desync: 44 != " << total << std::endl;
    }
}

void test_race_condition() {
    for (int i = 0; i < 10; ++i) {
        race_condition();
    }
}

void sum_mat(std::vector<std::vector<double>>& A, 
             std::vector<std::vector<double>>& B,
             std::vector<std::vector<double>>& C,
             int m, int n,
             int begin, int end) {
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) { 
            C[i][j] = A[i][j] + B[i][j];
        }
    }
}

int main() {
    int m = 10, n = 5;
    // A: m x n
    std::vector<std::vector<double>> A(m, std::vector<double>(n, 0));
    std::vector<std::vector<double>> B(m, std::vector<double>(n, 0));
    std::vector<std::vector<double>> C(m, std::vector<double>(n, 0));

    // filling
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> uniform(0, 1);

    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            A[i][j] = uniform(gen);
            B[i][j] = uniform(gen);
        }
    }


    // thread initialization
    int n_thr = 2;
    std::vector<std::thread> threads;
    threads.reserve(n_thr);
    
    // Asignamos un bloque de filas por thread
    int bloque = m / n_thr;

    // Inicializamos threads
    for (int i = 0; i < n_thr; ++i) {
        int begin = i * bloque;
        int end = (i == n_thr - 1) ? m : begin + bloque;

        threads.emplace_back(
            sum_mat,
            std::ref(A),
            std::ref(B),
            std::ref(C),
            begin,
            end
        );
    }

    for (auto&t : threads) {
        t.join();
    }


    // imprimir

    return 0;
}
*/


int random_range(int min, int max) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> uniform(min, max);
    return uniform(gen);
}

void sensor(std::string name, int min, int max) {
    while (true) {
        auto data = random_range(min, max);
        std::cout << "[" << name << "] Estado actual: " << data << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(2));
    }
}

int main_1() {
    std::thread temp(sensor, "Temperatura", 15, 35);
    std::thread hum(sensor, "Humedad", 30, 90);
    std::thread calidad(sensor, "Calidad de Aire", 0, 200);

    temp.detach();
    hum.detach();
    calidad.detach();

    while (true) {
        std::cout << "Heartbeat!" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(3));
    }

    return 0;
}

void sum_matrix(
    std::vector<std::vector<double>>& A,
    std::vector<std::vector<double>>& B,
    std::vector<std::vector<double>>& C,
    int m, int n,
    int begin, int end
) {
    for (int i = begin; i < end; ++i) {
        for (int j = 0; j < n; ++j) {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
}

int main() {
    int m = 10, n = 2;
    std::vector<std::vector<double>> A(m, std::vector<double>(n, 0));
    std::vector<std::vector<double>> B(m, std::vector<double>(n, 0));
    std::vector<std::vector<double>> C(m, std::vector<double>(n, 0));

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> uniform(0, 1);

    // Matriz inicializada
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            A[i][j] = uniform(gen);
            B[i][j] = uniform(gen);
        }
    }


    // Thread inicialización
    int n_thr = 2;

    std::vector<std::thread> vec_thr;
    vec_thr.reserve(n_thr);

    int bloque = m / n_thr;
    int res = m % n_thr;

    for (int i = 0; i < n_thr; ++i) {
        int begin = i * bloque;
        int end;
        if (i == n_thr - 1) {
            end = m;
        } else {
            end = begin + bloque;
        }

        vec_thr.emplace_back(
            std::ref(A),
            std::ref(B),
            std::ref(C),
            m, n,
            begin, end
        );
    }

    for (auto& t : vec_thr) {
        t.join();
    }


    return 0;
}
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

// ============ DATAFRAME SIMPLES ============

struct Series {
    std::string name;
    std::vector<double> data;
    
    size_t size() const { return data.size(); }
    double& operator[](size_t i) { return data[i]; }
    const double& operator[](size_t i) const { return data[i]; }
};

struct DataFrame {
    std::vector<std::string> columns;
    std::vector<Series> data;
    
    Series& operator[](const std::string& name) {
        for (auto& s : data) {
            if (s.name == name) return s;
        }
        throw std::runtime_error("Coluna não encontrada: " + name);
    }
    
    void read_csv(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Não abriu: " + filename);
        }
        
        std::string line;
        // Ler header
        if (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string col;
            while (std::getline(ss, col, ',')) {
                columns.push_back(col);
                data.push_back({col, {}});
            }
        }
        
        // Ler dados
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string val;
            size_t i = 0;
            while (std::getline(ss, val, ',') && i < data.size()) {
                try {
                    data[i].data.push_back(std::stod(val));
                } catch (...) {
                    data[i].data.push_back(0.0);
                }
                i++;
            }
        }
    }
    
    void print(size_t n = 5) const {
        // Header
        for (const auto& col : columns) {
            std::cout << std::setw(12) << col;
        }
        std::cout << "\n";
        
        // Dados
        size_t rows = data.empty() ? 0 : data[0].size();
        n = std::min(n, rows);
        for (size_t i = 0; i < n; ++i) {
            for (const auto& col : data) {
                std::cout << std::setw(12) << std::fixed << std::setprecision(1) << col[i];
            }
            std::cout << "\n";
        }
        std::cout << "(" << rows << " linhas total)\n";
    }
    
    size_t n_rows() const {
        return data.empty() ? 0 : data[0].size();
    }
    
    size_t n_cols() const {
        return columns.size();
    }
};

// ============ ESTATISTICAS ============

double mean(const std::vector<double>& x) {
    double sum = 0;
    for (double v : x) sum += v;
    return x.empty() ? 0 : sum / x.size();
}

double max_val(const std::vector<double>& x) {
    return x.empty() ? 0 : *std::max_element(x.begin(), x.end());
}

double min_val(const std::vector<double>& x) {
    return x.empty() ? 0 : *std::min_element(x.begin(), x.end());
}

// ============ MAIN ============

int main() {
    std::cout << "=== DATAFRAME C++ ===\n\n";
    
    // Criar CSV de teste
    {
        std::ofstream f("dados.csv");
        f << "id,idade,salario,nota\n";
        f << "1,25,3500,8.5\n";
        f << "2,30,4500,7.0\n";
        f << "3,35,5500,9.0\n";
        f << "4,40,7000,8.0\n";
        f << "5,28,4000,7.5\n";
        f << "6,33,5200,8.8\n";
        f << "7,45,9000,9.5\n";
        f << "8,38,6500,7.2\n";
    }
    
    // Ler e mostrar
    DataFrame df;
    df.read_csv("dados.csv");
    
    std::cout << "DIMENSOES: " << df.n_rows() << " linhas x " << df.n_cols() << " colunas\n\n";
    
    std::cout << "DADOS:\n";
    df.print(8);
    
    std::cout << "\nESTATISTICAS:\n";
    std::cout << "  Idade - Media: " << mean(df["idade"].data) 
              << " Min: " << min_val(df["idade"].data)
              << " Max: " << max_val(df["idade"].data) << "\n";
    std::cout << "  Salario - Media: " << mean(df["salario"].data)
              << " Min: " << min_val(df["salario"].data)
              << " Max: " << max_val(df["salario"].data) << "\n";
    std::cout << "  Nota - Media: " << mean(df["nota"].data)
              << " Min: " << min_val(df["nota"].data)
              << " Max: " << max_val(df["nota"].data) << "\n";
    
    // Limpar
    std::remove("dados.csv");
    
    return 0;
}

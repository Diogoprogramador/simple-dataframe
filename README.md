# DataFrame C++

DataFrame simples em C++ puro, sem dependências.

## Arquivos

- `main.cpp` - Código fonte completo
- `dados.csv` - Exemplo de dados
- `CMakeLists.txt` - Configuração de build

## Compilar

```bash
mkdir build && cd build
cmake ..
make
```

## Rodar

```bash
./ver_dados
```

## Uso

```cpp
DataFrame df;
df.read_csv("dados.csv");   // Ler CSV
df.print(5);                // Mostrar 5 linhas
df["idade"].data;           // Acessar coluna (vector<double>)
```

## Funções de estatística

- `mean(v)` - média
- `min_val(v)` - mínimo  
- `max_val(v)` - máximo

## Exemplo de saída

```
=== DATAFRAME C++ ===

DIMENSOES: 8 linhas x 4 colunas

DADOS:
          id      idade    salario       nota
         1.0       25.0     3500.0        8.5
         2.0       30.0     4500.0        7.0
         ...

ESTATISTICAS:
  Idade - Media: 34.25
  Salario - Media: 5650
```

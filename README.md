# Parallel Matrix Computation & Benchmarking in C++

A High-Performance Computing (HPC) project comparing sequential vs. parallelized matrix operations in **C++** to evaluate multi-threading speedup and efficiency.

---

## 📌 Overview

Matrix multiplication and transformations are fundamental operations in Computer Vision, Machine Learning, and Scientific Computing. This project implements and benchmarks high-performance C++ matrix algorithms, measuring speedup ratios and CPU utilization across sequential and parallel implementations.

---

## 🛠️ Key Features

- **Sequential & Parallel Implementations**: Implemented using C++ multi-threading / OpenMP primitives.
- **Performance Benchmarking**: Measures wall-clock execution time, speedup factors ($S = T_1 / T_p$), and parallel efficiency.
- **Scalability Analysis**: Evaluates matrix scaling across various matrix dimensions ($N \times N$) and thread counts.

---

## 📁 Repository Structure

```
.
├── ParallelMatrixProject.cpp                    # Parallel implementation & benchmarking suite
├── Project.cpp                                  # Sequential baseline implementation
├── Project Report.docx                          # Detailed performance analysis report
└── Parallel_Assignment_With_Sequential_Code.docx# Comparative technical analysis
```

---

## 🚀 Building & Running

### Prerequisites
- C++17 compliant compiler (`g++` or `clang++`)
- OpenMP support (optional, if compiled with `-fopenmp`)

### Compilation & Execution

```bash
# Clone repository
git clone git@github.com:Zevagoth/parallel-matrix-computing.git
cd parallel-matrix-computing

# Compile Sequential Version
g++ -O3 Project.cpp -o sequential_matrix

# Compile Parallel Version
g++ -O3 -fopenmp ParallelMatrixProject.cpp -o parallel_matrix

# Run Benchmarks
./sequential_matrix
./parallel_matrix
```

---

## 👤 Author

**Hisham Jawarneh**  
- Bachelor of Science in Data Science & Artificial Intelligence, Hashemite University  
- GitHub: [@Zevagoth](https://github.com/Zevagoth)  
- LinkedIn: [Hisham Jawarneh](https://www.linkedin.com/in/hisham-jawarneh-983670364/)

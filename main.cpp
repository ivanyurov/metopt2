#include <cstring>
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

#include "lib.hpp"
#include "linear/solvers/SimplexSolver.hpp"
#include "transport/TransportProblem.hpp"
#include "transport/TransportSolver.hpp"

void setup_console_encoding() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

void print_usage(const char* program_name) {
    std::cout << "Usage: " << program_name << " [options] [filename]" << std::endl;
    std::cout << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  -v, --verbose      Enable verbose output (show cycles, potentials)" << std::endl;
    std::cout << "  -h, --help        Show this help message" << std::endl;
    std::cout << std::endl;
    std::cout << "If no filename is provided, reads from console." << std::endl;
}

int main(int argc, char* argv[]) {
    setup_console_encoding();

    bool verbose = false;
    std::string filename;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--verbose") == 0) {
            verbose = true;
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        } else if (argv[i][0] != '-') {
            filename = argv[i];
        }
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "========================================" << std::endl;
    std::cout << "   Transport Problem Solver (Lab 2)" << std::endl;
    std::cout << "========================================" << std::endl;

    TransportProblem problem;

    if (!filename.empty()) {
        std::cout << "\nReading transport problem from file: " << filename << std::endl;
        problem = TransportProblem::readFromFile(filename);
        problem.print("Input Transport Problem");
    } else {
        std::cout << "\nNo input file specified. Reading from console..." << std::endl;
        problem = TransportProblem::readFromConsole();
    }
    std::cout << "Balanced: " << (problem.isBalanced() ? "Yes" : "No") << std::endl;

    // solve_transport_with_modi(problem, true, verbose);
    // solve_transport_with_simplex(problem, true, verbose);

    solve_transport_problem(problem, true, verbose);

    std::cout << "\n========================================" << std::endl;
    std::cout << "Done!" << std::endl;
    std::cout << "========================================" << std::endl;

    return 0;
}

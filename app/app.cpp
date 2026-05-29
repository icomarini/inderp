
#include "test.hpp"
#include "test_btwxt.hpp"

#include <stdexcept>
#include <iostream>

#include <vector>
#include <span>

int main()
{
    try
    {
        inderp::test_linear_1D();
        inderp::test_linear_2D();
        inderp::test_linear_3D();
        inderp::test_cubic_2D();

        Btwxt::test_against_btwxt_1D<inderp::Linear>();
        std::cout << "Test Linear 1D against Btwxt passed" << std::endl;
        Btwxt::test_against_btwxt_1D<inderp::Cubic>();
        std::cout << "Test Cubic 1D against Btwxt passed" << std::endl;

        Btwxt::test_against_btwxt_2D<inderp::Linear>();
        std::cout << "Test Linear 2D against Btwxt passed" << std::endl;
        Btwxt::test_against_btwxt_2D<inderp::Cubic>();
        std::cout << "Test Cubic 2D against Btwxt passed" << std::endl;

        Btwxt::test_against_btwxt_3D<inderp::Linear>();
        std::cout << "Test Linear 3D against Btwxt passed" << std::endl;
        Btwxt::test_against_btwxt_3D<inderp::Cubic>();
        std::cout << "Test Cubic 3D against Btwxt passed" << std::endl;

        benchmark_btwxt_linear_4d {};
        std::cout << "Benchmark against Btwxt 4D passed" << std::endl;

        test_btwxt_linear_3d {};
        std::cout << "Linear 3D passed" << std::endl;

        // inderp::test_print_images();

        inderp::test_static();
    }
    catch (const std::exception& e)
    {
        std::cout << "[ERROR] " << e.what() << std::endl;
    }
    catch (...)
    {
        std::cout << "[ERROR] Unknown exception" << std::endl;
    }
}

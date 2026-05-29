#ifndef _TEST_HPP_INCLUDED_
#define _TEST_HPP_INCLUDED_

#include "inderp/TensorGrid.hpp"

#include "inderp/Axis.hpp"
#include "inderp/UniformAxis.hpp"

#include "inderp/interpolator/Interpolator.hpp"
#include "inderp/interpolator/NearestNeighbour.hpp"
#include "inderp/interpolator/Linear.hpp"
#include "inderp/interpolator/Cubic.hpp"

#include "inderp/Policy.hpp"
#include "inderp/interpolate.hpp"

#include "inderp/bmp.hpp"

#include <iostream>
#include <array>
#include <vector>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <numeric>

namespace inderp
{
void test_linear_1D()
{
    const UniformAxis   interpolantAxis(0.0, 0.1, 10);
    const TensorGrid    interpolantGrid(interpolantAxis);
    std::vector<double> interpolantValues(interpolantGrid.globalSize());
    std::iota(interpolantValues.begin(), interpolantValues.end(), 0.0);

    const UniformAxis   interpolatedAxis(0.05, 0.1, 9);
    const TensorGrid    interpolatedGrid(interpolatedAxis);
    std::vector<double> interpolatedValues(interpolatedGrid.globalSize());

    constexpr std::tuple<Policy<Linear>> policy;
    interpolate(interpolantGrid, interpolantValues.data(), interpolatedGrid, policy, interpolatedValues.data());

    for (int i = 0; i < interpolatedValues.size(); ++i)
    {
        if (!equal(10 * interpolatedAxis.at(i), interpolatedValues.at(i)))
        {
            throw std::runtime_error("Test Linear 1D failed");
        }
    }
}

void test_linear_2D()
{
    const UniformAxis   interpolantAxisX(0.0, 0.1, 5);
    const UniformAxis   interpolantAxisY(0.0, 0.1, 5);
    const TensorGrid    interpolantGrid(interpolantAxisX, interpolantAxisY);
    std::vector<double> interpolantValues(interpolantGrid.globalSize());
    for (int i = 0; i < interpolantGrid.globalSize(); ++i)
    {
        const auto [coordinateX, coordinateY] = interpolantGrid.at(i);
        interpolantValues.at(i)               = coordinateX + coordinateY;
    }

    const UniformAxis   interpolatedAxisX(0.05, 0.1, 4);
    const UniformAxis   interpolatedAxisY(0.05, 0.1, 4);
    const TensorGrid    interpolatedGrid(interpolatedAxisX, interpolatedAxisY);
    std::vector<double> interpolatedValues(interpolatedGrid.globalSize());

    constexpr std::tuple<Policy<Linear>, Policy<Linear>> policies;
    interpolate(interpolantGrid, interpolantValues.data(), interpolatedGrid, policies, interpolatedValues.data());

    for (int i = 0; i < interpolatedValues.size(); ++i)
    {
        const auto [coordinateX, coordinateY] = interpolatedGrid.at(i);
        if (!equal(interpolatedValues.at(i), coordinateX + coordinateY))
        {
            throw std::runtime_error("Test Linear 2D failed");
        }
    }
}

void test_linear_3D()
{
    const UniformAxis   interpolantAxisX(0.0, 0.1, 5);
    const UniformAxis   interpolantAxisY(0.0, 0.1, 5);
    const UniformAxis   interpolantAxisZ(0.0, 0.1, 5);
    const TensorGrid    interpolantGrid(interpolantAxisX, interpolantAxisY, interpolantAxisZ);
    std::vector<double> interpolantValues(interpolantGrid.globalSize());
    for (int i = 0; i < interpolantGrid.globalSize(); ++i)
    {
        const auto [coordinateX, coordinateY, coordinateZ] = interpolantGrid.at(i);
        interpolantValues.at(i)                            = coordinateX + coordinateY + coordinateZ;
    }

    const UniformAxis   interpolatedAxisX(0.05, 0.1, 4);
    const UniformAxis   interpolatedAxisY(0.05, 0.1, 4);
    const UniformAxis   interpolatedAxisZ(0.05, 0.1, 4);
    const TensorGrid    interpolatedGrid(interpolatedAxisX, interpolatedAxisY, interpolatedAxisZ);
    std::vector<double> interpolatedValues(interpolatedGrid.globalSize());

    constexpr std::tuple<Policy<Linear>, Policy<Linear>, Policy<Linear>> policies;
    interpolate(interpolantGrid, interpolantValues.data(), interpolatedGrid, policies, interpolatedValues.data());

    for (int i = 0; i < interpolatedValues.size(); ++i)
    {
        const auto [coordinateX, coordinateY, coordinateZ] = interpolatedGrid.at(i);
        if (!equal(interpolatedValues.at(i), coordinateX + coordinateY + coordinateZ))
        {
            throw std::runtime_error("Test Linear 3D failed");
        }
    }
}

void test_cubic_2D()
{
    double                    p[4][4] = { { 1, 3, 3, 4 }, { 7, 2, 3, 4 }, { 1, 6, 3, 6 }, { 2, 5, 7, 2 } };
    const std::vector<double> interpolantValues { 1, 3, 3, 4, 7, 2, 3, 4, 1, 6, 3, 6, 2, 5, 7, 2 };

    // inderp
    const auto       offsetX = 10.0;
    const auto       offsetY = 20.0;
    const TensorGrid interpolantGrid(UniformAxis(-1.0 + offsetX, 1.0, 4), UniformAxis(-1.0 + offsetY, 1.0, 4));

    const TensorGrid interpolatedGrid(UniformAxis(0.4 + offsetX, 0.2, 2), UniformAxis(0.4 + offsetY, 0.2, 2));

    constexpr std::tuple<Policy<Cubic>, Policy<Cubic>> policies;
    std::vector<double>                                interpolatedValues(interpolatedGrid.globalSize());
    interpolate(interpolantGrid, interpolantValues.data(), interpolatedGrid, policies, interpolatedValues.data());

    // code from the internet
    struct code_from_the_internet
    {
        static double cubicInterpolate(double p[4], double x)
        {
            assert(0.0 <= x && x <= 1.0);
            return p[1] +
                   0.5 * x *
                       (p[2] - p[0] +
                        x * (2.0 * p[0] - 5.0 * p[1] + 4.0 * p[2] - p[3] + x * (3.0 * (p[1] - p[2]) + p[3] - p[0])));
        }

        static double nCubicInterpolate(int n, double* p, double coordinates[])
        {
            assert(n > 0);
            if (n == 1)
            {
                return cubicInterpolate(p, *coordinates);
            }
            else
            {
                double arr[4];
                int    skip = 1 << (n - 1) * 2;
                arr[0]      = nCubicInterpolate(n - 1, p, coordinates + 1);
                arr[1]      = nCubicInterpolate(n - 1, p + skip, coordinates + 1);
                arr[2]      = nCubicInterpolate(n - 1, p + 2 * skip, coordinates + 1);
                arr[3]      = nCubicInterpolate(n - 1, p + 3 * skip, coordinates + 1);
                return cubicInterpolate(arr, *coordinates);
            }
        }
    };

    std::vector<double> referenceValues(4);
    int                 k = 0;
    for (int i = 0; i < 2; ++i)
    {
        for (int j = 0; j < 2; ++j)
        {
            const auto x     = 0.4 + i * 0.2;
            const auto y     = 0.4 + j * 0.2;
            double     co[2] = { x, y };

            referenceValues[k++] = code_from_the_internet::nCubicInterpolate(2, (double*)p, co);
        }
    }

    for (int i = 0; i < interpolatedGrid.globalSize(); ++i)
    {
        if (!equal(interpolatedValues.at(i), referenceValues.at(i)))
        {
            throw std::runtime_error("Test Cubic 2D failed");
        }
    }
}

void test_print_images()
{
    const std::string path = "/home/ico/Desktop/";

    constexpr UniformAxis axisX(0.0, 1.0, 4);
    constexpr UniformAxis axisY(0.0, 1.0, 4);
    constexpr TensorGrid  grid(axisX, axisY);
    std::vector<double>   values {
        5, 4, 2, 3,  //
        1, 2, 4, 1,  //
        6, 3, 5, 2,  //
        4, 2, 1, 5,  //
    };

    constexpr std::int64_t sizeX = 200;
    constexpr std::int64_t sizeY = 200;
    constexpr UniformAxis  interpolatedAxisX(0.0, axisX.length() / sizeX, sizeX);
    constexpr UniformAxis  interpolatedAxisY(0.0, axisY.length() / sizeY, sizeY);
    constexpr TensorGrid   inteprolatedGrid(interpolatedAxisX, interpolatedAxisY);
    std::vector<double>    interpolatedValues(inteprolatedGrid.globalSize());

    interpolate(grid, values.data(), inteprolatedGrid,
                std::tuple<Policy<NearestNeighbour>, Policy<NearestNeighbour>> {}, interpolatedValues.data());
    bmp::writeBitmapImage(interpolatedValues.data(), sizeX, sizeY, path + "nearest_nearest.bmp");
    std::cout << "saved image nearest nearest" << std::endl;

    interpolate(grid, values.data(), inteprolatedGrid, std::tuple<Policy<NearestNeighbour>, Policy<Linear>> {},
                interpolatedValues.data());
    bmp::writeBitmapImage(interpolatedValues.data(), sizeX, sizeY, path + "nearest_linear.bmp");
    std::cout << "saved image nearest linear" << std::endl;


    interpolate(grid, values.data(), inteprolatedGrid, std::tuple<Policy<NearestNeighbour>, Policy<Cubic>> {},
                interpolatedValues.data());
    bmp::writeBitmapImage(interpolatedValues.data(), sizeX, sizeY, path + "nearest_cubic.bmp");
    std::cout << "saved image nearest cubic" << std::endl;

    interpolate(grid, values.data(), inteprolatedGrid, std::tuple<Policy<Linear>, Policy<NearestNeighbour>> {},
                interpolatedValues.data());
    bmp::writeBitmapImage(interpolatedValues.data(), sizeX, sizeY, path + "linear_nearest.bmp");
    std::cout << "saved image linear nearest" << std::endl;

    interpolate(grid, values.data(), inteprolatedGrid, std::tuple<Policy<Linear>, Policy<Linear>> {},
                interpolatedValues.data());
    bmp::writeBitmapImage(interpolatedValues.data(), sizeX, sizeY, path + "linear_linear.bmp");
    std::cout << "saved image linear linear" << std::endl;

    interpolate(grid, values.data(), inteprolatedGrid, std::tuple<Policy<Linear>, Policy<Cubic>> {},
                interpolatedValues.data());
    bmp::writeBitmapImage(interpolatedValues.data(), sizeX, sizeY, path + "linear_cubic.bmp");
    std::cout << "saved image linear cubic" << std::endl;

    interpolate(grid, values.data(), inteprolatedGrid, std::tuple<Policy<Cubic>, Policy<NearestNeighbour>> {},
                interpolatedValues.data());
    bmp::writeBitmapImage(interpolatedValues.data(), sizeX, sizeY, path + "cubic_nearest.bmp");
    std::cout << "saved image cubic nearest" << std::endl;

    interpolate(grid, values.data(), inteprolatedGrid, std::tuple<Policy<Cubic>, Policy<Linear>> {},
                interpolatedValues.data());
    bmp::writeBitmapImage(interpolatedValues.data(), sizeX, sizeY, path + "cubic_linear.bmp");
    std::cout << "saved image cubic linear" << std::endl;

    interpolate(grid, values.data(), inteprolatedGrid, std::tuple<Policy<Cubic>, Policy<Cubic>> {},
                interpolatedValues.data());
    bmp::writeBitmapImage(interpolatedValues.data(), sizeX, sizeY, path + "cubic_cubic.bmp");
    std::cout << "saved image cubic cubic" << std::endl;
}

void test_static()
{
    constexpr UniformAxis            axisX(0.0, 1.0, 4);
    constexpr Axis                   axisY(std::array<double, 4> { 0.0, 0.5, 2.5, 3.0 });
    constexpr TensorGrid             grid(axisX, axisY);
    constexpr std::array<double, 16> values { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };

    constexpr auto              point    = std::make_tuple(1.5, 1.5);
    constexpr auto              policies = std::make_tuple(Policy<Linear> {}, Policy<Linear> {});
    [[maybe_unused]] const auto result   = interpolate(grid, values.data(), point, policies);
}

}  // namespace inderp

#endif

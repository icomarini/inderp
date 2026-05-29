
#include "inderp/inderp.hpp"

#include "btwxt/btwxt.h"

#include <chrono>
#include <iostream>
#include <iomanip>
#include <numeric>

namespace Btwxt
{
template<typename Policy>
void test_against_btwxt_1D()
{
    // grids
    std::vector<std::vector<double>> btwxtGrid {
        { 0.0, 1.0, 2.0, 3.0, 4.0 },  // x
    };
    const auto sizeX = btwxtGrid.at(0).size();
    const auto size  = sizeX;

    const inderp::TensorGrid inderpGrid(inderp::UniformAxis(0.0, 1.0, 5));
    assert(size == inderpGrid.globalSize());

    // values
    std::vector<double> values(size);
    std::iota(values.begin(), values.end(), 0);

    // targets
    const auto beginX = (btwxtGrid.at(0).at(1) + btwxtGrid.at(0).at(2)) / 2;
    const auto endX   = (btwxtGrid.at(0).at(sizeX - 3) + btwxtGrid.at(0).at(sizeX - 2)) / 2;

#ifdef NDEBUG
    const int numTargetsX = 10000000;
#else
    const int numTargetsX = 10;
#endif
    const int numTargets = numTargetsX;

    std::vector<std::vector<double>> btwxtTargets(numTargets);
    std::vector<std::tuple<double>>  inderpTargets(numTargets);

    const auto targetAxisX = linspace(beginX, endX, numTargetsX);

    int i = 0;
    for (const auto x : targetAxisX)
    {
        btwxtTargets[i]  = { x };
        inderpTargets[i] = { x };
        i++;
    }


    // interpolate!
    constexpr auto btwxtPolicy =
        std::is_same_v<Policy, inderp::Linear> ? InterpolationMethod::linear : InterpolationMethod::cubic;

    std::vector<double> btwxtResults(btwxtTargets.size());

    auto btwxtStart = std::chrono::high_resolution_clock::now();

    RegularGridInterpolator btwxtInterpolator(btwxtGrid, { values });
    btwxtInterpolator.set_axis_interpolation_method(0, btwxtPolicy);
    for (int i = 0; i < btwxtTargets.size(); ++i)
    {
        btwxtResults[i] = btwxtInterpolator.get_value_at_target(btwxtTargets.at(i), 0);
    }
    auto btwxtStop = std::chrono::high_resolution_clock::now();
    auto btwxtTime = 0.001 * std::chrono::duration_cast<std::chrono::milliseconds>(btwxtStop - btwxtStart).count();


    std::vector<double>                                            inderpResults(inderpTargets.size());
    constexpr std::tuple<inderp::Policy<Policy, inderp::Constant>> policies;

    auto inderpStart = std::chrono::high_resolution_clock::now();
    inderp::interpolate(inderpGrid, values.data(), inderpTargets.data(), inderpTargets.size(), policies,
                        inderpResults.data());
    auto inderpStop = std::chrono::high_resolution_clock::now();
    auto inderpTime = 0.001 * std::chrono::duration_cast<std::chrono::milliseconds>(inderpStop - inderpStart).count();

    for (int i = 0; i < inderpResults.size(); ++i)
    {
        if (!inderp::equal(btwxtResults.at(i), inderpResults.at(i)))
        {
            throw std::runtime_error("Mismatching results against Btwxt");
        }
    }

    std::cout << "  performance comparison over " << inderpTargets.size() << " 2D evaluations:" << std::endl;
    std::cout << "  btwxt:  " << btwxtTime << " seconds" << std::endl;
    std::cout << "  inderp: " << inderpTime << " seconds" << std::endl;
}

template<typename Policy>
void test_against_btwxt_2D()
{
    // grids
    std::vector<std::vector<double>> btwxtGrid {
        { 0.0, 1.0, 2.0, 3.0, 4.0 },       // x
        { 0.1, 0.2, 0.3, 0.5, 0.8, 1.3 },  // y
        // { 0.1, 0.2, 0.3, 0.4, 0.5, 0.6 },  // y
    };
    const auto sizeX = btwxtGrid.at(0).size();
    const auto sizeY = btwxtGrid.at(1).size();
    const auto size  = sizeX * sizeY;

    const inderp::TensorGrid inderpGrid(inderp::UniformAxis(0.0, 1.0, 5), inderp::Axis(btwxtGrid.at(1))
                                        // inderp::Axis<inderp::Uniform<double>>(0.1, 0.1, 6)
    );
    assert(size == inderpGrid.globalSize());

    // values
    std::vector<double> values(size);
    std::iota(values.begin(), values.end(), 0);

    // targets
    const auto beginX = (btwxtGrid.at(0).at(1) + btwxtGrid.at(0).at(2)) / 2;
    const auto endX   = (btwxtGrid.at(0).at(sizeX - 3) + btwxtGrid.at(0).at(sizeX - 2)) / 2;
    const auto beginY = (btwxtGrid.at(1).at(1) + btwxtGrid.at(1).at(2)) / 2;
    const auto endY   = (btwxtGrid.at(1).at(sizeY - 3) + btwxtGrid.at(1).at(sizeY - 2)) / 2;

#ifdef NDEBUG
    const int numTargetsX = 5000;
    const int numTargetsY = 5000;
#else
    const int numTargetsX = 10;
    const int numTargetsY = 10;
#endif
    const int numTargets = numTargetsX * numTargetsY;


    std::vector<std::vector<double>>        btwxtTargets(numTargets);
    std::vector<std::tuple<double, double>> inderpTargets(numTargets);

    const auto targetAxisX = linspace(beginX, endX, numTargetsX);
    const auto targetAxisY = linspace(beginY, endY, numTargetsY);

    int i = 0;
    for (const auto x : targetAxisX)
    {
        for (const auto y : targetAxisY)
        {
            btwxtTargets[i]  = { x, y };
            inderpTargets[i] = { x, y };
            // std::cout << "target [" << x << ", " << y << ", " << z << "]" << std::endl;
            i++;
        }
    }


    // interpolate!
    constexpr auto btwxtPolicy =
        std::is_same_v<Policy, inderp::Linear> ? InterpolationMethod::linear : InterpolationMethod::cubic;

    std::vector<double> btwxtResults(btwxtTargets.size());

    auto btwxtStart = std::chrono::high_resolution_clock::now();

    RegularGridInterpolator btwxtInterpolator(btwxtGrid, { values });
    btwxtInterpolator.set_axis_interpolation_method(0, btwxtPolicy);
    btwxtInterpolator.set_axis_interpolation_method(1, btwxtPolicy);
    for (int i = 0; i < btwxtTargets.size(); ++i)
    {
        btwxtResults[i] = btwxtInterpolator.get_value_at_target(btwxtTargets.at(i), 0);
    }
    auto btwxtStop = std::chrono::high_resolution_clock::now();
    auto btwxtTime = 0.001 * std::chrono::duration_cast<std::chrono::milliseconds>(btwxtStop - btwxtStart).count();


    std::vector<double> inderpResults(inderpTargets.size());
    constexpr std::tuple<inderp::Policy<Policy, inderp::Constant>, inderp::Policy<Policy, inderp::Constant>> policies;

    auto inderpStart = std::chrono::high_resolution_clock::now();
    inderp::interpolate(inderpGrid, values.data(), inderpTargets.data(), inderpTargets.size(), policies,
                        inderpResults.data());
    auto inderpStop = std::chrono::high_resolution_clock::now();
    auto inderpTime = 0.001 * std::chrono::duration_cast<std::chrono::milliseconds>(inderpStop - inderpStart).count();

    for (int i = 0; i < inderpResults.size(); ++i)
    {
        if (!inderp::equal(btwxtResults.at(i), inderpResults.at(i)))
        {
            throw std::runtime_error("Mismatching results against Btwxt");
        }
    }

    std::cout << "  performance comparison over " << inderpTargets.size() << " 2D evaluations:" << std::endl;
    std::cout << "  btwxt:  " << btwxtTime << " seconds" << std::endl;
    std::cout << "  inderp: " << inderpTime << " seconds" << std::endl;
}


template<typename Policy>
void test_against_btwxt_3D()
{
    // grids
    std::vector<std::vector<double>> btwxtGrid {
        { 0.0, 1.0, 2.0, 3.0, 4.0 },       // x
        { 0.1, 0.2, 0.3, 0.5, 0.8, 1.3 },  // y
        // { 0.1, 0.2, 0.3, 0.4, 0.5, 0.6 },  // y
        { 11, 12, 13, 14, 15, 16 }  // z
    };

    const inderp::UniformAxis axisX(0.0, 1.0, 5);
    const inderp::Axis        axisY(std::vector<double> { 0.1, 0.2, 0.3, 0.5, 0.8, 1.3 });
    const inderp::Axis        axisZ(std::array<double, 6> { 11, 12, 13, 14, 15, 16 });
    // const inderp::UniformAxis axisZ(11, 1, 6);

    const auto sizeX = btwxtGrid.at(0).size();
    const auto sizeY = btwxtGrid.at(1).size();
    const auto sizeZ = btwxtGrid.at(2).size();
    const auto size  = sizeX * sizeY * sizeZ;

    const inderp::TensorGrid inderpGrid(axisX, axisY, axisZ);
    assert(size == inderpGrid.globalSize());

    // std::cout << "NonUniform axis:";
    int idx = 0;
    for (const auto x : inderpGrid.template axis<2>())
    {
        assert(inderp::equal(btwxtGrid.at(2).at(idx++), x));
    }
    // std::cout << std::endl;

    // values
    std::vector<double> values(size);
    std::iota(values.begin(), values.end(), 0);

    // targets
    const auto beginX = (btwxtGrid.at(0).at(1) + btwxtGrid.at(0).at(2)) / 2;
    const auto endX   = (btwxtGrid.at(0).at(sizeX - 3) + btwxtGrid.at(0).at(sizeX - 2)) / 2;
    const auto beginY = (btwxtGrid.at(1).at(1) + btwxtGrid.at(1).at(2)) / 2;
    const auto endY   = (btwxtGrid.at(1).at(sizeY - 3) + btwxtGrid.at(1).at(sizeY - 2)) / 2;
    const auto beginZ = (btwxtGrid.at(2).at(1) + btwxtGrid.at(2).at(2)) / 2;
    const auto endZ   = (btwxtGrid.at(2).at(sizeZ - 3) + btwxtGrid.at(2).at(sizeZ - 2)) / 2;

#ifdef NDEBUG
    const int numTargetsX = 200;
    const int numTargetsY = 200;
    const int numTargetsZ = 200;
#else
    const int numTargetsX = 10;
    const int numTargetsY = 10;
    const int numTargetsZ = 10;
#endif
    const int numTargets = numTargetsX * numTargetsY * numTargetsZ;


    std::vector<std::vector<double>>                btwxtTargets(numTargets);
    std::vector<std::tuple<double, double, double>> inderpTargets(numTargets);

    const auto targetAxisX = linspace(beginX, endX, numTargetsX);
    const auto targetAxisY = linspace(beginY, endY, numTargetsY);
    const auto targetAxisZ = linspace(beginZ, endZ, numTargetsZ);

    int i = 0;
    for (const auto x : targetAxisX)
    {
        for (const auto y : targetAxisY)
        {
            for (const auto z : targetAxisZ)
            {
                btwxtTargets[i]  = { x, y, z };
                inderpTargets[i] = { x, y, z };
                // std::cout << "target [" << x << ", " << y << ", " << z << "]" << std::endl;
                i++;
            }
        }
    }


    // interpolate!
    constexpr auto btwxtPolicy =
        std::is_same_v<Policy, inderp::Linear> ? InterpolationMethod::linear : InterpolationMethod::cubic;

    std::vector<double> btwxtResults(btwxtTargets.size());

    auto btwxtStart = std::chrono::high_resolution_clock::now();

    RegularGridInterpolator btwxtInterpolator(btwxtGrid, { values });
    btwxtInterpolator.set_axis_interpolation_method(0, btwxtPolicy);
    btwxtInterpolator.set_axis_interpolation_method(1, btwxtPolicy);
    btwxtInterpolator.set_axis_interpolation_method(2, btwxtPolicy);
    for (int i = 0; i < btwxtTargets.size(); ++i)
    {
        btwxtResults[i] = btwxtInterpolator.get_value_at_target(btwxtTargets.at(i), 0);
    }
    auto btwxtStop = std::chrono::high_resolution_clock::now();
    auto btwxtTime = 0.001 * std::chrono::duration_cast<std::chrono::milliseconds>(btwxtStop - btwxtStart).count();


    std::vector<double> inderpResults(inderpTargets.size());
    constexpr std::tuple<inderp::Policy<Policy, inderp::Constant>, inderp::Policy<Policy, inderp::Constant>,
                         inderp::Policy<Policy, inderp::Constant>>
        policies;

    auto inderpStart = std::chrono::high_resolution_clock::now();
    inderp::interpolate(inderpGrid, values.data(), inderpTargets.data(), inderpTargets.size(), policies,
                        inderpResults.data());
    auto inderpStop = std::chrono::high_resolution_clock::now();
    auto inderpTime = 0.001 * std::chrono::duration_cast<std::chrono::milliseconds>(inderpStop - inderpStart).count();

    for (int i = 0; i < inderpResults.size(); ++i)
    {
        if (!inderp::equal(btwxtResults.at(i), inderpResults.at(i)))
        {
            throw std::runtime_error("Mismatching results against Btwxt");
        }
    }

    std::cout << "  performance comparison over " << inderpTargets.size() << " 3D evaluations:" << std::endl;
    std::cout << "  btwxt:  " << btwxtTime << " seconds" << std::endl;
    std::cout << "  inderp: " << inderpTime << " seconds" << std::endl;
}

class GridFixture
{
public:
    std::vector<std::vector<double>> grid;
    std::vector<std::vector<double>> data_sets;
    std::vector<double>              target;
    RegularGridInterpolator          interpolator;

    GridFixture() = default;

    virtual void setup()
    {
        interpolator = RegularGridInterpolator(grid, data_sets);
    }
};

class Grid2DFixture : public GridFixture
{
protected:
    Grid2DFixture()
    {
        grid = { { 0, 10, 15 }, { 4, 6 } };
        //         4  6
        data_sets = { { 6,
                        3,  // 0
                        2,
                        8,       // 10
                        4, 2 },  // 15
                      { 12,
                        6,  // 0
                        4,
                        16,        // 10
                        8, 4 } };  // 15
        target    = { 12, 5 };
        setup();
        interpolator.set_axis_extrapolation_method(0, ExtrapolationMethod::linear);
    }
};

class FunctionFixture : public GridFixture
{
public:
    std::vector<std::function<double(std::vector<double>)>> functions;

public:
    FunctionFixture() = default;

    void setup() override
    {
        data_sets.resize(functions.size());
        for (std::size_t i = 0u; i < functions.size(); i++)
        {
            for (auto& grid_point : cartesian_product(grid))
            {
                data_sets[i].push_back(functions[i](grid_point));
            }
        }
        interpolator = RegularGridInterpolator(grid, data_sets);
    }
};


class Function4DFixture : public FunctionFixture
{
public:
    Function4DFixture()
    {
        const std::size_t number_of_axes = 4;
        grid.resize(number_of_axes);

        std::size_t axis_len = 10;  // could easily change to vector of lengths
        for (std::size_t i = 0; i < number_of_axes; i++)
        {
            grid[i] = linspace(0.0, 4.5, axis_len);
        }

        functions = { [](std::vector<double> x) -> double { return sin(x[0] + x[1]) + cos(x[2] + x[3]); },
                      [](std::vector<double> x) -> double { return x[0] + x[1] + x[2] + x[3]; } };

        target = { 2.2, 3.3, 1.4, 4.1 };
        setup();
    }
};

}  // namespace Btwxt

template<typename... Ts>
void EXPECT_NEAR(const Ts&... ts)
{
    assert(inderp::equal(ts...));
}

struct benchmark_btwxt_linear_4d : public Btwxt::Function4DFixture
{
    benchmark_btwxt_linear_4d()
    {
        using namespace Btwxt;

        std::vector<std::vector<double>> set_of_targets = { { 0.1, 0.1, 0.1, 0.1 }, { 3.3, 2.2, 4.1, 1.4 },
                                                            { 2.1, 1.6, 1.6, 2.1 }, { 3.7, 4.3, 0.8, 2.1 },
                                                            { 1.9, 3.4, 1.2, 1.1 }, { 3.3, 3.8, 1.6, 3.0 },
                                                            { 0.3, 1.0, 2.4, 1.1 }, { 3.1, 1.9, 2.9, 3.3 },
                                                            { 4.2, 2.7, 1.3, 4.4 }, { 2.1, 2.9, 1.8, 1.9 } };

        std::vector<std::tuple<double, double, double, double>> setOfTargets;
        for (const auto& target : set_of_targets)
        {
            setOfTargets.emplace_back(target.at(0), target.at(1), target.at(2), target.at(3));
        }

        interpolator.set_axis_interpolation_method(0, InterpolationMethod::linear);
        interpolator.set_axis_interpolation_method(1, InterpolationMethod::linear);
        interpolator.set_axis_interpolation_method(2, InterpolationMethod::linear);
        interpolator.set_axis_interpolation_method(3, InterpolationMethod::linear);

#ifdef NDEBUG
        constexpr auto numIterations = 100000;
#else
        constexpr auto numIterations = 1000;
#endif

        // btwxt...
        double                           btwxtTotalDuration = 0.0;
        std::vector<std::vector<double>> btwxtResults(set_of_targets.size());
        for (std::size_t count = 0; count < numIterations; count++)
        {
            // Get starting time point
            auto start = std::chrono::high_resolution_clock::now();
            int  i     = 0;
            for (const auto& target : set_of_targets)
            {
                btwxtResults[i++] = interpolator(target);
            }
            // Get ending time point
            auto stop     = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
            btwxtTotalDuration += static_cast<double>(duration.count());
        }
        // interpolator.get_logger()->info(fmt::format("btwxt:  {} microseconds", btwxtTotalDuration / numIterations));
        std::cout << "btwxt:  " << btwxtTotalDuration / numIterations << " microseconds" << std::endl;

        // inderp!
        using namespace inderp;
        const UniformAxis   axis(0.0, 4.5 / 9.0, 10);
        const TensorGrid    interpolantGrid(axis, axis, axis, axis);
        std::vector<double> interpolantValues(interpolantGrid.globalSize());
        for (int i = 0; i < interpolantGrid.globalSize(); ++i)
        {
            const auto [x0, x1, x2, x3] = interpolantGrid.at(i);
            interpolantValues.at(i)     = functions.at(0)({ x0, x1, x2, x3 });
        }

        double              inderpTotalDuration = 0.0;
        std::vector<double> inderpResults(set_of_targets.size());
        for (std::size_t count = 0; count < numIterations; count++)
        {
            // Get starting time point
            auto start = std::chrono::high_resolution_clock::now();
            int  i     = 0;
            for (const auto& target : setOfTargets)
            {
                inderpResults[i++] = interpolate(interpolantGrid, interpolantValues.data(), target,
                                                 std::tuple<Policy<Linear, Constant>, Policy<Linear, Constant>,
                                                            Policy<Linear, Constant>, Policy<Linear, Constant>> {});
            }
            // Get ending time point
            auto stop     = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::microseconds>(stop - start);
            inderpTotalDuration += static_cast<double>(duration.count());
        }
        // interpolator.get_logger()->info(fmt::format("inderp: {} microseconds", inderpTotalDuration / numIterations));
        std::cout << "inderp: " << inderpTotalDuration / numIterations << " microseconds" << std::endl;
    }
};

struct test_btwxt_linear_3d : public Btwxt::FunctionFixture
{
    test_btwxt_linear_3d()
    {
        using namespace Btwxt;

        // Based on
        // https://docs.scipy.org/doc/scipy/reference/generated/scipy.interpolate.RegularGridInterpolator.html
        grid.resize(3);
        grid[0] = linspace(1, 4, 11);
        grid[1] = linspace(4, 7, 22);
        grid[2] = linspace(7, 9, 33);

        functions = { [](std::vector<double> x) -> double { return 2 * x[0] * x[0] * x[0] + 3 * x[1] * x[1] - x[2]; } };
        setup();

        const double epsilon = 0.0001;
        double       result;
        double       expected_value_1, expected_value_2;

        target           = { 2.1, 6.2, 8.3 };
        result           = interpolator(target)[0];
        expected_value_1 = 125.80469388;  // Interpolated value from example
        EXPECT_NEAR(result, expected_value_1, epsilon);

        target           = { 3.3, 5.2, 7.1 };
        result           = interpolator(target)[0];
        expected_value_2 = 146.30069388;  // Interpolated value from example
        EXPECT_NEAR(result, expected_value_2, epsilon);

        // inderp!
        using namespace inderp;

        const UniformAxis   interpolantAxisX(1.0, 3.0 / 10.0, 11);
        const UniformAxis   interpolantAxisY(4.0, 3.0 / 21.0, 22);
        const UniformAxis   interpolantAxisZ(7.0, 2.0 / 32.0, 33);
        const TensorGrid    interpolantGrid(interpolantAxisX, interpolantAxisY, interpolantAxisZ);
        std::vector<double> interpolantValues(interpolantGrid.globalSize());
        for (int i = 0; i < interpolantGrid.globalSize(); ++i)
        {
            const auto [x, y, z]    = interpolantGrid.at(i);
            interpolantValues.at(i) = functions.at(0)({ x, y, z });
        }

        {
            const UniformAxis   interpolatedAxisX(2.1, 0.0, 1);
            const UniformAxis   interpolatedAxisY(6.2, 0.0, 1);
            const UniformAxis   interpolatedAxisZ(8.3, 0.0, 1);
            const TensorGrid    interpolatedGrid(interpolatedAxisX, interpolatedAxisY, interpolatedAxisZ);
            std::vector<double> interpolatedValues(interpolatedGrid.globalSize());
            interpolate(interpolantGrid, interpolantValues.data(), interpolatedGrid,
                        std::tuple<Policy<Linear, Constant>, Policy<Linear, Constant>, Policy<Linear, Constant>> {},
                        interpolatedValues.data());

            assert(interpolatedValues.size() == 1);
            EXPECT_NEAR(interpolatedValues.front(), expected_value_1, epsilon);
        }

        {
            const UniformAxis   interpolatedAxisX(3.3, 0.0, 1);
            const UniformAxis   interpolatedAxisY(5.2, 0.0, 1);
            const UniformAxis   interpolatedAxisZ(7.1, 0.0, 1);
            const TensorGrid    interpolatedGrid(interpolatedAxisX, interpolatedAxisY, interpolatedAxisZ);
            std::vector<double> interpolatedValues(interpolatedGrid.globalSize());
            interpolate(interpolantGrid, interpolantValues.data(), interpolatedGrid,
                        std::tuple<Policy<Linear, Constant>, Policy<Linear, Constant>, Policy<Linear, Constant>> {},
                        interpolatedValues.data());

            assert(interpolatedValues.size() == 1);
            EXPECT_NEAR(interpolatedValues.front(), expected_value_2, epsilon);
        }
    }
};

struct test_btwxt_cubic_1d : public Btwxt::GridFixture
{
    test_btwxt_cubic_1d()
    {
        using namespace Btwxt;

        grid      = { { 0, 2, 5, 10 } };
        data_sets = { { 6, 5, 4, 3 } };
        target    = { 2.5 };
        setup();

        interpolator.set_axis_interpolation_method(0, InterpolationMethod::cubic);

        const double expected_value = 4.804398;
        const double epsilon        = 0.0001;
        double       result         = interpolator.get_values_at_target(target)[0];
        EXPECT_NEAR(result, expected_value, epsilon);

        // inderp!
        using namespace inderp;

        const Axis                interpolantAxisX(std::vector<double> { 0.0, 2.0, 3.0, 5.0 });
        const TensorGrid          interpolantGrid(interpolantAxisX);
        const std::vector<double> interpolantValues = data_sets.front();

        // const Axis<Uniform<double>> interpolatedAxisX(2.5, 0.0, 1);
        // const TensorGrid            interpolatedGrid(interpolatedAxisX);
        const auto interpolatedValue = interpolate(interpolantGrid, interpolantValues.data(),
                                                   std::tuple<double> { 2.5 }, std::tuple<Policy<Cubic, Constant>> {});

        EXPECT_NEAR(interpolatedValue, expected_value, epsilon);
    }
};

struct test_btwxt_cubic_2d : public Btwxt::Grid2DFixture
{
    test_btwxt_cubic_2d()
    {
        using namespace Btwxt;

        interpolator.set_axis_interpolation_method(0, InterpolationMethod::cubic);
        interpolator.set_axis_interpolation_method(1, InterpolationMethod::cubic);
        // interpolator.set_axis_extrapolation_method(0, ExtrapolationMethod::constant);
        // interpolator.set_axis_extrapolation_method(1, ExtrapolationMethod::constant);
        interpolator.set_target(target);

        // All values, current target
        std::vector<double> result  = interpolator.get_values_at_target();
        const double        epsilon = 0.0001;
        EXPECT_NEAR(result.at(0), 4.416, epsilon);
        EXPECT_NEAR(result.at(1), 8.832, epsilon);

        // inderp!
        using namespace inderp;

        const Axis                       interpolantAxisX(std::vector<double> { 0.0, 10.0, 15.0 });
        const UniformAxis                interpolantAxisY(4.0, 2.0, 2);
        const TensorGrid                 interpolantGrid(interpolantAxisX, interpolantAxisY);
        const std::tuple<double, double> coordinates { 12, 5 };

        {
            const std::vector<double> interpolantValues = data_sets.at(0);
            const double              interpolatedValue =
                interpolate(interpolantGrid, interpolantValues.data(), coordinates,
                            std::tuple<Policy<Cubic, Constant>, Policy<Cubic, Constant>> {});

            std::cout << "inderp: " << interpolatedValue << " vs " << result.at(0) << ":btwtxt" << std::endl;
            EXPECT_NEAR(interpolatedValue, result.at(0), epsilon);
        }

        {
            const std::vector<double> interpolantValues = data_sets.at(0);
            const double              interpolatedValue =
                interpolate(interpolantGrid, interpolantValues.data(), coordinates,
                            std::tuple<Policy<Cubic, Constant>, Policy<Cubic, Constant>> {});

            std::cout << "inderp: " << interpolatedValue << " vs " << result.at(1) << ":btwtxt" << std::endl;
            EXPECT_NEAR(interpolatedValue, result.at(1), epsilon);
        }
    }
};
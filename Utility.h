#ifndef UTILITY_H
#define UTILITY_H

#include <array>
#include <random>
#include <cstddef>
#include <QLayout>
#include <QLayoutItem>
#include <QWidget>



/** @brief A utility class for common operations. */
class Utility
{
public:

    /**
     * Generates an array of random integers within a specified range.
     * @tparam Size The size of the array to generate.
     * @param minValue The minimum value (inclusive) for the random integers.
     * @param maxValue The maximum value (inclusive) for the random integers.
     * @return An array of random integers of the specified size.
     */
    template <std::size_t Size>
    static std::array<int, Size> getRandomArray(int minValue, int maxValue);

    /**
     * Clears all child widgets from the specified QWidget.
     * @param widget The QWidget to clear.
     */
    static void clearWidget(QWidget* widget);
};

/**
 * Generates an array of random integers within a specified range.
 * @tparam Size The size of the array to generate.
 * @param minValue The minimum value (inclusive) for the random integers.
 * @param maxValue The maximum value (inclusive) for the random integers.
 * @return An array of random integers of the specified size.
 */
template <std::size_t Size>
std::array<int, Size> Utility::getRandomArray(int minValue, int maxValue)
{
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> distrib(minValue, maxValue);

    std::array<int, Size> numbers{};

    for (auto& value : numbers)
    {
        value = distrib(gen);
    }

    return numbers;
}

#endif // UTILITY_H
#include <gtest/gtest.h>

#include <pajlada/serialize.hpp>
#include <string>

#include "complex.hpp"

using namespace pajlada;

namespace {

rapidjson::Document
fromString(std::string s)
{
    rapidjson::Document d;

    d.Parse(s);

    return d;
}

}  // namespace

TEST(Vector, DeserializeEmptyInt)
{
    using T = std::vector<int>;

    const auto d = fromString(R"([])");
    bool error = false;

    T v = Deserialize<T>::get(d, &error);

    ASSERT_FALSE(error);
    ASSERT_EQ(v.size(), 0);
}

TEST(Vector, DeserializeEmptyComplex)
{
    using T = std::vector<Complex>;

    const auto d = fromString(R"([])");
    bool error = false;

    T v = Deserialize<T>::get(d, &error);

    ASSERT_FALSE(error);
    ASSERT_EQ(v.size(), 0);
}

TEST(Vector, DeserializeInt)
{
    using T = std::vector<int>;

    const auto d = fromString(R"([1,2,3])");
    bool error = false;

    T v = Deserialize<T>::get(d, &error);

    ASSERT_FALSE(error);
    ASSERT_EQ(v.size(), 3);
    ASSERT_EQ(v[0], 1);
    ASSERT_EQ(v[1], 2);
    ASSERT_EQ(v[2], 3);
}

TEST(Vector, DeserializeComplex)
{
    using T = std::vector<Complex>;

    const auto d = fromString(R"([{"a":1,"b":2,"c":"forsen"}])");
    bool error = false;

    T v = Deserialize<T>::get(d, &error);

    ASSERT_FALSE(error);
    ASSERT_EQ(v.size(), 1);
    ASSERT_EQ(v[0].a, 1);
    ASSERT_EQ(v[0].b, 2);
    ASSERT_EQ(v[0].c, "forsen");
}

TEST(Vector, DeserializeIntMismatchingType)
{
    // mismatching types are ignored, and an error will be reported
    using T = std::vector<int>;

    const auto d = fromString(R"([1,2,"forsen",3])");
    bool error = false;

    T v = Deserialize<T>::get(d, &error);

    std::cout << "v:" << v[0] << '\n';
    std::cout << "v:" << v[1] << '\n';
    std::cout << "v:" << v[2] << '\n';
    std::cout << "v:" << v[3] << '\n';

    ASSERT_TRUE(error);
    ASSERT_EQ(v.size(), 3);
    ASSERT_EQ(v[0], 1);
    ASSERT_EQ(v[1], 2);
    ASSERT_EQ(v[2], 3);
}

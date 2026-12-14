#pragma once

#include <pajlada/serialize.hpp>
#include <string>

/*
{
  "a": 1,
  "b": 2,
  "c": "3"
}
*/
struct Complex {
    int a;
    int b;
    std::string c;

    bool operator==(const Complex &other) const = default;
};

namespace pajlada {

template <typename RJValue>
struct Serialize<Complex, RJValue> {
    static RJValue
    get(const Complex &value, typename RJValue::AllocatorType &a)
    {
        RJValue ret(rapidjson::kObjectType);

        detail::AddMember<int, RJValue>(ret, "a", value.a, a);
        detail::AddMember<int, RJValue>(ret, "b", value.b, a);
        detail::AddMember<std::string, RJValue>(ret, "c", value.c, a);

        return ret;
    }
};

template <typename RJValue>
struct Deserialize<Complex, RJValue> {
    static Complex
    get(const RJValue &value, bool *error = nullptr)
    {
        Complex ret;

        std::cout << "complex deserialize attempt\n";

        if (!value.IsObject()) {
            std::cout << "no object\n";
            PAJLADA_REPORT_ERROR(error)
            return ret;
        }

        const auto &obj = value.GetObject();

        if (obj.HasMember("a")) {
            std::cout << "before:" << ret.a << "\n";
            ret.a = Deserialize<int>::get(obj["a"], error);
            std::cout << "after:" << ret.a << "\n";
            if (error != nullptr && *error) {
                std::cout << "a bad\n";
                return {};
            }
        }

        if (obj.HasMember("b")) {
            ret.b = Deserialize<int>::get(obj["b"], error);
            if (error != nullptr && *error) {
                std::cout << "b bad\n";
                return {};
            }
        }

        if (obj.HasMember("c")) {
            ret.c = Deserialize<std::string>::get(obj["c"], error);
            if (error != nullptr && *error) {
                std::cout << "c bad\n";
                return {};
            }
        }

        std::cout << "all good?" << ret.a << "\n";
        return ret;
    }
};

}  // namespace pajlada

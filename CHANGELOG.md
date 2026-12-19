# Changelog

## Unreleased

## v0.3.1

- Dev: Check for target existance in CMake config file. (#71)
- Dev: Use `npx prettier` for formatting checks. (#72)
- Dev: Fixed a test compile error due to missing includes. (#75)

## v0.3.0

- Breaking: Bump minimum required C++ standard from C++17 to C++20. (#55)
- Minor: Added support for (de-)serializing from/to [std::variant](https://en.cppreference.com/w/cpp/utility/variant). (#54)
- Minor: Added support for (de-)serializing from/to [std::optional](https://en.cppreference.com/cpp/utility/optional). (#59)

## v0.2.1

- Dev: Removed the builtin CMake namespace during export. (#46)

## v0.2.0

- Breaking: Removed (de-)serialization support for `boost::any`. (#10)
- Minor: Added support for (de-)serializing from/to [std::any](https://en.cppreference.com/w/cpp/utility/any). (#10)
- Minor: Added support for (de-)serializing from/to [std::string_view](https://en.cppreference.com/w/cpp/string/basic_string_view) (#9).

## v0.1.0

- Initial release

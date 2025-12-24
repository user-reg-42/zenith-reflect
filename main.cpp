#include <print>
#include <type_traits>
#include <string_view>
#include <source_location>
#include <fstream>
#include <nlohmann/json.hpp>
#include <chrono>

using json = nlohmann::json;

template<typename T>
constexpr std::string_view type_name() {
  constexpr std::string_view func = __PRETTY_FUNCTION__;
  constexpr std::size_t start = func.find("T = ") + 4;
  constexpr std::size_t end = func.rfind("]");
  return func.substr(start, end - start);
}

template<typename T>
void inspect_type(json& j) {
  j["type"] = type_name<T>();
  j["size"] = sizeof(T);
  j["alignment"] = alignof(T);
  j["is_default_constructible"] = std::is_default_constructible_v<T>;
  j["is_copy_constructible"] = std::is_copy_constructible_v<T>;
  j["is_move_constructible"] = std::is_move_constructible_v<T>;
  j["is_trivial"] = std::is_trivial_v<T>;
  j["is_standard_layout"] = std::is_standard_layout_v<T>;
  j["is_pod"] = std::is_standard_layout_v<T> && std::is_trivial_v<T>;
  j["is_polymorphic"] = std::is_polymorphic_v<T>;
  j["has_virtual_destructor"] = std::has_virtual_destructor_v<T>;
  j["is_aggregate"] = std::is_aggregate_v<T>;
  j["is_class"] = std::is_class_v<T>;
}

int main() {
  json report;
  report["tool"] = "Zenith Reflect";
  report["version"] = "1.0";
  report["generated"] = std::chrono::duration_cast<std::chrono::seconds>(
    std::chrono::system_clock::now().time_since_epoch()).count();
  report["types"] = json::array();

  inspect_type<int>(report["types"].emplace_back());
  inspect_type<double>(report["types"].emplace_back());
  inspect_type<std::string>(report["types"].emplace_back());

  struct ExampleStruct {
    int x;
    double y;
  };

  inspect_type<ExampleStruct>(report["types"].emplace_back());

  class ExampleClass {
    virtual ~ExampleClass() {}
    int z;
  };

  inspect_type<ExampleClass>(report["types"].emplace_back());

  std::ofstream out("report.json");
  out << report.dump(4);

  std::println("Zenith Reflect — comprehensive report.json generated");

  return 0;
}

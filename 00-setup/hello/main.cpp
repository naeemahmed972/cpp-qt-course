#include <print>   // C++23: std::print / std::println (modern, type-safe printf)
#include <string>

int main()
{
    const std::string name = "future Qt freelancer";

    std::println("Hello, {}!", name);
    std::println("Compiler : GCC {}.{}", __GNUC__, __GNUC_MINOR__);
    std::println("Standard : {}", __cplusplus);   // 202302 or higher means C++23
}

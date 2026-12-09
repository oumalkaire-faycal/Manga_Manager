#include <iostream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

int main() {
    json document = {
        {"title", "Berserk"},
        {"score", 9.5}
    };

    std::cout << document["title"] << '\n';
    std::cout << document["score"] << '\n';

    return 0;
}
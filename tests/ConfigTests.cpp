#include "Config.h"
#include <fstream>
#include <iostream>

using nlohmann::json;

void ExpectInvalid(const json& input)
{
    try
    {
        teleport::ParseConfig(input);
    }
    catch (const std::exception&)
    {
        return;
    }
    throw std::runtime_error("Accepted invalid config: " + input.dump());
}

int main(int argc, char** argv)
try
{
    if (argc != 2)
        throw std::runtime_error("Expected a config file");
    std::ifstream file(argv[1]);
    teleport::ParseConfig(json::parse(file));

    json input = {{"coordinate", {{"x", -255769.109}, {"y", 237737.828}, {"z", -10954.264}}}};
    const auto defaults = teleport::ParseConfig(input);
    if (defaults.sender != "Server" || defaults.teleport != "/tp" || defaults.location != "/loc" ||
        defaults.x != -255769.109 || defaults.y != 237737.828 || defaults.z != -10954.264)
        throw std::runtime_error("Wrong defaults or lost coordinate precision");

    input["sender"] = "Map";
    input["teleport"] = "/Home";
    input["location"] = "/xyz";
    const auto custom = teleport::ParseConfig(input);
    if (custom.sender != "Map" || custom.teleport != "/home" || custom.location != "/xyz")
        throw std::runtime_error("Custom commands not applied");

    for (const auto name : {"/HOME", "xyz", "/two words", "", "/"})
    {
        input["location"] = name;
        ExpectInvalid(input);
    }
    input["location"] = "/loc";
    for (const json& value : json::array({true, nullptr, "42", 1e100}))
    {
        input["coordinate"]["z"] = value;
        ExpectInvalid(input);
    }
    input["coordinate"].erase("z");
    ExpectInvalid(input);
    ExpectInvalid(json::object());
    return 0;
}
catch (const std::exception& error)
{
    std::cerr << error.what() << '\n';
    return 1;
}

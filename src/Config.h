#pragma once

#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>
#include <json.hpp>

namespace teleport
{
struct Config
{
    std::string sender;
    std::string teleport;
    std::string location;
    double x, y, z;
};

inline Config ParseConfig(const nlohmann::json& json)
{
    const auto command = [&](const char* key, const char* fallback) {
        auto name = json.value(key, std::string(fallback));
        if (name.size() < 2 || name.front() != '/' ||
            name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-", 1)
                != std::string::npos)
            throw std::invalid_argument(std::string(key) + " must be a slash command, e.g. /tp");

        // AsaApi compares the first word of each chat message case-insensitively.
        for (char& c : name)
            if (c >= 'A' && c <= 'Z')
                c += 'a' - 'A';
        return name;
    };

    const auto& position = json.at("coordinate");
    const auto axis = [&](const char* key) {
        const auto& value = position.at(key);
        if (!value.is_number())
            throw std::invalid_argument(std::string("coordinate.") + key + " must be a number");
        const double number = value.get<double>();
        // TeleportToPos ultimately passes floats to SetPlayerPos.
        if (!std::isfinite(number) || std::abs(number) > std::numeric_limits<float>::max())
            throw std::invalid_argument(std::string("coordinate.") + key + " is out of range");
        return number;
    };

    Config config{json.value("sender", std::string("Server")), command("teleport", "/tp"),
                  command("location", "/loc"), axis("x"), axis("y"), axis("z")};
    if (config.teleport == config.location)
        throw std::invalid_argument("teleport and location must be different commands");
    return config;
}
}

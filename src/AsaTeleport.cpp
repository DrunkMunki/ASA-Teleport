#include "Config.h"
#include <fstream>

#include <API/Base.h>
#include <API/ARK/Ark.h>
#include <IApiUtils.h>
#include <ICommands.h>
#include <Tools.h>

namespace
{
teleport::Config config;

template <typename... Args>
void Reply(AShooterPlayerController* player, const wchar_t* text, Args... args)
{
    AsaApi::GetApiUtils().SendChatMessage(player, FString::FromStringUTF8(config.sender), text, args...);
}

void Teleport(AShooterPlayerController* player, FString*, int, int)
{
    if (!player)
        return;

    if (AsaApi::IApiUtils::IsRidingDino(player))
    {
        Reply(player, L"Dismount before teleporting.");
        return;
    }

    const FVector destination{config.x, config.y, config.z};
    if (!AsaApi::IApiUtils::TeleportToPos(player, destination))
    {
        Reply(player, L"You need a living survivor to teleport.");
        return;
    }
    Reply(player, L"Teleporting to X: {:.3f}, Y: {:.3f}, Z: {:.3f}", config.x, config.y, config.z);
}

void Location(AShooterPlayerController* player, FString*, int, int)
{
    if (!player)
        return;

    if (AsaApi::IApiUtils::IsPlayerDead(player) || !player->PawnField())
    {
        Reply(player, L"Spawn a survivor to check your location.");
        return;
    }
    const auto position = AsaApi::IApiUtils::GetPosition(player);
    Reply(player, L"X: {:.3f}, Y: {:.3f}, Z: {:.3f}", position.X, position.Y, position.Z);
}
}

extern "C" __declspec(dllexport) void Plugin_Init() noexcept(false)
{
    const auto path = AsaApi::Tools::GetCurrentDir() + "/ArkApi/Plugins/AsaTeleport/config.json";
    std::ifstream file(path);
    if (!file)
        throw std::runtime_error("Cannot open " + path);

    // AsaApi 2.11 logs initialization exceptions and unloads the failed plugin.
    config = teleport::ParseConfig(nlohmann::json::parse(file));

    // The loader removes callbacks by owning DLL on unload. Removing by name
    // instead could remove another plugin's command if the names collide.
    auto& commands = AsaApi::GetCommands();
    commands.AddChatCommand(FString(config.teleport), Teleport);
    commands.AddChatCommand(FString(config.location), Location);
}

# ASA-Teleport

Give players on your **ARK: Survival Ascended** server a way to get unstuck.
They type `/tp` in chat to travel to one spot you choose, or `/loc` to see
their current coordinates. Players don't need a client mod or admin rights.

**[Download the latest release](https://github.com/DrunkMunki/ASA-Teleport/releases/latest)** ·
[Install on a server](#install-on-a-server) · [Build from source](#build-from-source)

## Player commands

Type these commands in **in-game chat**, not the admin console.

- **`/tp`** — Teleports your living survivor to the server's destination. Dismount first. You can't choose a different destination by typing coordinates after `/tp`.
- **`/loc`** — Shows your current world position in a chat reply **only you can see**. It doesn't move you or change the destination.

For example, if you type `/loc`, the reply looks like this:

> Server: X: -255769.109, Y: 237737.828, Z: -10954.264

These are world coordinates, not GPS latitude and longitude. Each number is
shown to three decimal places. If you're riding, `/loc` reports your mount's
position, so dismount before measuring a destination.

## Install on a server

You'll need a Windows x64 dedicated server with
[AsaApi 2.11](https://github.com/ArkServerApi/AsaApi/releases/tag/2.11) installed.

1. Open the [latest release](https://github.com/DrunkMunki/ASA-Teleport/releases/latest).
   Under **Assets**, download **`AsaTeleport.zip`**. GitHub's **Source code** archives
   and **Code → Download ZIP** don't include the compiled plugin.
2. Stop the server. If you're upgrading, back up your existing `config.json`.
3. Extract the ZIP into `ShooterGame\Binaries\Win64\ArkApi\Plugins\`.
   Keep the folder name `AsaTeleport`. Check that you have exactly one folder level:

   ```text
   Plugins\
     AsaTeleport\
       AsaTeleport.dll
       PluginInfo.json
       config.json
   ```

4. [Set and test the destination](#set-and-test-the-destination) before opening the server to players.

## Set and test the destination

> [!WARNING]
> The included coordinates are an example from ARK: Survival Evolved. They may be
> underground or off the map in Ascended. The plugin doesn't check for safe ground.
> All players can use `/tp` without a cooldown or combat restriction.

1. Start the server with access limited to testers. Go to a safe spot on your
   map, stand on foot and type `/loc` in chat. Write down X, Y and Z, including
   any minus signs.
2. Stop the server. Open `ArkApi\Plugins\AsaTeleport\config.json` and replace
   the three numbers under `coordinate` with your own. Leave the numbers unquoted.

   ```json
   {
     "sender": "Server",
     "teleport": "/tp",
     "location": "/loc",
     "coordinate": {
       "x": -255769.109,
       "y": 237737.828,
       "z": -10954.264
     }
   }
   ```

3. Save the file and restart the server. From another spot, type `/tp` and then
   `/loc` to verify where you landed. Repeat this setup for each map.

`sender` is the name shown beside chat replies. You can rename the commands
using `teleport` and `location`. Use two different slash commands that don't
conflict with other plugins. Names are case-insensitive. Restart after edits.
If neither command works, check the AsaApi log for config or loading errors.

## Build from source

Skip this section if you downloaded `AsaTeleport.zip` from Releases.

1. Install [Git](https://git-scm.com/downloads/win), [GitHub CLI](https://cli.github.com/)
   and Visual Studio 2022 Build Tools. In Visual Studio Installer, select
   **Desktop development with C++**, including the Windows SDK and
   **C++ CMake tools for Windows**.
2. Open PowerShell. If you've already downloaded and extracted the source code,
   open PowerShell in the folder containing `build.ps1` and skip the `gh repo clone`
   and `cd` lines.

   ```powershell
   gh auth login
   gh repo clone DrunkMunki/ASA-Teleport
   cd ASA-Teleport
   .\build.ps1
   ```

3. The script downloads the AsaApi 2.11 development files, builds the x64 DLL,
   runs the configuration tests and **creates** `dist\AsaTeleport.zip` locally.
   This folder isn't part of the GitHub source. Use your new ZIP in
   [the installation steps](#install-on-a-server) in place of the release download.

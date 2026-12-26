# ASA-Teleport

Give players on your **ARK: Survival Ascended** server a way to get unstuck.
They type `/tp` in chat to travel to one spot you choose, or `/loc` to see
their current coordinates. Players don't need a client mod or admin rights.

**[Download the latest release](https://github.com/DrunkMunki/ASA-Teleport/releases/latest)** ·
[Install](#install-on-a-server) · [Map suggestions](#suggested-destinations-by-map) ·
[Reload via RCON](#reload-via-rcon-without-restarting) · [Build from source](#build-from-source)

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

1. Pick a [suggested destination for your map](#suggested-destinations-by-map)
   or measure your own. To measure a spot, stand there on foot and type `/loc`
   in chat. Write down X, Y and Z, including any minus signs.
2. Back up `ArkApi\Plugins\AsaTeleport\config.json`, then open it and replace
   the three numbers under `coordinate`. Leave the numbers unquoted. Here's a
   complete example for **The Island (Red Obelisk)**:

   ```json
   {
     "sender": "Server",
     "teleport": "/tp",
     "location": "/loc",
     "coordinate": {
       "x": -260179.628,
       "y": 239826.552,
       "z": -11217.032
     }
   }
   ```

3. Save the file. If the server is running, [reload via RCON](#reload-via-rcon-without-restarting)
   or restart it. If it's stopped, start it with access limited to testers.
4. From another spot, type `/tp` and then `/loc` to verify where you landed.
   Check the ground and surroundings before opening the server to players.

`sender` is the name shown beside chat replies. You can rename the commands
using `teleport` and `location`. Use two different slash commands that don't
conflict with other plugins. Names are case-insensitive. Reload after edits.
If neither command works, check the AsaApi log for config or loading errors.

## Suggested destinations by map

Choose **one** destination for each server. Copy the entire `{ ... }` block
for your map and replace the object after `"coordinate":` in `config.json`.
Keep the `"coordinate":` key. The plugin doesn't switch destinations automatically.

These are suggested starting points, not verified safe landings. Test on your
server, especially if you use map mods or have structures near the destination.

### The Island — Red Obelisk

```json
{ "x": -260179.628, "y": 239826.552, "z": -11217.032 }
```

### Ragnarok — Red Obelisk

```json
{ "x": 468215.106, "y": -196546.169, "z": -14212.418 }
```

### Scorched Earth — Red Obelisk

```json
{ "x": -85795.582, "y": 168498.533, "z": -16258.136 }
```

### The Center — Blue Obelisk

```json
{ "x": 250959.679, "y": 194154.079, "z": -8820.995 }
```

### Extinction — City Center

```json
{ "x": 40551.987, "y": -44330.075, "z": -23872.288 }
```

### Aberration — Red Obelisk (Surface)

> [!CAUTION]
> The surface can be lethal during daylight. For a `/tp` destination players
> can use at any time, choose an underground spot with `/loc` instead.

```json
{ "x": -238443.751, "y": 247172.954, "z": 53680.120 }
```

### Astraeos — Green Statue

```json
{ "x": -546313.217, "y": -240049.880, "z": 30629.622 }
```

### Valguero — Red Obelisk

```json
{ "x": -267163.062, "y": 214529.736, "z": -213.338 }
```

### Lost Colony — City Center

```json
{ "x": 213955.255, "y": -254136.024, "z": -9431.957 }
```

## Reload via RCON without restarting

AsaTeleport reads `config.json` when it loads. After saving your new XYZ
values, connect your RCON client to the **server you edited**. Send these
commands one at a time in RCON, not in player chat. `/tp` and `/loc` are
unavailable between commands.

1. Unload the current plugin:

   ```text
   plugins.unload AsaTeleport
   ```

2. Wait for `Successfully unloaded plugin`, then load it again:

   ```text
   plugins.load AsaTeleport
   ```

3. Once RCON replies `Successfully loaded plugin`, test `/tp` and `/loc` in chat.

If loading fails, check the RCON error and AsaApi log. Fix `config.json` or
restore your backup, then run `plugins.load AsaTeleport` again.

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

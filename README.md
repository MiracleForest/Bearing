# Bearing

[![Build](https://github.com/MiracleForest/Bearing/actions/workflows/build.yml/badge.svg)](https://github.com/MiracleForest/Bearing/actions/workflows/build.yml)
[![License](https://img.shields.io/github/license/MiracleForest/Bearing)](COPYING.LESSER)

Bearing adds rotational power, gears, machines and moving contraptions to Minecraft Bedrock Edition, for dedicated servers and single-player worlds.

> [!NOTE]
> Bearing is in early development. Bedrock limits are listed in [docs/SPEC.md](docs/SPEC.md) §8.

## Install

Choose the Windows x64 build for your Minecraft version and side. Use [LeviLauncher](https://github.com/LiteLDev/LeviLauncher) for the client. The DLLs are not interchangeable.

| Minecraft | LeviLamina build target | Variant | Dedicated server | Client |
| --- | --- | --- | --- | --- |
| 1.26.60 | 26.60.14 | `26_60` (default) | `mods/Bearing/` | `mods/Bearing/` |
| 1.26.51 | 26.51.7 | `26_51` | `plugins/Bearing/` | `mods/Bearing/` |

[lip](https://github.com/LiteLDev/lip) 0.40.0 or later selects the side automatically:

```sh
lip install github.com/MiracleForest/Bearing         # 1.26.60
lip install github.com/MiracleForest/Bearing#26_51   # 1.26.51
```

For a manual install, download `bearing-<server|client>-win-x64-ll<26.60|26.51>.zip` from the
[releases](https://github.com/MiracleForest/Bearing/releases) and extract **into** the folder in
the table. `manifest.json`, `Bearing.dll` and `guide/` should sit directly inside `Bearing/`.
When upgrading a 1.26.51 server, back up your world and copy `plugins/Bearing/config/` to
`mods/Bearing/config/`. Install the new server build; do not reuse the old DLL.

## Commands

| Command | Who | What it does |
| --- | --- | --- |
| `/bearing reload` | Operators, console | Reloads the configuration and translations. |
| `/bearing selftest ["glob"]` | Operators, console | Runs the in-game selftests. |
| `/bearing config [section]` | Everyone (changes: operators) | Opens the configuration screen (a form without the client mod). |
| `/bearing guide [id]` | Everyone (client mod) | Opens Guide. |
| `/bearing debuginfo` | Everyone | Prints the debug information. |

All commands are listed in [docs/SPEC.md](docs/SPEC.md) §6.

## Configuration

Settings live in `config/*.json` inside the mod folder (`plugins/Bearing/` or `mods/Bearing/`). Each file is created with defaults on first start.

| File | Setting | Default | Meaning |
| --- | --- | --- | --- |
| `mod.json` | `language` | `en_US` | Language of server messages when a player's own language has no translation. |
| | `usePlayerLocale` | `true` | Use each player's game language when a translation exists. |
| | `requireResourcePack` | `true` | Dedicated server: players must accept the resource pack to join. |

## Contributing

See [CONTRIBUTING.md](CONTRIBUTING.md). [AGENTS.md](AGENTS.md) is the developer guide.

## License

[LGPL-3.0-or-later](COPYING.LESSER). See [NOTICE](NOTICE) for third-party notices and [LICENSES/](LICENSES) for their licence texts.

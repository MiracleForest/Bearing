# Contributing to Bearing

Thanks for helping! Bug reports, ideas and pull requests are all welcome.

## Reporting bugs and requesting features

Use the [issue templates](https://github.com/MiracleForest/Bearing/issues/new/choose). For bugs, include:

- the Bearing version;
- the LeviLamina version;
- the Minecraft version;
- whether it happens on a dedicated server, in a local world, or with a vanilla client;
- steps to reproduce;
- the relevant part of the server console or `logs/latest.log`.

## Development setup

See [Development](#development) below. [AGENTS.md](AGENTS.md) is the developer guide. It covers the layout of the code, the feature units and the contracts between them, the registration macros and the rules for working with Bedrock internals. Please read it before changing anything under `src/`.

## Pull requests

1. Fork the repository and create a branch from `main`.
2. Keep each pull request focused on one change. Describe what it does and how you tested it.
3. Follow the existing style: C++20, the provided `.clang-format` and `.editorconfig`, English in code and comments.
4. User-facing text goes through `br::tr` / `br::trFor` / `br::client::ctr` with entries in **both** `assets/lang/en_US/` and `assets/lang/zh_CN/`.
5. Logic in `src/core` must stay free of game headers and come with unit tests in `tests/`:
   `xmake build -y br-tests; xmake run br-tests`.
6. Gameplay changes come with selftests (`BR_REGISTER_SELFTEST`) and an end-to-end scenario in [tools/e2e](tools/e2e/README.md). Run the relevant scenarios, and `tools/e2e/server/run.ps1 -Scenario full` for anything that touches shared code.
7. Both platforms must build on both supported lines (commands below). CI must pass before a pull request is merged.
8. Code adapted from third-party sources must come only from the sources and versions listed in [NOTICE](NOTICE) and keep that attribution; keep `LICENSES/` current. The assets of those projects (textures, models, sounds and all language text, including scene text and translations) are All Rights Reserved: never copy or closely paraphrase them, write original text.

Commit messages use the imperative mood ("Add the biome search cooldown", not "Added …"). Update [CHANGELOG.md](CHANGELOG.md) under *Unreleased* for user-visible changes.

## Development

### Building

You need Windows x64, [xmake](https://xmake.io), Visual Studio Build Tools with MSVC 14.4x or newer, and LLVM (`clang-cl`).

```powershell
git config --global core.longpaths true
pwsh tools/build.ps1 -Target all -Tests                         # 1.26.60 (LeviLamina 26.60.14)
pwsh tools/build.ps1 -Target all -Tests -LeviLamina 26.51.7    # 1.26.51
pwsh tools/build.ps1 -Target client                             # one side only
```

The script selects `locks/26_60.lock` or `locks/26_51.lock` as the local `xmake-requires.lock`
and configures `--target_type=server|client` and `--levilamina=<version>`. Each lock covers both
sides. Keep the two lines separate when refreshing dependencies. Intermediate directories are
isolated; `bin/server/Bearing/` and `bin/client/Bearing/` contain the last build of each side.
The mod version comes from the latest `v*` git tag.

Keep game API differences in `src/game/LlCompat.*` where possible. `BR_LL_VERSION` is `2660`
or `2651` in the mod. After changing shared game adapters, run the `kinetics`, `contraption` and
`guide` scenarios on both sides and the server `full` scenario on each line.

### Tests

- Unit tests (`src/core`): `xmake build -y br-tests; xmake run br-tests`.
- In-game selftests: `/bearing selftest ["glob"]` (operator or server console).
- End-to-end: [tools/e2e](tools/e2e/README.md) runs the real server and client, headless through [Be.D.D.](https://github.com/LiteLDev/BeDD). A `showcase` client scenario re-shoots the screenshots and videos in `docs/showcase/` (listed in `showcase.json` for the LeviMC Mods gallery); encode its PNGs and frames with ffmpeg (webp for images, mp4 + animated webp for clips).

### How it works

- [AGENTS.md](AGENTS.md) is the developer guide: the layout of the code, the feature units and the contracts between them, the registration macros and the rules for working with Bedrock internals. Please read it before changing anything under `src/`.
- [docs/SPEC.md](docs/SPEC.md) describes the behaviour Bearing implements (blocks, items, mechanics, every screen, configuration, commands, strings).
- Third-party code and its licences are listed in [NOTICE](NOTICE); no third-party assets are used. Bearing's textures are original pixel art drawn by `tools/textures/*.ps1`.

### Maintainers

[@futrime (Zijian Zhang)](https://github.com/futrime)

## Releasing (maintainers)

1. In [CHANGELOG.md](CHANGELOG.md), move the *Unreleased* entries under a new `## [x.y.z] - YYYY-MM-DD` section and update the links at the bottom. Set `version` in [lip.toml](lip.toml) to `x.y.z`.
2. Merge that into `main`. Then run every server and client e2e scenario against `main`.
3. Tag the merge commit `vx.y.z` and push the tag. The *Release* workflow:
   - builds both platforms and runs the unit tests for both lines;
   - checks that the mod manifest and `lip.toml` carry the tag's version;
   - publishes four `bearing-<server|client>-win-x64-ll<26.60|26.51>.zip` archives with `manifest.json` at the root and the corresponding CHANGELOG section as release notes.

## License

By contributing you agree that your contributions are licensed under the [LGPL-3.0-or-later](COPYING.LESSER), the license of this project.

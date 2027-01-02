# Co-op launcher edition (2026-12-29)

`build-launcher.ps1 -StoryCoop` defines STORY_COOP_EDITION and writes to
build/launcher-story-coop. ReleaseClient.Repository is then the fork, so game list,
download, repair and self-update never read upstream releases. GameChannels.Only
fixes the track to story-coop, hides the channel picker and the Stable row, and
overrides an older saved choice. The default build is unchanged. Known issues,
issue forms and the optional texture pack always use UpstreamRepository;
ValidateDownloadUrl accepts only textures-v releases there. Game updates preserve
the installed launcher, so the edition stays in place. The fork has no launcher
releases, therefore no self-update or launcher repair is offered.
`package-release.py --story-coop-launcher` bundles this edition explicitly.
Checks: launcher_story_coop.cs plus downloads, textures, news and maintenance.
Native Mac/Linux builds do not define the symbol.

F8 problem reports: [folder, copy and privacy](crash-evidence.md#co-op-problem-reports).

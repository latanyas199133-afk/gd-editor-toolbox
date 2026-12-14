# Editor Toolbox v0.4.0

Editor Toolbox is a separate Geode mod for Geometry Dash 2.2081. Open its **TOOLBOX** button in the level editor to browse 54 tools across Selection, Placement, Triggers, Visuals, and Workflow. The redesigned panel has category tabs, search, paginated tool cards, and clear READY/SOON labels.

This version implements 34 tools, including quick platform, stairs, spike-run, and tunnel builders; Group ID search-and-select; object-type inventory; a trigger target-group audit; a color-channel inventory; and expanded Trigger Guide explanations. Selection and placement tools also include alignment, distribution, transforms, grid snapping, and nudging. The remaining 20 catalog entries are clearly marked as planned rather than pretending to work.

## Install

Open the latest successful **Build Android64 Geode mod** run under **Actions**, download its `android64-geode-mod` artifact, and install the `.geode` file from that ZIP with Geode. Do not rename a source ZIP to `.geode`.

## Build

This project targets Geometry Dash 2.2081 and Geode 5.11.2:

```sh
geode build -p android64
```

# Editor Toolbox v0.2.1

Editor Toolbox is a separate Geode mod for Geometry Dash 2.2081. Open its **TOOLBOX** button in the level editor to browse 50 tools across Selection, Placement, Triggers, Visuals, and Workflow. The redesigned panel has category tabs, search, paginated tool cards, and clear READY/SOON labels.

This version implements 26 tools: selection count, six alignment actions, two distribution actions, rotation and scale actions, horizontal/vertical flipping, grid snapping and nudging, level object count, Group ID inventory, selection bounds, and Trigger Guide explanations for ten common triggers. The remaining 24 entries are clearly marked as planned rather than pretending to work.

## Install

Open the latest successful **Build Android64 Geode mod** run under **Actions**, download its `android64-geode-mod` artifact, and install the `.geode` file from that ZIP with Geode. Do not rename a source ZIP to `.geode`.

## Build

This project targets Geometry Dash 2.2081 and Geode 5.11.2:

```sh
geode build -p android64
```

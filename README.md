# Editor Toolbox v0.1.0

Editor Toolbox is a separate Geode mod for Geometry Dash 2.2081. Open its **TOOLS** button in the level editor to browse 50 tools across Selection, Placement, Triggers, Visuals, and Workflow. The catalog is searchable within each category.

The first release implements 18 tools: selection count, six alignment actions, two distribution actions, rotation and scale actions, horizontal/vertical flipping, and Trigger Guide explanations for ten common triggers. The remaining 32 entries are clearly marked as planned rather than pretending to work.

## Install

Open the latest successful **Build Android64 Geode mod** run under **Actions**, download its `android64-geode-mod` artifact, and install the `.geode` file from that ZIP with Geode. Do not rename a source ZIP to `.geode`.

## Build

This project targets Geometry Dash 2.2081 and Geode 5.11.2:

```sh
geode build -p android64
```

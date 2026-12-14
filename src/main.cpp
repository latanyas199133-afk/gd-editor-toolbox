#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/SetupTriggerPopup.hpp>
#include <Geode/ui/TextInput.hpp>
#include <algorithm>
#include <array>
#include <charconv>
#include <cctype>
#include <cmath>
#include <limits>
#include <set>
#include <string>
#include <system_error>
#include <unordered_map>
#include <vector>

using namespace geode::prelude;

namespace editor_toolbox {
    enum class Category {
        Selection,
        Placement,
        Triggers,
        Visuals,
        Workflow
    };

    enum class Action {
        Planned,
        SelectionCount,
        AlignLeft,
        AlignCenterX,
        AlignRight,
        AlignBottom,
        AlignCenterY,
        AlignTop,
        DistributeHorizontal,
        DistributeVertical,
        ResetRotation,
        RotateClockwise,
        RotateCounterclockwise,
        ScaleUp,
        ScaleDown,
        ResetScale,
        FlipHorizontal,
        FlipVertical,
        TriggerGuide,
        SnapToGrid,
        NudgeLeft,
        NudgeRight,
        NudgeUp,
        NudgeDown,
        LevelObjectCount,
        GroupInventory,
        SelectionBounds,
        GroupAudit,
        ColorChannelAudit,
        BuildPlatform,
        BuildStairs,
        BuildSpikeRun,
        BuildTunnel,
        GroupFinder,
        ObjectTypeInventory,
        MiniMap
    };

    struct Tool {
        Category category;
        char const* name;
        char const* description;
        Action action;
    };

    constexpr char const* CATEGORY_NAMES[] = {
        "SELECTION", "PLACEMENT", "TRIGGERS", "VISUALS", "WORKFLOW"
    };

    constexpr std::array<Tool, 54> TOOLS = {{
        {Category::Selection, "Selection Count", "Count the currently selected objects.", Action::SelectionCount},
        {Category::Selection, "Align Left", "Align selected object centers to the leftmost object's X position.", Action::AlignLeft},
        {Category::Selection, "Align Center X", "Align selected object centers to the midpoint of the selection.", Action::AlignCenterX},
        {Category::Selection, "Align Right", "Align selected object centers to the rightmost object's X position.", Action::AlignRight},
        {Category::Selection, "Align Bottom", "Align selected object centers to the lowest object's Y position.", Action::AlignBottom},
        {Category::Selection, "Align Center Y", "Align selected object centers to the midpoint of the selection.", Action::AlignCenterY},
        {Category::Selection, "Align Top", "Align selected object centers to the highest object's Y position.", Action::AlignTop},
        {Category::Selection, "Distribute Horizontally", "Space selected object centers evenly between the leftmost and rightmost objects.", Action::DistributeHorizontal},
        {Category::Selection, "Distribute Vertically", "Space selected object centers evenly between the lowest and highest objects.", Action::DistributeVertical},
        {Category::Selection, "Reset Rotation", "Set the selected objects' rotation to zero.", Action::ResetRotation},

        {Category::Placement, "Rotate +90", "Rotate every selected object clockwise by 90 degrees.", Action::RotateClockwise},
        {Category::Placement, "Rotate -90", "Rotate every selected object counterclockwise by 90 degrees.", Action::RotateCounterclockwise},
        {Category::Placement, "Scale Up 10%", "Increase the selected objects' scale by 10%.", Action::ScaleUp},
        {Category::Placement, "Scale Down 10%", "Decrease the selected objects' scale by 10%.", Action::ScaleDown},
        {Category::Placement, "Reset Scale", "Reset selected object scales to their default size.", Action::ResetScale},
        {Category::Placement, "Flip Horizontally", "Flip the selected objects horizontally.", Action::FlipHorizontal},
        {Category::Placement, "Flip Vertically", "Flip the selected objects vertically.", Action::FlipVertical},
        {Category::Placement, "Snap to Grid", "Snap selected objects to the editor grid.", Action::SnapToGrid},
        {Category::Placement, "Nudge Left", "Move selected objects one grid cell to the left.", Action::NudgeLeft},
        {Category::Placement, "Nudge Right", "Move selected objects one grid cell to the right.", Action::NudgeRight},
        {Category::Placement, "Build Platform", "Place a short, straight platform near the current editor view.", Action::BuildPlatform},
        {Category::Placement, "Build Stairs", "Place a short staircase near the current editor view.", Action::BuildStairs},
        {Category::Placement, "Build Spike Run", "Place a simple block-and-spike pattern near the current editor view.", Action::BuildSpikeRun},
        {Category::Placement, "Build Tunnel", "Place a short tunnel pattern near the current editor view.", Action::BuildTunnel},

        {Category::Triggers, "Trigger Guide", "Explain common trigger settings in their setup popups.", Action::TriggerGuide},
        {Category::Triggers, "Group ID Finder", "Find and select objects that use a chosen Group ID.", Action::GroupFinder},
        {Category::Triggers, "Group Names", "Assign readable names to Group IDs.", Action::Planned},
        {Category::Triggers, "Group Usage Audit", "Find trigger target groups with no objects assigned to them.", Action::GroupAudit},
        {Category::Triggers, "Trigger Chain Map", "Show which trigger groups activate other trigger groups.", Action::Planned},
        {Category::Triggers, "Trigger Timing Ruler", "Compare trigger delays and durations in a section.", Action::Planned},
        {Category::Triggers, "Color Channel Audit", "List color channels currently used by level objects.", Action::ColorChannelAudit},
        {Category::Triggers, "Spawn Setup Checker", "Check common Spawn trigger configuration mistakes.", Action::Planned},
        {Category::Triggers, "Easing Reference", "Explain easing choices and their motion curves.", Action::Planned},
        {Category::Triggers, "Trigger Presets", "Save and insert reusable trigger configurations.", Action::Planned},

        {Category::Visuals, "Z-Layer Visualizer", "Color-code objects by editor Z layer.", Action::Planned},
        {Category::Visuals, "Collision Preview", "Preview object hitboxes while editing.", Action::Planned},
        {Category::Visuals, "Contrast Checker", "Flag gameplay objects that may blend into the background.", Action::Planned},
        {Category::Visuals, "Decoration Hide Mode", "Temporarily hide or dim decoration while building gameplay.", Action::Planned},
        {Category::Visuals, "Overlap Detector", "Highlight overlapping objects in a chosen area.", Action::Planned},
        {Category::Visuals, "Object Bounds", "Show object bounds to help inspect spacing.", Action::Planned},
        {Category::Visuals, "Color Channel Preview", "Preview a selected color channel across the level.", Action::Planned},
        {Category::Visuals, "Low Detail Preview", "Preview the level with low-detail settings enabled.", Action::Planned},
        {Category::Visuals, "Section Density Map", "Highlight areas with especially dense decoration.", Action::Planned},
        {Category::Visuals, "Editor Minimap", "Navigate the full level from a compact overview.", Action::MiniMap},

        {Category::Workflow, "Level Object Count", "Count all objects in the open level.", Action::LevelObjectCount},
        {Category::Triggers, "Group Inventory", "List Group IDs and how many objects use each one.", Action::GroupInventory},
        {Category::Workflow, "Selection Bounds", "Show the selected objects' horizontal and vertical bounds.", Action::SelectionBounds},
        {Category::Placement, "Nudge Up", "Move selected objects one grid cell upward.", Action::NudgeUp},
        {Category::Placement, "Nudge Down", "Move selected objects one grid cell downward.", Action::NudgeDown},
        {Category::Workflow, "Object Search", "Find objects by type or selected properties.", Action::Planned},
        {Category::Workflow, "Selection Property Editor", "Edit a shared property across selected objects.", Action::Planned},
        {Category::Workflow, "Section Exporter", "Save part of a level for reuse in another level.", Action::Planned},
        {Category::Workflow, "Playtest Path Overlay", "Show the player's path from the latest test run.", Action::Planned},
        {Category::Workflow, "Object Type Inventory", "Count objects by their Geometry Dash object ID.", Action::ObjectTypeInventory},
    }};

    struct TriggerHelp {
        int objectID;
        char const* title;
        char const* description;
    };

    constexpr TriggerHelp TRIGGER_HELP[] = {
        {899, "COLOR TRIGGER", "Changes a color channel.\n\nColor ID chooses the channel. Color sets the new color. Duration controls how long the transition takes. Blending mixes the channel color with objects underneath."},
        {901, "MOVE TRIGGER", "Moves objects assigned to a group.\n\nTarget Group ID chooses which objects move. Move X and Move Y set the distance. Duration controls how long movement takes. Easing changes how it accelerates or slows down."},
        {1006, "PULSE TRIGGER", "Temporarily changes a color channel, then returns it.\n\nColor ID chooses the channel. Color or HSV sets the pulse. Fade In, Hold, and Fade Out control its timing."},
        {1007, "ALPHA TRIGGER", "Fades a group of objects in or out.\n\nTarget Group ID chooses the objects. Opacity sets visibility (0 is invisible, 1 is fully visible). Duration controls the fade time."},
        {1049, "TOGGLE TRIGGER", "Turns a group of objects on or off.\n\nTarget Group ID chooses the objects. Activate shows or enables the group; Deactivate hides or disables it."},
        {1268, "SPAWN TRIGGER", "Runs triggers assigned to a group.\n\nTarget Group ID chooses which triggers to run. Delay waits before running them. Spawn Triggered allows another Spawn trigger to activate this one."},
        {1346, "ROTATE TRIGGER", "Rotates objects assigned to a group.\n\nTarget Group ID chooses the objects. Degrees sets the amount and direction of rotation. Duration controls how long it takes."},
        {1347, "FOLLOW TRIGGER", "Makes one group follow another.\n\nTarget Group ID chooses the follower. Follow Group ID chooses its target. X/Y Offset adjusts the spacing."},
        {1520, "SHAKE TRIGGER", "Shakes the screen when activated.\n\nStrength controls movement distance. Interval controls how often direction changes. Duration controls how long the shake lasts."},
        {2067, "SCALE TRIGGER", "Changes the size of objects assigned to a group.\n\nTarget Group ID chooses the objects. Scale sets the final size (1 is original size). Duration controls how long resizing takes."},
        {747, "TELEPORT TRIGGER", "Moves a target group to a destination group.\n\nTarget Group ID chooses the objects to move. The destination is determined by the teleport target object. Use matching group IDs to connect the two."},
        {1595, "TOUCH TRIGGER", "Activates when the player touches it.\n\nTarget Group ID chooses the group of triggers or objects to activate. Place it where the player can reach it, and test the level to confirm the trigger chain."},
        {1616, "STOP TRIGGER", "Stops active trigger actions affecting a target group.\n\nTarget Group ID chooses the group whose active movement or effects should stop. It only affects actions that are currently running."},
    };

    constexpr int categoryIndex(Category category) {
        return static_cast<int>(category);
    }

    Tool const& getTool(int index) {
        return TOOLS.at(static_cast<size_t>(index));
    }

    TriggerHelp const* getTriggerHelp(int objectID) {
        for (auto const& entry : TRIGGER_HELP) {
            if (entry.objectID == objectID) return &entry;
        }
        return nullptr;
    }

    std::vector<GameObject*> selectedObjects(EditorUI* editor) {
        std::vector<GameObject*> objects;
        auto selection = editor->getSelectedObjects();
        if (!selection) return objects;

        for (unsigned int i = 0; i < selection->count(); ++i) {
            if (auto object = typeinfo_cast<GameObject*>(selection->objectAtIndex(i))) {
                objects.push_back(object);
            }
        }
        return objects;
    }

    char const* actionName(Action action) {
        switch (action) {
            case Action::SelectionCount: return "Selection Count";
            case Action::AlignLeft: return "Align Left";
            case Action::AlignCenterX: return "Align Center X";
            case Action::AlignRight: return "Align Right";
            case Action::AlignBottom: return "Align Bottom";
            case Action::AlignCenterY: return "Align Center Y";
            case Action::AlignTop: return "Align Top";
            case Action::DistributeHorizontal: return "Distribute Horizontally";
            case Action::DistributeVertical: return "Distribute Vertically";
            case Action::ResetRotation: return "Reset Rotation";
            case Action::RotateClockwise: return "Rotate +90";
            case Action::RotateCounterclockwise: return "Rotate -90";
            case Action::ScaleUp: return "Scale Up 10%";
            case Action::ScaleDown: return "Scale Down 10%";
            case Action::ResetScale: return "Reset Scale";
            case Action::FlipHorizontal: return "Flip Horizontally";
            case Action::FlipVertical: return "Flip Vertically";
            case Action::TriggerGuide: return "Trigger Guide";
            case Action::SnapToGrid: return "Snap to Grid";
            case Action::NudgeLeft: return "Nudge Left";
            case Action::NudgeRight: return "Nudge Right";
            case Action::NudgeUp: return "Nudge Up";
            case Action::NudgeDown: return "Nudge Down";
            case Action::LevelObjectCount: return "Level Object Count";
            case Action::GroupInventory: return "Group Inventory";
            case Action::SelectionBounds: return "Selection Bounds";
            case Action::GroupAudit: return "Group Usage Audit";
            case Action::ColorChannelAudit: return "Color Channel Audit";
            case Action::BuildPlatform: return "Build Platform";
            case Action::BuildStairs: return "Build Stairs";
            case Action::BuildSpikeRun: return "Build Spike Run";
            case Action::BuildTunnel: return "Build Tunnel";
            case Action::GroupFinder: return "Group ID Finder";
            case Action::ObjectTypeInventory: return "Object Type Inventory";
            case Action::MiniMap: return "Editor Minimap";
            case Action::Planned: return "Planned";
        }
        return "Tool";
    }
}

class $modify(EditorToolboxEditorUI, EditorUI) {
    struct Fields {
        int category = 0;
        int page = 0;
        std::string searchQuery;
        geode::TextInput* searchInput = nullptr;
        geode::TextInput* groupSearchInput = nullptr;
        float mapMinX = 0.f;
        float mapMaxX = 0.f;
        float mapMinY = 0.f;
        float mapMaxY = 0.f;
    };

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto menu = CCMenu::create();
        menu->setID("editor-toolbox-open-menu"_spr);
        auto size = CCDirector::sharedDirector()->getWinSize();
        menu->setPosition({42.f, size.height - 42.f});
        menu->setZOrder(10000);

        auto launcher = CCLayerColor::create({45, 122, 171, 245}, 72.f, 24.f);
        auto label = CCLabelBMFont::create("TOOLBOX", "bigFont.fnt");
        label->setScale(.29f);
        label->setPosition({36.f, 12.f});
        launcher->addChild(label);
        auto button = CCMenuItemSpriteExtra::create(
            launcher, this, menu_selector(EditorToolboxEditorUI::openToolbox)
        );
        button->setID("editor-toolbox-open-button"_spr);
        menu->addChild(button);
        this->addChild(menu, 10000);
        return true;
    }

    void openToolbox(CCObject*) {
        m_fields->category = 0;
        m_fields->page = 0;
        m_fields->searchQuery.clear();
        refreshToolbox();
    }

    void refreshToolbox() {
        if (auto old = this->getChildByID("editor-toolbox-panel"_spr)) {
            old->removeFromParent();
        }

        auto size = CCDirector::sharedDirector()->getWinSize();
        auto panel = CCNode::create();
        panel->setID("editor-toolbox-panel"_spr);
        panel->setPosition({size.width * .5f, size.height * .5f});
        panel->setZOrder(10001);

        auto shadow = CCLayerColor::create({0, 0, 0, 125}, 414.f, 324.f);
        shadow->setPosition({-207.f, -164.f});
        panel->addChild(shadow);
        auto background = CCLayerColor::create({22, 27, 45, 250}, 410.f, 320.f);
        background->setPosition({-205.f, -158.f});
        panel->addChild(background);
        auto accent = CCLayerColor::create({80, 196, 255, 255}, 410.f, 4.f);
        accent->setPosition({-205.f, 158.f});
        panel->addChild(accent);

        auto title = CCLabelBMFont::create("EDITOR TOOLBOX", "bigFont.fnt");
        title->setScale(.55f);
        title->setAnchorPoint({0.f, .5f});
        title->setPosition({-184.f, 137.f});
        title->setColor({180, 226, 255});
        panel->addChild(title);
        auto subtitle = CCLabelBMFont::create("QUICK TOOLS FOR BUILDING BETTER LEVELS", "bigFont.fnt");
        subtitle->setScale(.24f);
        subtitle->setAnchorPoint({0.f, .5f});
        subtitle->setPosition({-184.f, 116.f});
        subtitle->setColor({158, 177, 205});
        panel->addChild(subtitle);

        auto categoryMenu = CCMenu::create();
        categoryMenu->setPosition({0.f, 85.f});
        for (int i = 0; i < 5; ++i) {
            auto selected = i == m_fields->category;
            auto tile = CCLayerColor::create(
                selected ? ccColor4B{55, 116, 166, 255} : ccColor4B{38, 48, 69, 255},
                72.f, 23.f
            );
            auto text = CCLabelBMFont::create(editor_toolbox::CATEGORY_NAMES[i], "bigFont.fnt");
            text->setScale(.235f);
            text->setPosition({36.f, 11.5f});
            text->setColor(selected ? ccColor3B{240, 249, 255} : ccColor3B{184, 197, 216});
            tile->addChild(text);
            auto item = CCMenuItemSpriteExtra::create(
                tile, this, menu_selector(EditorToolboxEditorUI::selectCategory)
            );
            item->setTag(i);
            item->setPosition({-157.f + i * 78.f, 0.f});
            categoryMenu->addChild(item);
        }
        panel->addChild(categoryMenu);

        auto searchBack = CCLayerColor::create({34, 42, 60, 255}, 294.f, 28.f);
        searchBack->setPosition({-184.f, 42.f});
        panel->addChild(searchBack);
        m_fields->searchInput = geode::TextInput::create(246.f, "Search tools in this category");
        m_fields->searchInput->setID("editor-toolbox-search-input"_spr);
        m_fields->searchInput->setCommonFilter(geode::CommonFilter::Any);
        m_fields->searchInput->setMaxCharCount(32);
        m_fields->searchInput->setPosition({-55.f, 56.f});
        panel->addChild(m_fields->searchInput);
        auto searchMenu = CCMenu::create();
        searchMenu->setPosition({157.f, 56.f});
        auto searchTile = CCLayerColor::create({58, 143, 191, 255}, 52.f, 26.f);
        auto findLabel = CCLabelBMFont::create("SEARCH", "bigFont.fnt");
        findLabel->setScale(.23f);
        findLabel->setPosition({26.f, 13.f});
        searchTile->addChild(findLabel);
        auto findButton = CCMenuItemSpriteExtra::create(
            searchTile, this, menu_selector(EditorToolboxEditorUI::applySearch)
        );
        searchMenu->addChild(findButton);
        panel->addChild(searchMenu);

        auto query = m_fields->searchQuery;
        std::transform(query.begin(), query.end(), query.begin(),
            [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
        std::vector<int> matches;
        int readyCount = 0;
        for (int i = 0; i < static_cast<int>(editor_toolbox::TOOLS.size()); ++i) {
            auto const& tool = editor_toolbox::getTool(i);
            if (editor_toolbox::categoryIndex(tool.category) != m_fields->category) continue;
            if (tool.action != editor_toolbox::Action::Planned) ++readyCount;
            auto name = std::string(tool.name);
            std::transform(name.begin(), name.end(), name.begin(),
                [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
            if (query.empty() || name.find(query) != std::string::npos) {
                matches.push_back(i);
            }
        }

        constexpr int TOOLS_PER_PAGE = 8;
        int pageCount = std::max(1, static_cast<int>((matches.size() + TOOLS_PER_PAGE - 1) / TOOLS_PER_PAGE));
        m_fields->page = std::clamp(m_fields->page, 0, pageCount - 1);
        auto summary = CCLabelBMFont::create(
            fmt::format("{} TOOLS  |  {} READY", matches.size(), readyCount).c_str(),
            "bigFont.fnt"
        );
        summary->setScale(.25f);
        summary->setAnchorPoint({0.f, .5f});
        summary->setPosition({-184.f, 27.f});
        summary->setColor({163, 183, 210});
        panel->addChild(summary);

        auto toolMenu = CCMenu::create();
        toolMenu->setPosition({0.f, 0.f});
        int firstTool = m_fields->page * TOOLS_PER_PAGE;
        for (int slot = 0; slot < TOOLS_PER_PAGE && firstTool + slot < static_cast<int>(matches.size()); ++slot) {
            int toolIndex = matches[firstTool + slot];
            auto const& tool = editor_toolbox::getTool(toolIndex);
            bool ready = tool.action != editor_toolbox::Action::Planned;
            auto tile = CCLayerColor::create(
                ready ? ccColor4B{38, 53, 71, 255} : ccColor4B{31, 39, 55, 255},
                184.f, 34.f
            );
            auto marker = CCLayerColor::create(
                ready ? ccColor4B{73, 208, 164, 255} : ccColor4B{96, 108, 128, 255},
                3.f, 34.f
            );
            tile->addChild(marker);
            auto label = CCLabelBMFont::create(tool.name, "bigFont.fnt");
            label->setScale(.285f);
            label->setAnchorPoint({0.f, .5f});
            label->setPosition({10.f, 17.f});
            label->setColor(ready ? ccColor3B{238, 245, 255} : ccColor3B{172, 183, 199});
            tile->addChild(label);
            auto badge = CCLabelBMFont::create(ready ? "READY" : "SOON", "bigFont.fnt");
            badge->setScale(.19f);
            badge->setAnchorPoint({1.f, .5f});
            badge->setPosition({176.f, 17.f});
            badge->setColor(ready ? ccColor3B{109, 230, 185} : ccColor3B{144, 156, 176});
            tile->addChild(badge);
            auto item = CCMenuItemSpriteExtra::create(
                tile, this, menu_selector(EditorToolboxEditorUI::selectTool)
            );
            item->setTag(toolIndex);
            item->setPosition({
                slot % 2 == 0 ? -96.f : 96.f,
                8.f - (slot / 2) * 38.f
            });
            toolMenu->addChild(item);
        }
        panel->addChild(toolMenu);

        auto footer = CCMenu::create();
        footer->setPosition({0.f, -143.f});
        auto addFooter = [this, footer](char const* text, SEL_MenuHandler callback, int tag, float x) {
            auto label = CCLabelBMFont::create(text, "bigFont.fnt");
            label->setScale(.27f);
            auto item = CCMenuItemSpriteExtra::create(label, this, callback);
            item->setTag(tag);
            item->setPosition({x, 0.f});
            footer->addChild(item);
        };
        addFooter("<", menu_selector(EditorToolboxEditorUI::changePage), -1, -82.f);
        addFooter(fmt::format("{}/{}", m_fields->page + 1, pageCount).c_str(),
            menu_selector(EditorToolboxEditorUI::changePage), 0, -45.f);
        addFooter("CLEAR SEARCH", menu_selector(EditorToolboxEditorUI::clearSearch), 0, 31.f);
        addFooter(">", menu_selector(EditorToolboxEditorUI::changePage), 1, 82.f);
        addFooter("CLOSE", menu_selector(EditorToolboxEditorUI::closeToolbox), 0, 167.f);
        panel->addChild(footer);

        this->addChild(panel, 10001);
    }

    void selectCategory(CCObject* sender) {
        m_fields->category = sender->getTag();
        m_fields->page = 0;
        m_fields->searchQuery.clear();
        refreshToolbox();
    }

    void applySearch(CCObject*) {
        if (!m_fields->searchInput) return;
        m_fields->searchQuery = m_fields->searchInput->getString().c_str();
        m_fields->page = 0;
        refreshToolbox();
    }

    void changePage(CCObject* sender) {
        m_fields->page += sender->getTag();
        refreshToolbox();
    }

    void clearSearch(CCObject*) {
        m_fields->searchQuery.clear();
        m_fields->page = 0;
        refreshToolbox();
    }

    void openMiniMap() {
        closeMiniMap(nullptr);
        auto allObjects = m_editorLayer->getAllObjects();
        if (!allObjects || allObjects->count() == 0) {
            FLAlertLayer::create("EDITOR MINIMAP", "This level has no objects to display yet.", "OK")->show();
            return;
        }

        bool hasObject = false;
        for (unsigned int i = 0; i < allObjects->count(); ++i) {
            auto object = typeinfo_cast<GameObject*>(allObjects->objectAtIndex(i));
            if (!object) continue;
            auto position = object->getPosition();
            if (!hasObject) {
                m_fields->mapMinX = m_fields->mapMaxX = position.x;
                m_fields->mapMinY = m_fields->mapMaxY = position.y;
                hasObject = true;
            } else {
                m_fields->mapMinX = std::min(m_fields->mapMinX, position.x);
                m_fields->mapMaxX = std::max(m_fields->mapMaxX, position.x);
                m_fields->mapMinY = std::min(m_fields->mapMinY, position.y);
                m_fields->mapMaxY = std::max(m_fields->mapMaxY, position.y);
            }
        }
        if (!hasObject) {
            FLAlertLayer::create("EDITOR MINIMAP", "No editor objects could be mapped.", "OK")->show();
            return;
        }
        if (m_fields->mapMaxX - m_fields->mapMinX < 1.f) {
            m_fields->mapMinX -= .5f;
            m_fields->mapMaxX += .5f;
        }
        if (m_fields->mapMaxY - m_fields->mapMinY < 1.f) {
            m_fields->mapMinY -= .5f;
            m_fields->mapMaxY += .5f;
        }

        auto size = CCDirector::sharedDirector()->getWinSize();
        auto panel = CCNode::create();
        panel->setID("editor-toolbox-minimap"_spr);
        panel->setPosition({size.width * .5f, size.height * .5f});
        panel->setZOrder(10002);

        auto shadow = CCLayerColor::create({0, 0, 0, 125}, 360.f, 240.f);
        shadow->setPosition({-180.f, -122.f});
        panel->addChild(shadow);
        auto background = CCLayerColor::create({22, 27, 45, 250}, 356.f, 236.f);
        background->setPosition({-178.f, -118.f});
        panel->addChild(background);
        auto accent = CCLayerColor::create({80, 196, 255, 255}, 356.f, 4.f);
        accent->setPosition({-178.f, 118.f});
        panel->addChild(accent);

        auto title = CCLabelBMFont::create("LEVEL MINIMAP", "bigFont.fnt");
        title->setScale(.5f);
        title->setAnchorPoint({0.f, .5f});
        title->setPosition({-158.f, 94.f});
        title->setColor({180, 226, 255});
        panel->addChild(title);
        auto stats = CCLabelBMFont::create(
            fmt::format("{} OBJECTS  |  CLICK A REGION TO JUMP", allObjects->count()).c_str(),
            "bigFont.fnt"
        );
        stats->setScale(.23f);
        stats->setAnchorPoint({0.f, .5f});
        stats->setPosition({-158.f, 73.f});
        stats->setColor({164, 184, 209});
        panel->addChild(stats);

        constexpr float MAP_WIDTH = 300.f;
        constexpr float MAP_HEIGHT = 104.f;
        constexpr float MAP_LEFT = -150.f;
        constexpr float MAP_BOTTOM = -54.f;
        float rangeX = std::max(1.f, m_fields->mapMaxX - m_fields->mapMinX);
        float rangeY = std::max(1.f, m_fields->mapMaxY - m_fields->mapMinY);
        auto map = CCLayerColor::create({13, 19, 32, 255}, MAP_WIDTH, MAP_HEIGHT);
        map->setPosition({MAP_LEFT, MAP_BOTTOM});
        panel->addChild(map);

        auto visible = CCDirector::sharedDirector()->getWinSize();
        auto viewA = m_editorLayer->convertToNodeSpace({0.f, 0.f});
        auto viewB = m_editorLayer->convertToNodeSpace({visible.width, visible.height});
        float viewMinX = std::clamp(std::min(viewA.x, viewB.x), m_fields->mapMinX, m_fields->mapMaxX);
        float viewMaxX = std::clamp(std::max(viewA.x, viewB.x), m_fields->mapMinX, m_fields->mapMaxX);
        float viewMinY = std::clamp(std::min(viewA.y, viewB.y), m_fields->mapMinY, m_fields->mapMaxY);
        float viewMaxY = std::clamp(std::max(viewA.y, viewB.y), m_fields->mapMinY, m_fields->mapMaxY);
        auto viewport = CCLayerColor::create(
            {65, 176, 229, 65},
            std::max(2.f, (viewMaxX - viewMinX) / rangeX * MAP_WIDTH),
            std::max(2.f, (viewMaxY - viewMinY) / rangeY * MAP_HEIGHT)
        );
        viewport->setPosition({
            (viewMinX - m_fields->mapMinX) / rangeX * MAP_WIDTH,
            (viewMinY - m_fields->mapMinY) / rangeY * MAP_HEIGHT
        });
        map->addChild(viewport);

        unsigned int stride = std::max(1u, allObjects->count() / 1200u);
        for (unsigned int i = 0; i < allObjects->count(); i += stride) {
            auto object = typeinfo_cast<GameObject*>(allObjects->objectAtIndex(i));
            if (!object) continue;
            auto position = object->getPosition();
            ccColor4B color = object->m_isTrigger ? ccColor4B{86, 222, 164, 255} :
                object->m_objectID == 8 ? ccColor4B{255, 103, 113, 255} :
                ccColor4B{129, 173, 222, 255};
            auto dot = CCLayerColor::create(color, 3.f, 3.f);
            dot->setPosition({
                MAP_LEFT + (position.x - m_fields->mapMinX) / rangeX * MAP_WIDTH - 1.5f,
                MAP_BOTTOM + (position.y - m_fields->mapMinY) / rangeY * MAP_HEIGHT - 1.5f
            });
            panel->addChild(dot);
        }

        auto mapMenu = CCMenu::create();
        mapMenu->setPosition({0.f, MAP_BOTTOM + MAP_HEIGHT * .5f});
        constexpr int COLUMNS = 8;
        constexpr int ROWS = 4;
        float cellWidth = MAP_WIDTH / COLUMNS;
        float cellHeight = MAP_HEIGHT / ROWS;
        for (int row = 0; row < ROWS; ++row) {
            for (int column = 0; column < COLUMNS; ++column) {
                auto tile = CCLayerColor::create({50, 105, 145, 35}, cellWidth, cellHeight);
                auto button = CCMenuItemSpriteExtra::create(
                    tile, this, menu_selector(EditorToolboxEditorUI::jumpToMinimapCell)
                );
                button->setTag(row * COLUMNS + column);
                button->setPosition({
                    -MAP_WIDTH * .5f + cellWidth * (column + .5f),
                    MAP_HEIGHT * .5f - cellHeight * (row + .5f)
                });
                mapMenu->addChild(button);
            }
        }
        panel->addChild(mapMenu);

        auto footer = CCMenu::create();
        footer->setPosition({0.f, -88.f});
        auto closeLabel = CCLabelBMFont::create("CLOSE", "bigFont.fnt");
        closeLabel->setScale(.32f);
        auto closeButton = CCMenuItemSpriteExtra::create(
            closeLabel, this, menu_selector(EditorToolboxEditorUI::closeMiniMap)
        );
        footer->addChild(closeButton);
        panel->addChild(footer);

        this->addChild(panel, 10002);
    }

    void jumpToMinimapCell(CCObject* sender) {
        auto allObjects = m_editorLayer->getAllObjects();
        if (!allObjects || allObjects->count() == 0) {
            FLAlertLayer::create("EDITOR MINIMAP", "No objects are available to navigate to.", "OK")->show();
            return;
        }

        constexpr int COLUMNS = 8;
        constexpr int ROWS = 4;
        int column = sender->getTag() % COLUMNS;
        int row = sender->getTag() / COLUMNS;
        float targetX = m_fields->mapMinX +
            (column + .5f) / COLUMNS * (m_fields->mapMaxX - m_fields->mapMinX);
        float targetY = m_fields->mapMaxY -
            (row + .5f) / ROWS * (m_fields->mapMaxY - m_fields->mapMinY);

        GameObject* nearest = nullptr;
        float nearestDistance = std::numeric_limits<float>::max();
        for (unsigned int i = 0; i < allObjects->count(); ++i) {
            auto object = typeinfo_cast<GameObject*>(allObjects->objectAtIndex(i));
            if (!object) continue;
            auto position = object->getPosition();
            float dx = position.x - targetX;
            float dy = position.y - targetY;
            float distance = dx * dx + dy * dy;
            if (distance < nearestDistance) {
                nearest = object;
                nearestDistance = distance;
            }
        }
        if (nearest) this->centerCameraOnObject(nearest);
    }

    void closeMiniMap(CCObject*) {
        if (auto panel = this->getChildByID("editor-toolbox-minimap"_spr)) {
            panel->removeFromParent();
        }
    }

    void openGroupFinder() {
        closeGroupFinder(nullptr);
        auto size = CCDirector::sharedDirector()->getWinSize();
        auto panel = CCNode::create();
        panel->setID("editor-toolbox-group-finder"_spr);
        panel->setPosition({size.width * .5f, size.height * .5f});
        panel->setZOrder(10002);

        auto backdrop = CCLayerColor::create({0, 0, 0, 150}, size.width, size.height);
        backdrop->setPosition({-size.width * .5f, -size.height * .5f});
        panel->addChild(backdrop);
        auto box = CCLayerColor::create({28, 35, 54, 255}, 290.f, 150.f);
        box->setPosition({-145.f, -75.f});
        panel->addChild(box);
        auto accent = CCLayerColor::create({80, 196, 255, 255}, 290.f, 3.f);
        accent->setPosition({-145.f, 75.f});
        panel->addChild(accent);

        auto title = CCLabelBMFont::create("FIND A GROUP", "bigFont.fnt");
        title->setScale(.48f);
        title->setPosition({0.f, 48.f});
        title->setColor({180, 226, 255});
        panel->addChild(title);
        auto hint = CCLabelBMFont::create("Enter a Group ID to select its objects.", "bigFont.fnt");
        hint->setScale(.28f);
        hint->setPosition({0.f, 24.f});
        hint->setColor({184, 197, 216});
        panel->addChild(hint);

        m_fields->groupSearchInput = geode::TextInput::create(140.f, "Group ID");
        m_fields->groupSearchInput->setID("editor-toolbox-group-input"_spr);
        m_fields->groupSearchInput->setCommonFilter(geode::CommonFilter::Any);
        m_fields->groupSearchInput->setMaxCharCount(6);
        m_fields->groupSearchInput->setPosition({0.f, -5.f});
        panel->addChild(m_fields->groupSearchInput);

        auto buttons = CCMenu::create();
        buttons->setPosition({0.f, -48.f});
        auto addButton = [this, buttons](char const* text, SEL_MenuHandler callback, float x) {
            auto label = CCLabelBMFont::create(text, "bigFont.fnt");
            label->setScale(.34f);
            auto button = CCMenuItemSpriteExtra::create(label, this, callback);
            button->setPosition({x, 0.f});
            buttons->addChild(button);
        };
        addButton("FIND", menu_selector(EditorToolboxEditorUI::searchGroup), -54.f);
        addButton("CANCEL", menu_selector(EditorToolboxEditorUI::closeGroupFinder), 54.f);
        panel->addChild(buttons);

        this->addChild(panel, 10002);
        m_fields->groupSearchInput->focus();
    }

    void closeGroupFinder(CCObject*) {
        if (m_fields->groupSearchInput) {
            m_fields->groupSearchInput->defocus();
            m_fields->groupSearchInput = nullptr;
        }
        if (auto panel = this->getChildByID("editor-toolbox-group-finder"_spr)) {
            panel->removeFromParent();
        }
    }

    void searchGroup(CCObject*) {
        if (!m_fields->groupSearchInput) return;
        auto input = m_fields->groupSearchInput->getString();
        std::string text = input.c_str();
        closeGroupFinder(nullptr);

        int groupID = 0;
        auto result = std::from_chars(text.data(), text.data() + text.size(), groupID);
        if (text.empty() || result.ec != std::errc{} ||
            result.ptr != text.data() + text.size() || groupID <= 0) {
            FLAlertLayer::create("GROUP ID FINDER", "Enter a positive whole-number Group ID.", "OK")->show();
            return;
        }

        auto matches = CCArray::create();
        auto allObjects = m_editorLayer->getAllObjects();
        if (allObjects) {
            for (unsigned int i = 0; i < allObjects->count(); ++i) {
                auto object = typeinfo_cast<GameObject*>(allObjects->objectAtIndex(i));
                if (!object || !object->m_groups) continue;
                for (int groupIndex = 0; groupIndex < object->m_groupCount; ++groupIndex) {
                    if ((*object->m_groups)[groupIndex] == groupID) {
                        matches->addObject(object);
                        break;
                    }
                }
            }
        }

        if (matches->count() == 0) {
            FLAlertLayer::create(
                "GROUP ID FINDER",
                fmt::format("No objects use Group ID {}.", groupID),
                "OK"
            )->show();
            return;
        }
        this->changeSelectedObjects(matches, false);
        this->centerCameraOnObject(static_cast<GameObject*>(matches->objectAtIndex(0)));
        FLAlertLayer::create(
            "GROUP ID FINDER",
            fmt::format("Selected {} object(s) using Group ID {}.", matches->count(), groupID),
            "OK"
        )->show();
    }

    void closeToolbox(CCObject*) {
        if (auto panel = this->getChildByID("editor-toolbox-panel"_spr)) {
            panel->removeFromParent();
        }
    }

    void selectTool(CCObject* sender) {
        int index = sender->getTag();
        auto const& tool = editor_toolbox::getTool(index);
        if (tool.action == editor_toolbox::Action::GroupFinder) {
            openGroupFinder();
            return;
        }
        if (tool.action == editor_toolbox::Action::MiniMap) {
            closeToolbox(nullptr);
            openMiniMap();
            return;
        }
        if (tool.action == editor_toolbox::Action::TriggerGuide) {
            FLAlertLayer::create(
                "TRIGGER GUIDE",
                "Open a supported trigger's edit popup and tap its INFO button for a plain-language explanation.\n\n"
                "Currently covered: Color, Move, Pulse, Alpha, Toggle, Spawn, Rotate, Follow, Shake, Scale, Teleport, Touch, and Stop.",
                "OK"
            )->show();
            return;
        }
        if (tool.action == editor_toolbox::Action::Planned) {
            FLAlertLayer::create(
                tool.name,
                fmt::format("{}\n\nThis tool is planned for a future update.", tool.description),
                "OK"
            )->show();
            return;
        }
        runTool(tool.action);
    }

    void runTool(editor_toolbox::Action action) {
        if (action == editor_toolbox::Action::BuildPlatform ||
            action == editor_toolbox::Action::BuildStairs ||
            action == editor_toolbox::Action::BuildSpikeRun ||
            action == editor_toolbox::Action::BuildTunnel) {
            buildPattern(action);
            return;
        }

        auto objects = editor_toolbox::selectedObjects(this);
        if (action == editor_toolbox::Action::SelectionCount) {
            FLAlertLayer::create(
                "SELECTION COUNT",
                fmt::format("{} object(s) selected.", objects.size()),
                "OK"
            )->show();
            return;
        }
        if (action == editor_toolbox::Action::LevelObjectCount) {
            auto allObjects = m_editorLayer->getAllObjects();
            FLAlertLayer::create(
                "LEVEL OBJECT COUNT",
                fmt::format("This level contains {} objects.", allObjects ? allObjects->count() : 0),
                "OK"
            )->show();
            return;
        }
        if (action == editor_toolbox::Action::ObjectTypeInventory) {
            std::unordered_map<int, int> objectCounts;
            auto allObjects = m_editorLayer->getAllObjects();
            if (allObjects) {
                for (unsigned int i = 0; i < allObjects->count(); ++i) {
                    if (auto object = typeinfo_cast<GameObject*>(allObjects->objectAtIndex(i))) {
                        ++objectCounts[object->m_objectID];
                    }
                }
            }
            std::vector<std::pair<int, int>> objectTypes(objectCounts.begin(), objectCounts.end());
            std::sort(objectTypes.begin(), objectTypes.end(), [](auto const& a, auto const& b) {
                return a.second != b.second ? a.second > b.second : a.first < b.first;
            });
            std::string report = fmt::format("{} object type(s) found.\nMost common types:\n\n",
                objectTypes.size());
            int shown = 0;
            for (auto const& [objectID, count] : objectTypes) {
                if (shown == 18) {
                    report += "\nRemaining types omitted.";
                    break;
                }
                report += fmt::format("Object {}: {} placed\n", objectID, count);
                ++shown;
            }
            if (objectTypes.empty()) report += "The level contains no objects.";
            FLAlertLayer::create("OBJECT TYPE INVENTORY", report, "OK")->show();
            return;
        }
        if (action == editor_toolbox::Action::GroupInventory) {
            std::unordered_map<int, int> groupCounts;
            auto allObjects = m_editorLayer->getAllObjects();
            if (allObjects) {
                for (unsigned int i = 0; i < allObjects->count(); ++i) {
                    auto object = typeinfo_cast<GameObject*>(allObjects->objectAtIndex(i));
                    if (!object || !object->m_groups) continue;
                    for (int groupIndex = 0; groupIndex < object->m_groupCount; ++groupIndex) {
                        int groupID = (*object->m_groups)[groupIndex];
                        if (groupID > 0) ++groupCounts[groupID];
                    }
                }
            }
            std::vector<std::pair<int, int>> groups(groupCounts.begin(), groupCounts.end());
            std::sort(groups.begin(), groups.end(), [](auto const& a, auto const& b) {
                return a.first < b.first;
            });
            std::string report = fmt::format("{} Group ID(s) are assigned to objects.\n\n",
                groups.size());
            int shown = 0;
            for (auto const& [groupID, count] : groups) {
                if (shown == 18) {
                    report += "\nMore groups omitted.";
                    break;
                }
                report += fmt::format("Group {}: {} object(s)\n", groupID, count);
                ++shown;
            }
            if (groups.empty()) report += "No Group IDs are assigned to objects.";
            FLAlertLayer::create("GROUP INVENTORY", report, "OK")->show();
            return;
        }
        if (action == editor_toolbox::Action::GroupAudit) {
            std::set<int> objectGroups;
            std::set<int> missingTargets;
            int triggerCount = 0;
            auto allObjects = m_editorLayer->getAllObjects();
            if (allObjects) {
                for (unsigned int i = 0; i < allObjects->count(); ++i) {
                    auto object = typeinfo_cast<GameObject*>(allObjects->objectAtIndex(i));
                    if (!object) continue;
                    if (object->m_groups) {
                        for (int groupIndex = 0; groupIndex < object->m_groupCount; ++groupIndex) {
                            int groupID = (*object->m_groups)[groupIndex];
                            if (groupID > 0) objectGroups.insert(groupID);
                        }
                    }
                }
                for (unsigned int i = 0; i < allObjects->count(); ++i) {
                    auto object = typeinfo_cast<GameObject*>(allObjects->objectAtIndex(i));
                    if (!object) continue;
                    if (auto trigger = typeinfo_cast<EffectGameObject*>(object)) {
                        int targetGroup = trigger->m_targetGroupID;
                        if (targetGroup > 0) {
                            ++triggerCount;
                            if (!objectGroups.count(targetGroup)) missingTargets.insert(targetGroup);
                        }
                    }
                }
            }

            std::string report = fmt::format("Scanned {} trigger target(s).\n\n",
                triggerCount);
            if (missingTargets.empty()) {
                report += "No target groups were missing from object assignments.";
            } else {
                report += fmt::format("{} target group(s) have no assigned objects:\n",
                    missingTargets.size());
                for (int groupID : missingTargets) {
                    report += fmt::format("Group {}\n", groupID);
                }
                report += "\nCheck these IDs before playtesting.";
            }
            FLAlertLayer::create("GROUP USAGE AUDIT", report, "OK")->show();
            return;
        }
        if (action == editor_toolbox::Action::ColorChannelAudit) {
            std::unordered_map<int, int> channelCounts;
            auto allObjects = m_editorLayer->getAllObjects();
            if (allObjects) {
                for (unsigned int i = 0; i < allObjects->count(); ++i) {
                    auto object = typeinfo_cast<GameObject*>(allObjects->objectAtIndex(i));
                    if (object && object->m_targetColor > 0) ++channelCounts[object->m_targetColor];
                }
            }
            std::vector<std::pair<int, int>> channels(channelCounts.begin(), channelCounts.end());
            std::sort(channels.begin(), channels.end());
            std::string report = fmt::format("{} non-default color channel(s) found.\n\n",
                channels.size());
            for (auto const& [channel, count] : channels) {
                report += fmt::format("Channel {}: {} object(s)\n", channel, count);
            }
            if (channels.empty()) report += "No non-default color channels were found.";
            FLAlertLayer::create("COLOR CHANNEL AUDIT", report, "OK")->show();
            return;
        }
        if (action == editor_toolbox::Action::SelectionBounds) {
            if (objects.empty()) {
                FLAlertLayer::create("SELECTION BOUNDS", "Select one or more objects first.", "OK")->show();
                return;
            }
            float minX = objects.front()->getPositionX();
            float maxX = minX;
            float minY = objects.front()->getPositionY();
            float maxY = minY;
            for (auto object : objects) {
                minX = std::min(minX, object->getPositionX());
                maxX = std::max(maxX, object->getPositionX());
                minY = std::min(minY, object->getPositionY());
                maxY = std::max(maxY, object->getPositionY());
            }
            FLAlertLayer::create(
                "SELECTION BOUNDS",
                fmt::format("X: {} to {}\nY: {} to {}", minX, maxX, minY, maxY),
                "OK"
            )->show();
            return;
        }
        if (objects.empty()) {
            FLAlertLayer::create("EDITOR TOOLBOX", "Select at least one object first.", "OK")->show();
            return;
        }

        auto minX = objects.front()->getPositionX();
        auto maxX = minX;
        auto minY = objects.front()->getPositionY();
        auto maxY = minY;
        for (auto object : objects) {
            auto position = object->getPosition();
            minX = std::min(minX, position.x);
            maxX = std::max(maxX, position.x);
            minY = std::min(minY, position.y);
            maxY = std::max(maxY, position.y);
        }

        switch (action) {
            case editor_toolbox::Action::AlignLeft:
            case editor_toolbox::Action::AlignCenterX:
            case editor_toolbox::Action::AlignRight: {
                float x = action == editor_toolbox::Action::AlignLeft ? minX :
                    action == editor_toolbox::Action::AlignRight ? maxX : (minX + maxX) * .5f;
                for (auto object : objects) this->moveObject(object, {x - object->getPositionX(), 0.f});
                break;
            }
            case editor_toolbox::Action::AlignBottom:
            case editor_toolbox::Action::AlignCenterY:
            case editor_toolbox::Action::AlignTop: {
                float y = action == editor_toolbox::Action::AlignBottom ? minY :
                    action == editor_toolbox::Action::AlignTop ? maxY : (minY + maxY) * .5f;
                for (auto object : objects) this->moveObject(object, {0.f, y - object->getPositionY()});
                break;
            }
            case editor_toolbox::Action::DistributeHorizontal:
            case editor_toolbox::Action::DistributeVertical: {
                bool horizontal = action == editor_toolbox::Action::DistributeHorizontal;
                std::sort(objects.begin(), objects.end(), [horizontal](GameObject* a, GameObject* b) {
                    return horizontal ? a->getPositionX() < b->getPositionX()
                                      : a->getPositionY() < b->getPositionY();
                });
                if (objects.size() < 3) {
                    FLAlertLayer::create("EDITOR TOOLBOX", "Select at least three objects to distribute them.", "OK")->show();
                    return;
                }
                float low = horizontal ? minX : minY;
                float high = horizontal ? maxX : maxY;
                float step = (high - low) / static_cast<float>(objects.size() - 1);
                for (size_t i = 1; i + 1 < objects.size(); ++i) {
                    auto object = objects[i];
                    if (horizontal) {
                        this->moveObject(object, {low + step * static_cast<float>(i) - object->getPositionX(), 0.f});
                    } else {
                        this->moveObject(object, {0.f, low + step * static_cast<float>(i) - object->getPositionY()});
                    }
                }
                break;
            }
            case editor_toolbox::Action::ResetRotation:
                for (auto object : objects) {
                    float rotation = object->getRotation();
                    if (std::abs(rotation) < .001f) continue;
                    auto singleObject = CCArray::create();
                    singleObject->addObject(object);
                    this->rotateObjects(singleObject, -rotation, object->getPosition());
                }
                break;
            case editor_toolbox::Action::RotateClockwise:
            case editor_toolbox::Action::RotateCounterclockwise: {
                auto selection = this->getSelectedObjects();
                auto pivot = this->getGroupCenter(selection, true);
                float angle = action == editor_toolbox::Action::RotateClockwise ? 90.f : -90.f;
                this->rotateObjects(selection, angle, pivot);
                break;
            }
            case editor_toolbox::Action::ScaleUp:
            case editor_toolbox::Action::ScaleDown: {
                auto selection = this->getSelectedObjects();
                auto pivot = this->getGroupCenter(selection, true);
                float factor = action == editor_toolbox::Action::ScaleUp ? 1.1f : .9f;
                this->scaleObjects(selection, factor, factor, pivot, ObjectScaleType::XY, false);
                break;
            }
            case editor_toolbox::Action::ResetScale:
                for (auto object : objects) object->setScale(1.f);
                break;
            case editor_toolbox::Action::FlipHorizontal:
                this->flipObjectsX(this->getSelectedObjects());
                break;
            case editor_toolbox::Action::FlipVertical:
                this->flipObjectsY(this->getSelectedObjects());
                break;
            case editor_toolbox::Action::SnapToGrid:
                for (auto object : objects) {
                    auto target = this->getGridSnappedPos(object->getPosition());
                    this->moveObject(object, target - object->getPosition());
                }
                break;
            case editor_toolbox::Action::NudgeLeft:
            case editor_toolbox::Action::NudgeRight:
            case editor_toolbox::Action::NudgeUp:
            case editor_toolbox::Action::NudgeDown: {
                cocos2d::CCPoint offset = action == editor_toolbox::Action::NudgeLeft ? cocos2d::CCPoint{-30.f, 0.f} :
                    action == editor_toolbox::Action::NudgeRight ? cocos2d::CCPoint{30.f, 0.f} :
                    action == editor_toolbox::Action::NudgeUp ? cocos2d::CCPoint{0.f, 30.f} :
                    cocos2d::CCPoint{0.f, -30.f};
                for (auto object : objects) {
                    auto target = this->getGridSnappedPos(object->getPosition() + offset);
                    this->moveObject(object, target - object->getPosition());
                }
                break;
            }
            case editor_toolbox::Action::LevelObjectCount:
            case editor_toolbox::Action::GroupInventory:
            case editor_toolbox::Action::GroupAudit:
            case editor_toolbox::Action::ColorChannelAudit:
            case editor_toolbox::Action::ObjectTypeInventory:
            case editor_toolbox::Action::GroupFinder:
            case editor_toolbox::Action::MiniMap:
            case editor_toolbox::Action::SelectionBounds:
            case editor_toolbox::Action::TriggerGuide:
            case editor_toolbox::Action::BuildPlatform:
            case editor_toolbox::Action::BuildStairs:
            case editor_toolbox::Action::BuildSpikeRun:
            case editor_toolbox::Action::BuildTunnel:
                break;
            case editor_toolbox::Action::Planned:
            case editor_toolbox::Action::SelectionCount:
                break;
        }

        FLAlertLayer::create(
            "EDITOR TOOLBOX",
            fmt::format("Applied {} to {} selected object(s).", editor_toolbox::actionName(action), objects.size()),
            "OK"
        )->show();
    }

    void buildPattern(editor_toolbox::Action pattern) {
        auto visible = CCDirector::sharedDirector()->getWinSize();
        auto anchor = m_editorLayer->convertToNodeSpace({
            visible.width * .5f, visible.height * .5f
        });
        anchor = this->getGridSnappedPos(anchor);
        float x0 = std::max(0.f, anchor.x - 105.f);
        float y0 = anchor.y - 30.f;
        int placed = 0;

        auto put = [this, &placed](int objectID, float x, float y) {
            if (this->createObject(objectID, {x, y})) ++placed;
        };
        switch (pattern) {
            case editor_toolbox::Action::BuildPlatform:
                for (int i = 0; i < 7; ++i) put(1, x0 + i * 30.f, y0);
                break;
            case editor_toolbox::Action::BuildStairs:
                for (int i = 0; i < 6; ++i) put(1, x0 + i * 30.f, y0 + i * 30.f);
                break;
            case editor_toolbox::Action::BuildSpikeRun:
                for (int i = 0; i < 7; ++i) {
                    put(1, x0 + i * 30.f, y0 - 30.f);
                    if (i == 1 || i == 3 || i == 5) put(8, x0 + i * 30.f, y0);
                }
                break;
            case editor_toolbox::Action::BuildTunnel:
                for (int i = 0; i < 7; ++i) {
                    put(1, x0 + i * 30.f, y0 - 30.f);
                    put(1, x0 + i * 30.f, y0 + 60.f);
                }
                break;
            default:
                return;
        }

        if (placed == 0) {
            FLAlertLayer::create("EDITOR TOOLBOX", "No objects were placed. Confirm that the level is editable.", "OK")->show();
            return;
        }
        FLAlertLayer::create(
            "EDITOR TOOLBOX",
            fmt::format("Placed {} objects. Inspect the pattern before saving; use Undo if needed.", placed),
            "OK"
        )->show();
    }
};

class $modify(EditorToolboxTriggerPopup, SetupTriggerPopup) {
    bool init(EffectGameObject* trigger, CCArray* triggers, float width, float height, int background) {
        if (!SetupTriggerPopup::init(trigger, triggers, width, height, background)) return false;
        if (trigger) {
            if (auto entry = editor_toolbox::getTriggerHelp(trigger->m_objectID)) {
                this->addHelpButton(entry->title, entry->description, 0.7f);
            }
        }
        return true;
    }
};

$on_mod(Loaded) {
    log::info("Editor Toolbox v0.5.0 loaded with {} catalog tools.", editor_toolbox::TOOLS.size());
}

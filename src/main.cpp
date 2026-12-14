#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/SetupTriggerPopup.hpp>
#include <Geode/ui/TextInput.hpp>
#include <algorithm>
#include <array>
#include <cctype>
#include <string>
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
        TriggerGuide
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

    constexpr std::array<Tool, 50> TOOLS = {{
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
        {Category::Placement, "Object Favorites", "Keep frequently used objects in a quick-access list.", Action::Planned},
        {Category::Placement, "Placement Presets", "Save and reuse editor placement settings.", Action::Planned},
        {Category::Placement, "Pattern Stamp", "Save a selection and place copies of it elsewhere.", Action::Planned},

        {Category::Triggers, "Trigger Guide", "Explain common trigger settings in their setup popups.", Action::TriggerGuide},
        {Category::Triggers, "Group ID Finder", "Find and highlight objects that use a chosen Group ID.", Action::Planned},
        {Category::Triggers, "Group Names", "Assign readable names to Group IDs.", Action::Planned},
        {Category::Triggers, "Group Usage Audit", "List groups that are unused or have no matching objects.", Action::Planned},
        {Category::Triggers, "Trigger Chain Map", "Show which trigger groups activate other trigger groups.", Action::Planned},
        {Category::Triggers, "Trigger Timing Ruler", "Compare trigger delays and durations in a section.", Action::Planned},
        {Category::Triggers, "Color Channel Audit", "Find objects and triggers associated with a color channel.", Action::Planned},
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
        {Category::Visuals, "Editor Minimap", "Navigate the full level from a compact overview.", Action::Planned},

        {Category::Workflow, "Editor Diagnostics", "Find likely setup issues across the level.", Action::Planned},
        {Category::Workflow, "Coordinate Jump", "Jump directly to a chosen horizontal level position.", Action::Planned},
        {Category::Workflow, "Section Bookmarks", "Save named editor positions and jump between them.", Action::Planned},
        {Category::Workflow, "Section Labels", "Label level regions such as intro, drop, or ending.", Action::Planned},
        {Category::Workflow, "Autosave Snapshots", "Recover earlier editor snapshots after mistakes.", Action::Planned},
        {Category::Workflow, "Object Search", "Find objects by type or selected properties.", Action::Planned},
        {Category::Workflow, "Selection Property Editor", "Edit a shared property across selected objects.", Action::Planned},
        {Category::Workflow, "Section Exporter", "Save part of a level for reuse in another level.", Action::Planned},
        {Category::Workflow, "Playtest Path Overlay", "Show the player's path from the latest test run.", Action::Planned},
        {Category::Workflow, "Decoration Budget", "Estimate decoration density and optimization needs.", Action::Planned},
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
            case Action::Planned: return "Planned";
        }
        return "Tool";
    }
}

class $modify(EditorToolboxEditorUI, EditorUI) {
    struct Fields {
        int category = 0;
        std::string searchQuery;
        geode::TextInput* searchInput = nullptr;
    };

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto menu = CCMenu::create();
        menu->setID("editor-toolbox-open-menu"_spr);
        auto size = CCDirector::sharedDirector()->getWinSize();
        menu->setPosition({42.f, size.height - 42.f});
        menu->setZOrder(10000);

        auto label = CCLabelBMFont::create("TOOLS", "bigFont.fnt");
        label->setScale(.42f);
        auto button = CCMenuItemSpriteExtra::create(
            label, this, menu_selector(EditorToolboxEditorUI::openToolbox)
        );
        button->setID("editor-toolbox-open-button"_spr);
        menu->addChild(button);
        this->addChild(menu, 10000);
        return true;
    }

    void openToolbox(CCObject*) {
        m_fields->category = 0;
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
        panel->setPosition({size.width * .5f, size.height * .52f});
        panel->setZOrder(10001);

        auto background = CCLayerColor::create({20, 24, 42, 238}, 390.f, 292.f);
        background->setPosition({-195.f, -146.f});
        panel->addChild(background);

        auto title = CCLabelBMFont::create("EDITOR TOOLBOX", "bigFont.fnt");
        title->setScale(.52f);
        title->setPosition({0.f, 126.f});
        panel->addChild(title);

        auto status = CCLabelBMFont::create("18 READY  |  50 TOOLS", "bigFont.fnt");
        status->setScale(.28f);
        status->setPosition({0.f, 105.f});
        panel->addChild(status);

        auto categoryMenu = CCMenu::create();
        categoryMenu->setPosition({0.f, 81.f});
        for (int i = 0; i < 5; ++i) {
            auto text = CCLabelBMFont::create(editor_toolbox::CATEGORY_NAMES[i], "bigFont.fnt");
            text->setScale(.25f);
            auto item = CCMenuItemSpriteExtra::create(
                text, this, menu_selector(EditorToolboxEditorUI::selectCategory)
            );
            item->setTag(i);
            item->setPosition({-145.f + i * 72.f, 0.f});
            categoryMenu->addChild(item);
        }
        panel->addChild(categoryMenu);

        m_fields->searchInput = geode::TextInput::create(185.f, "Search this category");
        m_fields->searchInput->setID("editor-toolbox-search-input"_spr);
        m_fields->searchInput->setCommonFilter(geode::CommonFilter::Any);
        m_fields->searchInput->setMaxCharCount(32);
        m_fields->searchInput->setPosition({-43.f, 55.f});
        panel->addChild(m_fields->searchInput);

        auto searchMenu = CCMenu::create();
        searchMenu->setPosition({0.f, 55.f});
        auto findLabel = CCLabelBMFont::create("FIND", "bigFont.fnt");
        findLabel->setScale(.32f);
        auto findButton = CCMenuItemSpriteExtra::create(
            findLabel, this, menu_selector(EditorToolboxEditorUI::applySearch)
        );
        findButton->setPosition({75.f, 0.f});
        searchMenu->addChild(findButton);
        panel->addChild(searchMenu);

        auto toolMenu = CCMenu::create();
        toolMenu->setPosition({0.f, 0.f});
        auto query = m_fields->searchQuery;
        std::transform(query.begin(), query.end(), query.begin(),
            [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
        std::vector<int> matches;
        for (int i = 0; i < static_cast<int>(editor_toolbox::TOOLS.size()); ++i) {
            auto const& tool = editor_toolbox::getTool(i);
            if (editor_toolbox::categoryIndex(tool.category) != m_fields->category) continue;
            auto name = std::string(tool.name);
            std::transform(name.begin(), name.end(), name.begin(),
                [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
            if (query.empty() || name.find(query) != std::string::npos) {
                matches.push_back(i);
            }
        }

        for (int slot = 0; slot < 10 && slot < static_cast<int>(matches.size()); ++slot) {
            int toolIndex = matches[slot];
            auto const& tool = editor_toolbox::getTool(toolIndex);
            auto text = fmt::format("{} {}", tool.action == editor_toolbox::Action::Planned ? "..." : ">", tool.name);
            auto label = CCLabelBMFont::create(text.c_str(), "bigFont.fnt");
            label->setScale(.30f);
            auto item = CCMenuItemSpriteExtra::create(
                label, this, menu_selector(EditorToolboxEditorUI::selectTool)
            );
            item->setTag(toolIndex);
            item->setPosition({
                slot % 2 == 0 ? -91.f : 91.f,
                24.f - (slot / 2) * 25.f
            });
            toolMenu->addChild(item);
        }
        panel->addChild(toolMenu);

        auto footer = CCMenu::create();
        footer->setPosition({0.f, -123.f});
        auto addFooter = [this, footer](char const* text, SEL_MenuHandler callback, float x) {
            auto label = CCLabelBMFont::create(text, "bigFont.fnt");
            label->setScale(.34f);
            auto item = CCMenuItemSpriteExtra::create(label, this, callback);
            item->setPosition({x, 0.f});
            footer->addChild(item);
        };
        addFooter("CLEAR SEARCH", menu_selector(EditorToolboxEditorUI::clearSearch), -62.f);
        addFooter("CLOSE", menu_selector(EditorToolboxEditorUI::closeToolbox), 122.f);
        panel->addChild(footer);

        this->addChild(panel, 10001);
    }

    void selectCategory(CCObject* sender) {
        m_fields->category = sender->getTag();
        m_fields->searchQuery.clear();
        refreshToolbox();
    }

    void applySearch(CCObject*) {
        if (!m_fields->searchInput) return;
        m_fields->searchQuery = m_fields->searchInput->getString().c_str();
        refreshToolbox();
    }

    void clearSearch(CCObject*) {
        m_fields->searchQuery.clear();
        refreshToolbox();
    }

    void closeToolbox(CCObject*) {
        if (auto panel = this->getChildByID("editor-toolbox-panel"_spr)) {
            panel->removeFromParent();
        }
    }

    void selectTool(CCObject* sender) {
        int index = sender->getTag();
        auto const& tool = editor_toolbox::getTool(index);
        if (tool.action == editor_toolbox::Action::TriggerGuide) {
            FLAlertLayer::create(
                "TRIGGER GUIDE",
                "Open a supported trigger's edit popup and tap its INFO button for a plain-language explanation.\n\n"
                "Currently covered: Color, Move, Pulse, Alpha, Toggle, Spawn, Rotate, Follow, Shake, and Scale.",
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
        auto objects = editor_toolbox::selectedObjects(this);
        if (action == editor_toolbox::Action::SelectionCount) {
            FLAlertLayer::create(
                "SELECTION COUNT",
                fmt::format("{} object(s) selected.", objects.size()),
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
                for (auto object : objects) object->setPositionX(x);
                break;
            }
            case editor_toolbox::Action::AlignBottom:
            case editor_toolbox::Action::AlignCenterY:
            case editor_toolbox::Action::AlignTop: {
                float y = action == editor_toolbox::Action::AlignBottom ? minY :
                    action == editor_toolbox::Action::AlignTop ? maxY : (minY + maxY) * .5f;
                for (auto object : objects) object->setPositionY(y);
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
                    if (horizontal) objects[i]->setPositionX(low + step * static_cast<float>(i));
                    else objects[i]->setPositionY(low + step * static_cast<float>(i));
                }
                break;
            }
            case editor_toolbox::Action::ResetRotation:
                for (auto object : objects) object->setRotation(0.f);
                break;
            case editor_toolbox::Action::RotateClockwise:
                for (auto object : objects) object->setRotation(object->getRotation() + 90.f);
                break;
            case editor_toolbox::Action::RotateCounterclockwise:
                for (auto object : objects) object->setRotation(object->getRotation() - 90.f);
                break;
            case editor_toolbox::Action::ScaleUp:
                for (auto object : objects) object->setScale(object->getScale() * 1.1f);
                break;
            case editor_toolbox::Action::ScaleDown:
                for (auto object : objects) object->setScale(object->getScale() / 1.1f);
                break;
            case editor_toolbox::Action::ResetScale:
                for (auto object : objects) object->setScale(1.f);
                break;
            case editor_toolbox::Action::FlipHorizontal:
                for (auto object : objects) object->setFlipX(!object->isFlipX());
                break;
            case editor_toolbox::Action::FlipVertical:
                for (auto object : objects) object->setFlipY(!object->isFlipY());
                break;
            case editor_toolbox::Action::TriggerGuide:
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
    log::info("Editor Toolbox v0.1.0 loaded with {} catalog tools.", editor_toolbox::TOOLS.size());
}

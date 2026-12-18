#include "custom_level_cell.h"

#include "level_link_modal.h"
#include "../core/node_ids.h"

namespace ll {

bool CustomLevelCell::init(GJGameLevel* level, CustomLevelCellDelegate* layer, bool disableSelect) {
    if(disableSelect) this->_layerSize.width = 120;

    if(!cocos2d::CCLayerColor::initWithColor(ccColor4B { 0, 0, 0, 100 })) return false;
    this->setContentSize(this->_layerSize);
    this->setAnchorPoint(CCPoint { 0.5f, 0.5f });

    this->_level = level;
    this->_delegate = layer;
    this->_disableSelect = disableSelect;
    
    const float border_padding = 5.f;

    /* Default to N/A (0) */
    this->_difficultySprite = GJDifficultySprite::create(0, GJDifficultyName::Short);
    this->addChild(this->_difficultySprite, 2);

    this->_difficultySprite->setID(NodeIDS::LevelCell::DifficultyFace);
    
    this->_nameLabel = CCLabelBMFont::create("", "bigFont.fnt");
    this->addChild(this->_nameLabel, 1);
    
    this->_nameLabel->setID(NodeIDS::LevelCell::Name);

    this->_idLabel = CCLabelBMFont::create("", "chatFont.fnt");
    this->addChild(this->_idLabel, 1);
    this->_idLabel->setID(NodeIDS::LevelCell::ID);

    this->_selectSprite = ButtonSprite::create(
        "Select",
        "bigFont.fnt",
        "GJ_button_01.png"
    );
    this->_selectSprite->setScale(0.5f);

    if(!disableSelect) {
        CCMenuItemSpriteExtra* select_btn = CCMenuItemSpriteExtra::create(
            this->_selectSprite,
            this,
            menu_selector(CustomLevelCell::OnSelectBtnPressed)
        );

        select_btn->setID(NodeIDS::LevelCell::Select);

        CCMenu* menu = CCMenu::create();
        menu->setContentSize(select_btn->getScaledContentSize());
        menu->setAnchorPoint({ 1.f, 0.5f });
        menu->setID(NodeIDS::LevelCell::Menu);

        menu->addChild(select_btn);
        select_btn->setPosition(menu->getScaledContentSize() / 2);
        this->addChild(menu);

        menu->setPosition(CCPoint { 
            this->_layerSize.width - menu->getScaledContentSize().width - border_padding, 
            this->_layerSize.height / 4 
        });
    }

    this->UpdateDisplay(level);

    return true;
}

void CustomLevelCell::UpdateDisplay(GJGameLevel* level) {
    this->_level = level;

    bool no_level = !level;
    const float border_padding = 5.f;

    int level_icon = 0;
    if(!no_level) { 
        if(level->m_stars) {
            if(level->m_stars == 2) level_icon = 1; /* Easy */
            else if(level->m_stars == 3) level_icon = 2; /* Normal */
            else if(level->m_stars > 3 && level->m_stars < 6) level_icon = 3; /* Hard */
            else if(level->m_stars > 5 && level->m_stars < 8) level_icon = 4; /* Harder */
            else if(level->m_stars > 7 && level->m_stars < 10) level_icon = 5; /* Insane */
            else if(level->m_stars > 9) level_icon = 6; /* Demon */
            else level_icon = -1; /* Auto is -1, apparently... */
        } else {
            /* Levels with no stars get the avg difficulty's face */
            level_icon = level->getAverageDifficulty();
        }
    }

    this->_difficultySprite->updateDifficultyFrame(level_icon, GJDifficultyName::Short);

    if(!no_level) {
        if(level->m_demon) {
            this->_difficultySprite->updateDifficultyFrame(
                level->demonIconForDifficulty((DemonDifficultyType)level->m_demonDifficulty), 
                GJDifficultyName::Short
            );
        }
    
        /* Weird workaround since offline levels render with a feature glow (probably EditorIDs) */
        if((level->m_levelType != GJLevelType::Editor) || (level_icon != 0)) {
            this->_difficultySprite->updateFeatureStateFromLevel(level);
        }
    }

    this->_difficultySprite->setAnchorPoint(CCPoint { 0.5f, 0.5f });
    this->_difficultySprite->setScale(0.5f);
    
    this->_difficultySprite->setPosition(CCPoint { 
        (this->_difficultySprite->getScaledContentSize().width / 2) + border_padding, 
        this->_layerSize.height / 2 
    });

    int level_id = 0;
    if(!no_level) level_id = ll::Utils::GetLevelID(level);

    std::string level_id_str = geode::utils::numToString<int>(level_id);

    this->_idLabel->setString(std::string("#" + level_id_str).c_str());
    this->_idLabel->setScale(0.5f);
    this->_idLabel->setOpacity(100u);
    this->_idLabel->setAnchorPoint(CCPoint { 0.f, 0.5f });
    this->_idLabel->setPosition(CCPoint {
        this->_difficultySprite->getScaledContentSize().width + (border_padding * 2),
        this->_layerSize.height / 2 - (this->_idLabel->getScaledContentHeight() / 2) - 2.f
    });
    
    std::string level_name = "None";
    if(!no_level) {
        level_name = level->m_levelName;
    }

    this->_nameLabel->setString(level_name.c_str());
    this->_nameLabel->setScale(0.5f);
    this->_nameLabel->setAnchorPoint(CCPoint { 0.f, 0.5f });
    this->_nameLabel->setPosition(CCPoint { 
        this->_difficultySprite->getScaledContentSize().width + (border_padding * 2), 
        this->_layerSize.height / 2 + (this->_idLabel->getScaledContentHeight() / 2) + 2.f
    });

    CCSize real_name_size = this->_nameLabel->getContentSize();
    CCSize curr_name_size = this->_nameLabel->getScaledContentSize();
    float desired_name_width = this->_layerSize.width - 
        this->_difficultySprite->getScaledContentSize().width -
        (this->_disableSelect ? 0 : this->_selectSprite->getScaledContentSize().width) -
        (border_padding * 4);
    
    float desired_scale = this->_nameLabel->getScale();
    
    if(curr_name_size.width > desired_name_width) 
    desired_scale = desired_name_width / real_name_size.width;
    
    this->_nameLabel->setScale(desired_scale);
}

void CustomLevelCell::OnSelectBtnPressed(cocos2d::CCObject* sender) {
    if(!this->_delegate) return;
    
    this->_delegate->OnSelectPressed(this->_level);
}

CustomLevelCell* CustomLevelCell::create(GJGameLevel* level, CustomLevelCellDelegate* layer, bool no_select_btn) {
    auto* cell = new CustomLevelCell;
    if(cell && cell->init(level, layer, no_select_btn)) {
        cell->autorelease();
        return cell;
    }
    return NULL;
}

}
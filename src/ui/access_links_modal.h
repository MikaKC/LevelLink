#ifndef MULTI_LINK_MODAL_H
#define MULTI_LINK_MODAL_H

#include "brown_modal_base.h"
#include "custom_level_cell.h"

#include "../core/types.h"

namespace ll {

class MultiLinkModal : public ll::BrownModalBase, public CustomLevelCellDelegate {
public:
    MultiLinkModal(GJGameLevel* level, const LevelLinkData& data);
    ~MultiLinkModal();

    void SetupModal() override;

    void OnSelectPressed(GJGameLevel* level) override;

    static MultiLinkModal* create(GJGameLevel* level, const LevelLinkData& data);

private:
    CustomLevelCell* CreateLevelCell(const LevelData& data);

    void MoveScrollToTop();

private:
    GJGameLevel* _level{};
    geode::ScrollLayer* _levelList{};
    
    LevelLinkData _linkData{};
};

}

#endif
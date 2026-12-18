#ifndef NODE_IDS_H
#define NODE_IDS_H

#include <string_view>

// Organized node id list
namespace ll::NodeIDS {

namespace Navigation {
    static constexpr const char* Link{ "ll-create-link-btn" };
    static constexpr const char* Open{ "ll-open-link-btn" };
    static constexpr const char* Break{ "ll-break-link-btn"};
    static constexpr const char* Menu{ "ll-content-menu" };
};

namespace LevelCell {
    static constexpr const char* DifficultyFace{ "ll-cell-difficulty-face" };
    static constexpr const char* Name{ "ll-cell-name-label" };
    static constexpr const char* ID{ "ll-cell-id-label" };
    static constexpr const char* Select{ "ll-cell-select-btn" };
    static constexpr const char* Menu{ "ll-cell-menu" };
}

namespace Modal {
    static constexpr const char* Menu{ "ll-link-modal" };
    static constexpr const char* Title{ "ll-link-modal-title-label" };
    static constexpr const char* Close{ "ll-link-modal-close-btn" };
    static constexpr const char* Link{ "ll-link-modal-link-btn" };
    static constexpr const char* TypeLabel{ "ll-link-modal-type-label" };
    static constexpr const char* Combo{ "ll-link-modal-type-combo" };
    static constexpr const char* LoadingCircle{ "ll-link-modal-buffer-circle" };
    static constexpr const char* Search{ "ll-link-modal-search" };
    static constexpr const char* SelectedCell{ "ll-link-modal-selected-cell" };
    static constexpr const char* List{ "ll-link-modal-level-list" };
    static constexpr const char* SelectedLabel{ "ll-link-modal-selected-label"};
}

}


#endif
#include "SharedTreeEditorClipboard.h"

/// @brief シングルトンインスタンスを取得する
/// @return 
SharedTreeEditorClipboard& SharedTreeEditorClipboard::GetInstance()
{
    static SharedTreeEditorClipboard sInstance;
    return sInstance;
}

/// @brief クリップボードをクリアする
void SharedTreeEditorClipboard::Clear()
{
    currentDataType = DataType::None;
    comboNodes.clear();
    behaviorNodes.clear();
}
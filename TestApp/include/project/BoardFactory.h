#ifndef __BOARD_FACTORY_H__
#define __BOARD_FACTORY_H__

#include <memory>
#include "project/CM3588S2/CM3588S2.h"
#include "project/CM3588_CMD3588V2/CM3588_CMD3588V2.h"
#include "hardware/RkGenericBoard.h"
// 工厂类
class BoardFactory {
public:
    // 根据板卡名称创建对应的板卡实例
    static std::unique_ptr<RkGenericBoard> create_board(const std::string& board_name);
};

#endif
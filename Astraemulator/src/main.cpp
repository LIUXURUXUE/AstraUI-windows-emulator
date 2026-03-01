#include <iostream>
#include <thread>
#include <memory>
#include "win_hal.h"
#include "../../astra/ui/launcher.h"
#include "../../astra/ui/element/page/item.h"

// 全局HAL实例
WindowsGDI_HAL* g_hal = nullptr;

int main() {
    std::cout << "Astra UI Emulator v1.0 (Windows GDI)" << std::endl;
    std::cout << "按键说明：" << std::endl;
    std::cout << "  A 或 ← : KEY_0 (左)" << std::endl;
    std::cout << "  D 或 → : KEY_1 (右)" << std::endl;
    std::cout << "========================" << std::endl;
    
    // 创建并注入HAL实例
    g_hal = new WindowsGDI_HAL();
    if (!HAL::inject(g_hal)) {
        std::cerr << "HAL注入失败！" << std::endl;
        return -1;
    }
    
    // 创建启动器
    auto launcher = std::make_unique<astra::Launcher>();
    
    // 创建示例菜单（简化测试）
    auto rootMenu = new astra::Menu("Main Menu");
    
    // 添加一些测试子菜单
    for (int i = 0; i < 5; i++) {
        auto subMenu = new astra::Menu("Item " + std::to_string(i));
        rootMenu->addItem(subMenu);
    }
    
    // 初始化启动器
    launcher->init(rootMenu);
    
    // 主循环
    bool running = true;
    unsigned long lastTick = HAL::millis();
    const int TICK_INTERVAL = 5;  // 5ms扫描一次按键
    
    while (running) {
        // 处理Windows消息
        g_hal->processMessages();
        
        // 定时器：每5ms执行一次
        unsigned long currentTick = HAL::millis();
        if (currentTick - lastTick >= TICK_INTERVAL) {
            // 按键扫描
            HAL::keyScan();
            
            // 更新Launcher
            launcher->update();
            
            lastTick = currentTick;
        }
        
        // 避免CPU占用过高
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    
    // 清理
    HAL::destroy();
    
    std::cout << "模拟器已退出。" << std::endl;
    return 0;
}

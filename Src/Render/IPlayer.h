#pragma once

#include "RenderCommon.h"

#include <string>
#include <memory>
#include <functional>

namespace Render {
    // ================= 核心接口定义 =================
class IPlayer {
public:
    virtual ~IPlayer() = default; // 必须有虚析构函数，保证多态删除安全

    // 1. 生命周期控制
    virtual bool open(const std::string& filePath) = 0;
    virtual void close() = 0;

    // 2. 播放控制
    virtual void play() = 0;
    virtual void pause() = 0;
    virtual void stop() = 0;
    virtual void seek(double timeSeconds) = 0;// 跳转

    // 3. 状态查询
    virtual PlayerState getState() const = 0;
    virtual double getDuration() const = 0;
    virtual double getCurrentTime() const = 0;

    // 4. 渲染对接 (Pull 模式：由外部渲染循环主动拉取)
    // 返回 nullptr 表示当前没有新帧需要渲染
    virtual std::shared_ptr<VideoFrame> pollVideoFrame() = 0;

    // 5. 事件回调 (可选：用于 UI 更新进度条), 使用 lambda 可以
    using StateChangedCallback = std::function<void(PlayerState)>;
    using TimeUpdatedCallback = std::function<void(double currentTime, double duration)>;
    
    virtual void setOnStateChanged(StateChangedCallback cb) = 0;
    virtual void setOnTimeUpdated(TimeUpdatedCallback cb) = 0;

protected:
    std::string filePath_;
    std::mutex stateMutex_; // 保护状态访问的互斥锁
    std::mutex timeMutex_;  // 保护时间访问的互斥锁
    PlayerState currentState_ = PlayerState::Idle; // 当前播放状态

};
}

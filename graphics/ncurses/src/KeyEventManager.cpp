#include "KeyEventManager.hpp"
#include "Events.hpp"
#include "Inputs.hpp"
#include <chrono>
#include <cstddef>
#include <ctime>
#include <iostream>
#include <ostream>

static std::size_t timestamp()
{
    auto now = std::chrono::system_clock::now();
    std::chrono::milliseconds now_milliseconds = std::chrono::
        duration_cast<std::chrono::milliseconds>(now.time_since_epoch());
    return now_milliseconds.count();
}

void KeyEventManager::tickKey(ArcadeKey key)
{
    _timeAtPress[key] = timestamp();
    if (!_threshold.contains(key)) {
        _queue.push(new KeyPressedEvent(key));
        _threshold[key] = 100;
        return;
    }
    _threshold[key] = 50;
}

void KeyEventManager::updateKeys()
{
    for (auto &key : _timeAtPress) {
        std::size_t threshold = _threshold[key.first];
        std::time_t time = timestamp();
        std::size_t diff = time - key.second;
        if (diff > threshold)
            _removeQueue.push(key.first);
    }
    while (!_removeQueue.empty()) {
        _queue.push(new KeyReleasedEvent(_removeQueue.front()));
        _timeAtPress.erase(_removeQueue.front());
        _threshold.erase(_removeQueue.front());
        _removeQueue.pop();
    }
}

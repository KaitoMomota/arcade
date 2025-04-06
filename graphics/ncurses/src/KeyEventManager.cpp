#include "KeyEventManager.hpp"
#include "Events.hpp"
#include "Inputs.hpp"
#include <iostream>
#include <ostream>

void KeyEventManager::tickKey(ArcadeKey key)
{
    if (!_keyCount.contains(key)) {
        _queue.push(new KeyPressedEvent(key));
        _keyCount[key] = 55000;
        return;
    }
    _keyCount[key] = 5000;
}

void KeyEventManager::updateKeys()
{
    for (auto &key : _keyCount) {
        if (key.second == 1)
            _removeQueue.push(key.first);
        key.second--;
    }
    while (!_removeQueue.empty()) {
        _queue.push(new KeyReleasedEvent(_removeQueue.front()));
        _keyCount.erase(_removeQueue.front());
        _removeQueue.pop();
    }
}

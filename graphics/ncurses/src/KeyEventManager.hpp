#ifndef KEY_EVENT_MANAGER_HPP_
#define KEY_EVENT_MANAGER_HPP_

#include "Events.hpp"
#include "Inputs.hpp"
#include <cstddef>
#include <ctime>
#include <map>
#include <queue>

class KeyEventManager {
public:
    KeyEventManager(std::queue<IEvent *> &queue) : _queue(queue) {}

    void tickKey(ArcadeKey key);
    void updateKeys();
private:
    std::queue<IEvent *> &_queue;
    std::queue<ArcadeKey> _removeQueue;
    std::map<ArcadeKey, std::time_t> _timeAtPress;
    std::map<ArcadeKey, std::size_t> _threshold;
};

#endif /* KEY_EVENT_MANAGER_HPP_ */



#include "Events.hpp"

bool EventsManager::getEvents(Events &evt) {
    if (_events.size() == 0) {
        return false;
    }
    Events ev = _events.front();
    _events.pop();
    return true;
}

void EventsManager::pushEvent(Events ev) {
    _events.push(ev);
}

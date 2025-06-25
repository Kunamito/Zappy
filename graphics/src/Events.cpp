

#include "Events.hpp"

bool EventsManager::getEvents(Events &evt) {
    if (_events.size() == 0) {
        return false;
    }
    if (_events.tryPop(evt)) {
        return true;
    }
    return false;
}

void EventsManager::pushEvent(Events ev) {
    _events.push(ev);
}

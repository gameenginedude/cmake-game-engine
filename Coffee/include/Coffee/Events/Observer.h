#pragma once

#include "Coffee/Events/Event.h"
#include <cassert>
#include <cstddef>
#include <vector>
namespace Coffee {
namespace Events {

// Recieves the events
class Subscriber {
public:
  virtual ~Subscriber() = 0;

  virtual void OnEvent(Event &event) = 0; // pure virtual
  virtual bool IsLifecycleType() { return false; }
};

inline Subscriber::~Subscriber() = default;

// Emits the events
class Publisher {
public:
  virtual ~Publisher() = 0; // to make it abstract class

  void AddSubscriber(Subscriber *sub) {
    assert(sub && "subscriber is null!");

    m_subscribers.push_back(sub);
  }

  void PublishEvent(Event &event) {
    for (Subscriber *sub : m_subscribers) {
      sub->OnEvent(event);
      if (event.IsEventHandled()) // stop event propagation further
        break;
    }
  }

protected:
  std::vector<Subscriber *> m_subscribers{};
};

inline Publisher::~Publisher() = default;

} // namespace Events
} // namespace Coffee

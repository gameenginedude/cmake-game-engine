#pragma once

#include <concepts>
#include <cstdint>
#include <functional>
namespace Coffee {
namespace Events {

enum class EventCategory : uint8_t {
  None = 0,
  WindowEvent = 1 << 0,
  MouseEvent = 1 << 1,
  KeyboardEvent = 1 << 2,
  CustomEvent = 1 << 3
};

enum class EventType : uint16_t {
  None = 0,

  WindowClosed,
  WindowResized,

  MouseClicked,
  MouseMoved,

  // ... and so on..
};

class Event {
public:
  virtual ~Event() = 0;

  virtual EventCategory GetEventCategory() const = 0;
  virtual EventType GetEventType() const = 0;

  bool IsEventHandled() const { return m_isEventHandled; }
  void SetIsEventHandled(bool isHandled) { m_isEventHandled = isHandled; }

  bool BelongsToCategory(EventCategory category) {
    return static_cast<int>(category) & static_cast<int>(GetEventCategory());
  }

private:
  bool m_isEventHandled = false;
};

inline Event::~Event() = default;

class Dispatcher {
public:
  Dispatcher(Event &event) : m_event(event) {}

  template <typename T, typename F> void Dispatch(const F &handlerCallback) {
    handlerCallback(static_cast<T &>(m_event));
  }

private:
  Event &m_event;
};

} // namespace Events
} // namespace Coffee

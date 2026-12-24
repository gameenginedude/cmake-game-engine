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

template <typename T>
concept IsEventDerived =
    std::derived_from<T, Event> // returns true_type if T is derived from Event
    && requires {
         // write your own rules for the IsEventDerived concept
         {
           T::Type // like it should have a Type (static member variable)
         } -> std::same_as<const EventType &>; // and it should return an
                                               // EventType enum value
       };

template <typename F, typename T>
concept IsEventHandler = requires(const F &func, T &event) {
  { func(event) } -> std::same_as<bool>;
};

class Dispatcher {
public:
  Dispatcher(Event &event) : m_event(event) {}

  template <IsEventDerived T, IsEventHandler<T> F> // templated Dispatch method
  void Dispatch(const F &handlerCallback) {
    if (m_event.GetEventType() == T::Type) {
      m_event.SetIsEventHandled(m_event.IsEventHandled() ||
                                handlerCallback(static_cast<T &>(m_event)));
    }
  }

private:
  Event &m_event;
};

} // namespace Events
} // namespace Coffee

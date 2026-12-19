#pragma once

#include "Coffee/Events/Event.h"
#include <cstdint>
namespace Coffee {
namespace Events {

struct WindowSize {
  uint32_t width{};
  uint32_t height{};
};

class WindowResizedEvent : public Event {
public:
  static constexpr EventType Type = EventType::WindowResized;

  EventCategory GetEventCategory() const override {
    return EventCategory::WindowEvent;
  }
  EventType GetEventType() const override { return EventType::WindowResized; }

  const WindowSize &GetWindowSize() const { return m_windowSize; }
  void SetWindowSize(uint32_t width, uint32_t height) {
    m_prevWindowSize = m_windowSize;
    m_windowSize.width = width;
    m_windowSize.height = height;
  }

private:
  WindowSize m_windowSize{};
  WindowSize m_prevWindowSize = m_windowSize;
};

} // namespace Events
} // namespace Coffee

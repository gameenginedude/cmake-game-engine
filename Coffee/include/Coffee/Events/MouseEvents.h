#pragma once

#include "Coffee/Events/Event.h"
#include <string>
#include <string_view>
namespace Coffee {
namespace Events {

struct MouseXY {
  double x{};
  double y{};
};

class MouseMovedEvent : public Event {
public:
  MouseMovedEvent(double x, double y) : m_mouseXY{x, y} {}

  static constexpr EventType Type = EventType::MouseMoved;

  EventCategory GetEventCategory() const override {
    return EventCategory::MouseEvent;
  }
  EventType GetEventType() const override { return EventType::MouseMoved; }

  const MouseXY &GetMouseXY() const { return m_mouseXY; }

private:
  MouseXY m_mouseXY{};
};

enum class MouseButtonType { None = 0, Left, Right, Middle };

class MouseClickedEvent : public Event {
public:
  MouseClickedEvent(double x, double y, MouseButtonType buttonType)
      : m_mouseXY{x, y}, m_buttonType(buttonType) {}

  static constexpr EventType Type = EventType::MouseClicked;

  EventCategory GetEventCategory() const override {
    return EventCategory::MouseEvent;
  }

  EventType GetEventType() const override { return EventType::MouseClicked; }
  const MouseXY &GetMouseXY() const { return m_mouseXY; }
  MouseButtonType GetMouseButtonType() const { return m_buttonType; }
  std::string_view GetMouseButtonTypeName() const {
    if (m_buttonType == MouseButtonType::Left)
      return "Left";
    else if (m_buttonType == MouseButtonType::Right)
      return "Right";
    else if (m_buttonType == MouseButtonType::Middle)
      return "Middle";
    else
      return "None";
  }

private:
  MouseXY m_mouseXY{};
  MouseButtonType m_buttonType{};
};

} // namespace Events
} // namespace Coffee

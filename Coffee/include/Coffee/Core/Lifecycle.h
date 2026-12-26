#pragma once

#include "Coffee/Core/CoreDefs.h"
#include "Coffee/Events/Observer.h"
namespace Coffee {
namespace Core {

class Lifecycle : public Events::Subscriber {
public:
  virtual void OnStart() {}
  virtual void OnUpdate(FrameData &) {}
  virtual void OnRender(FrameData &) {}
  virtual void OnStop() {}

  bool IsLifecycleType() const override { return true; }
};

} // namespace Core
} // namespace Coffee

#pragma once

class IActivity {
public:
  virtual ~IActivity() = default;

  virtual void OnCreate() = 0;
  virtual void OnStart() = 0;
  virtual void OnResume() = 0;
  virtual void OnPause() = 0;
  virtual void OnStop() = 0;
  virtual void OnDestroy() = 0;
};

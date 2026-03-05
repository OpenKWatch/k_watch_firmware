#pragma once

class IService {
public:
  virtual ~IService() = default;

  // Start background task/worker
  virtual void Start() = 0;

  // Stop background task/worker
  virtual void Stop() = 0;
};

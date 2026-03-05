#pragma once

#include <cstdint>

#include "i_service.h"

class Service : public IService {
public:
  explicit Service(uint32_t service_id);
  ~Service() override = default;

  uint32_t id() const { return service_id_; }

  // IService overrides
  void Start() override;
  void Stop() override;

protected:
  // Subclasses override for service-specific logic
  virtual void OnStart() {}
  virtual void OnStop() {}

private:
  uint32_t service_id_;
};

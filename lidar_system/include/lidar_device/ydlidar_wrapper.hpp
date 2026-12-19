#ifndef YDLIDAR_WRAPPER_HPP
#define YDLIDAR_WRAPPER_HPP

#include <cstdint>
#include <memory>
#include <string>

#include "ilidar.hpp"

class CYdLidar;

class YdlidarWrapper : public ILiDAR {
 private:
  std::unique_ptr<CYdLidar> lidar;

 public:
  YdlidarWrapper(std::string device, float max_distance = 1000.0,
                 int32_t min_degree = 0, int32_t max_degree = 360,
                 int32_t rotation = 0);
  bool get(LiDARDataWrapper &data) override;
  ~YdlidarWrapper() override;
};

#endif  // YDLIDAR_WRAPPER_HPP
